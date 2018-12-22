//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <iostream>
#include <thread>
#include <future>
#include "DistributedBase.h"
#include "Locker.h"

namespace DeepTrainer
{
	using namespace Threading;

	CDistributedBase::CDistributedBase(CDeepTrainerAlgorithmBase& algorithmBase, const CNeuralNetwork& neuralNetwork)
		: AlgorithmBase(algorithmBase)
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Threading::Locker>())
	{
	}

	CDistributedBase::CDistributedBase(CDistributedBase&& other)
		: AlgorithmBase(move(other.AlgorithmBase))
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Threading::Locker>())
	{
	}

	CDistributedBase::CDistributedBase(const CDistributedBase& other)
		: AlgorithmBase(other.AlgorithmBase)
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Threading::Locker>())
	{
	}

	CDistributedBase::~CDistributedBase()
	{
	}

	CDistributedBase& CDistributedBase::operator=(const CDistributedBase& other)
	{
		if (this != &other)
		{
		}
		return *this;
	}

	CDistributedBase& CDistributedBase::operator=(CDistributedBase&& other)
	{
		if (this != &other)
		{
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
				*nn.NetworkInput = nn.InputData->GetColumn(VectorIndex);
				*nn.Target = nn.TargetData->GetColumn(VectorIndex);

				AlgorithmBase.PropagateForward(nn);
				nn.OutputData->SetColumn(*nn.Output, VectorIndex);

				AlgorithmBase.PropagateBack(nn);

				for (uint layer = 1; layer < nn.LayerCount; layer++)
				{
					nn.WeightGradient[layer] += nn.Error[layer] * nn.NeuronOutputs[layer - 1].Transpose();
					nn.NeuronOutputs[layer - 1].Transpose(); // switch back to normal
					nn.BiasGradient[layer] += nn.Error[layer];
					{
						Lock lock(*locker);
						AlgorithmBase.SetConnections(AlgorithmBase.GetConnections() + (unsigned long long)(nn.WeightGradient[layer].GetRows() * nn.WeightGradient[layer].GetColumns()));
					}
				}
			}
			return distributionIndex;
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
			auto concurrentThreadsSupported = thread::hardware_concurrency();
			if (distributedNeuralNetworks->size() == 0)
			{
				for (uint i = 0; i < concurrentThreadsSupported; ++i)
				{
					(*distributedNeuralNetworks).push_back(
						make_unique<CNeuralNetwork>(AlgorithmBase.GetNeuralNetwork()));
					//CNeuralNetwork(*NeuralNetwork->Parameters)));
				}
			}

			AlgorithmBase.TempMeanSquareError = 0;
			auto inputDataCount = AlgorithmBase.NN.InputData->GetColumns();
			auto BatchPosition = 0u;
			auto BatchEndPosition = 0u;
			auto BatchSize = inputDataCount / concurrentThreadsSupported + 1;
			unique_ptr<vector<future<uint>>> tasks =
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
				tasks->push_back(move(calculate));

				BatchPosition = BatchEndPosition;
				distributionIndex++;
			}

			for (auto &e : *tasks)
			{
				auto distIndex = e.get();

				AlgorithmBase.NN.NeuronOutputs[0] += (*(*distributedNeuralNetworks)[distIndex]).NeuronOutputs[0];
				for (uint layer = 1; layer < AlgorithmBase.NN.LayerCount; layer++)
				{
					AlgorithmBase.NN.WeightGradient[layer] += (*(*distributedNeuralNetworks)[distIndex]).WeightGradient[layer];
					AlgorithmBase.NN.BiasGradient[layer] += (*(*distributedNeuralNetworks)[distIndex]).BiasGradient[layer];
					AlgorithmBase.NN.NeuronOutputs[layer] += (*(*distributedNeuralNetworks)[distIndex]).NeuronOutputs[layer];
				}
			}

			UpdateWeights();

			for (auto &d : (*distributedNeuralNetworks))
			{
				d->NeuronOutputs[0] = AlgorithmBase.NN.NeuronOutputs[0];
				for (uint layer = 1; layer < AlgorithmBase.NN.LayerCount; layer++)
				{
					d->Weight[layer] = AlgorithmBase.NN.Weight[layer];
					d->Bias[layer] = AlgorithmBase.NN.Bias[layer];
					d->PreviousWeightGradient[layer] = d->WeightGradient[layer];
					d->PreviousBiasGradient[layer] = d->BiasGradient[layer];
					d->NeuronOutputs[layer] = AlgorithmBase.NN.NeuronOutputs[layer];
					d->WeightGradient[layer].Zero();
					d->BiasGradient[layer].Zero();
				}
			}

			AlgorithmBase.NN.MeanSquareError = AlgorithmBase.TempMeanSquareError / (2.0 * (MatrixType)inputDataCount);
			return AlgorithmBase.NN.MeanSquareError;
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}
}
