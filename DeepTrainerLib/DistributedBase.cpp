//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <iostream>
#include <thread>
#include <future>
#include "Locker.h"
#include "DistributedBase.h"

namespace DeepTrainer
{
	using namespace Threading;

	bool CDistributedBase::isCancelling = false;

	CDistributedBase::CDistributedBase(const CNeuralNetwork& neuralNetwork)
		: CDeepTrainerAlgorithmBase(neuralNetwork)
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Threading::Locker>())
	{
		isCancelling = false;
	}

	CDistributedBase::CDistributedBase(CDistributedBase&& other)
		: CDeepTrainerAlgorithmBase(move(*other.NeuralNetwork))
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Threading::Locker>())
	{
		isCancelling = false;
	}

	CDistributedBase::CDistributedBase(const CDistributedBase& other)
		: CDeepTrainerAlgorithmBase(*other.NeuralNetwork)
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Threading::Locker>())
	{
		isCancelling = false;
	}

	CDistributedBase::~CDistributedBase()
	{
		Stop();
	}

	CDistributedBase& CDistributedBase::operator=(const CDistributedBase& other)
	{
		if (this != &other)
		{
			CDeepTrainerAlgorithmBase::operator=(other);
			isCancelling = false;
		}
		return *this;
	}

	CDistributedBase& CDistributedBase::operator=(CDistributedBase&& other)
	{
		if (this != &other)
		{
			CDeepTrainerAlgorithmBase::operator=(move(other));
			isCancelling = false;
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	uint CDistributedBase::CalculateGradients(uint startDataIndex, uint endDataIndex, uint distributionIndex)
	{
		try
		{
			CNeuralNetwork &nn = (*(*distributedNeuralNetworks)[distributionIndex]);
			for (uint VectorIndex = startDataIndex; VectorIndex < endDataIndex; VectorIndex++)
			{
				if (isCancelling) break;
				*nn.NetworkInput = nn.InputData->GetColumn(VectorIndex);
				*nn.Target = nn.TargetData->GetColumn(VectorIndex);

				PropagateForward(nn);
				nn.OutputData->SetColumn(*nn.Output, VectorIndex);

				PropagateBack(nn);

				for (uint layer = 1; layer < nn.LayerCount; layer++)
				{
					if (isCancelling) break;
					nn.WeightGradient[layer] += nn.Error[layer] * nn.NeuronOutputs[layer - 1].Transpose();
					nn.NeuronOutputs[layer - 1].Transpose(); // switch back to normal
					nn.BiasGradient[layer] += nn.Error[layer];
					{
						Lock lock(*locker);
						SetConnections(GetConnections() + (unsigned long long)(nn.WeightGradient[layer].GetRows() * nn.WeightGradient[layer].GetColumns()));
					}
				}
			}
			return distributionIndex;
		}
		catch (const future_error &fe)
		{
			return 0.0;
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	double CDistributedBase::Learn()
	{
		try
		{
			if (isCancelling) return 0.0;

			auto concurrentThreadsSupported = thread::hardware_concurrency();
			if (distributedNeuralNetworks->size() == 0)
			{
				for (uint i = 0; i < concurrentThreadsSupported; ++i)
				{
					(*distributedNeuralNetworks).push_back(
						make_unique<CNeuralNetwork>(CNeuralNetwork(*GetNeuralNetwork().lock())));
					//CNeuralNetwork(*NeuralNetwork->Parameters)));
				}
			}

			TempMeanSquareError = 0;
			auto inputDataCount = NN.InputData->GetColumns();
			auto BatchPosition = 0u;
			auto BatchEndPosition = 0u;
			auto BatchSize = inputDataCount / concurrentThreadsSupported + 1;
			concurrentTasks =
				make_unique<vector<future<uint>>>(vector<future<uint>>());
			uint distributionIndex = 0;
			while (BatchPosition < inputDataCount)
			{
				if (BatchPosition >= inputDataCount)
				{
					BatchPosition = 0;
				}
				BatchEndPosition = BatchPosition + BatchSize;
				if (BatchEndPosition > inputDataCount)
				{
					BatchEndPosition = inputDataCount;
				}

				future<uint> calculate(
					async([this](uint start, uint end, uint index)
				{
					return CalculateGradients(start, end, index);
				},
						BatchPosition, BatchEndPosition, distributionIndex));
				concurrentTasks->push_back(move(calculate));

				BatchPosition = BatchEndPosition;
				distributionIndex++;
			}

			for (auto &e : *concurrentTasks)
			{
				if (isCancelling) return 0.0;
				auto distIndex = e.get();

				NN.NeuronOutputs[0] += (*(*distributedNeuralNetworks)[distIndex]).NeuronOutputs[0];
				for (uint layer = 1; layer < NN.LayerCount; layer++)
				{
					if (isCancelling) return 0.0;
					NN.WeightGradient[layer] += (*(*distributedNeuralNetworks)[distIndex]).WeightGradient[layer];
					NN.BiasGradient[layer] += (*(*distributedNeuralNetworks)[distIndex]).BiasGradient[layer];
					//NN.NeuronOutputs[layer] += (*(*distributedNeuralNetworks)[distIndex]).NeuronOutputs[layer];
				}
			}

			UpdateWeights();

			for (auto &d : (*distributedNeuralNetworks))
			{
				if (isCancelling) return 0.0;
				d->NeuronOutputs[0] = NN.NeuronOutputs[0];
				for (uint layer = 1; layer < NN.LayerCount; layer++)
				{
					if (isCancelling) return 0.0;
					d->Weight[layer] = NN.Weight[layer];
					d->Bias[layer] = NN.Bias[layer];
					d->PreviousWeightGradient[layer] = d->WeightGradient[layer];
					d->PreviousBiasGradient[layer] = d->BiasGradient[layer];
					//d->NeuronOutputs[layer] = NN.NeuronOutputs[layer];
					d->WeightGradient[layer].Zero();
					d->BiasGradient[layer].Zero();
				}
			}

			NN.MeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)inputDataCount);
			return NN.MeanSquareError;
		}
		catch (const future_error &fe)
		{
			concurrentTasks->clear();
			distributedNeuralNetworks->clear();
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CDistributedBase::Stop()
	{
		isCancelling = true;
		/*
		while (concurrentTasks->size() != 0)
		{
			for (int i = concurrentTasks->size() - 1; i >=0; --i)
			{
				try
				{
					(*concurrentTasks)[i].wait();
					(*concurrentTasks)[i].get();
					(*concurrentTasks).pop_back();
				}
				catch (const future_error &fe)
				{
					(*concurrentTasks).pop_back();
				}
			}
		}
		*/
		//concurrentTasks->clear();
		//distributedNeuralNetworks->clear();
	}
}
