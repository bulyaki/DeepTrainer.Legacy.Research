//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "DistributedBatchBackpropagation.h"
#include "Locker.h"
#include <iostream>
#include <thread>
#include <future>

namespace NNTrainerLib
{
	using namespace Threading;

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(const CNeuralNetwork& neuralNetwork) :
		CBackpropagationBase(neuralNetwork),
		LearnRate(0.1),
		Momentum(0.6),
		distributedNeuralNetworks(make_unique<vector<shared_ptr<CNeuralNetwork>>>(vector<shared_ptr<CNeuralNetwork>>())),
		locker(make_unique<Threading::Locker>())
	{
	}

	CDistributedBatchBackpropagation::~CDistributedBatchBackpropagation()
	{
	}

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(CDistributedBatchBackpropagation&& other) :
		CBackpropagationBase(other),
		LearnRate(move(other.LearnRate)),
		Momentum(move(other.Momentum)),
		distributedNeuralNetworks(make_unique<vector<shared_ptr<CNeuralNetwork>>>(vector<shared_ptr<CNeuralNetwork>>())),
		locker(make_unique<Threading::Locker>())
	{
	}

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(const CDistributedBatchBackpropagation& other) :
		CBackpropagationBase(other),
		LearnRate(other.LearnRate),
		Momentum(other.Momentum),
		distributedNeuralNetworks(make_unique<vector<shared_ptr<CNeuralNetwork>>>(vector<shared_ptr<CNeuralNetwork>>())),
		locker(make_unique<Threading::Locker>())
	{
	}

	CDistributedBatchBackpropagation& CDistributedBatchBackpropagation::operator=(const CDistributedBatchBackpropagation& other)
	{
		if (this != &other)
		{
			NeuralNetwork = other.NeuralNetwork;
			distributedNeuralNetworks = make_unique<vector<shared_ptr<CNeuralNetwork>>>(vector<shared_ptr<CNeuralNetwork>>());
		}
		return *this;
	}

	CDistributedBatchBackpropagation& CDistributedBatchBackpropagation::operator=(CDistributedBatchBackpropagation&& other)
	{
		if (this != &other)
		{
			NeuralNetwork = move(other.NeuralNetwork);
			distributedNeuralNetworks = make_unique<vector<shared_ptr<CNeuralNetwork>>>(vector<shared_ptr<CNeuralNetwork>>());
		}
		return *this;
	}


	uint CDistributedBatchBackpropagation::CalculateGradients(uint startDataIndex, uint endDataIndex, uint distributionIndex)
	{
		try
		{
			CNeuralNetwork &nn = (*(*distributedNeuralNetworks)[distributionIndex]);
			for (uint VectorIndex = startDataIndex; VectorIndex < endDataIndex; VectorIndex++)
			{
				*nn.NetworkInput = nn.InputData->GetColumn(VectorIndex);
				*nn.Target = nn.TargetData->GetColumn(VectorIndex);

				PropagateForward(nn);
				nn.OutputData->SetColumn(*nn.Output, VectorIndex);

				PropagateBack(nn);

				for (uint layer = 1; layer < nn.LayerCount; layer++)
				{
					nn.WeightGradient[layer] += nn.Error[layer] * nn.NeuronOutputs[layer - 1].Transpose();
					nn.NeuronOutputs[layer - 1].Transpose(); // switch back to normal
					nn.BiasGradient[layer] += nn.Error[layer];
					{
						Lock lock(*locker);
						Connections += (unsigned long long)(nn.WeightGradient[layer].GetRows() * nn.WeightGradient[layer].GetColumns());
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

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	void CDistributedBatchBackpropagation::CalculateGradients(uint vectorIndex)
	{
		try
		{
			*NN.NetworkInput = NN.InputData->GetColumn(vectorIndex);
			*NN.Target = NN.TargetData->GetColumn(vectorIndex);

			PropagateForward();
			NN.OutputData->SetColumn(*NN.Output, vectorIndex);

			PropagateBack();
			for (uint layer = 1; layer < NN.LayerCount; layer++)
			{
				NN.WeightGradient[layer] += NN.Error[layer] * NN.NeuronOutputs[layer - 1].Transpose();
				NN.NeuronOutputs[layer - 1].Transpose(); // switch back to normal
				NN.BiasGradient[layer] += NN.Error[layer];
				Connections += (unsigned long long)(NN.WeightGradient[layer].GetRows() * NN.WeightGradient[layer].GetColumns());
			}
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CDistributedBatchBackpropagation::UpdateWeights()
	{
		for (uint layer = 1; layer < NN.LayerCount; layer++)
		{
			NN.Weight[layer] +=
				(NN.PreviousWeightGradient[layer] * (1.0 - Momentum)
					+ NN.WeightGradient[layer] * Momentum * -LearnRate)
				/ NN.InputData->GetColumns();

			NN.PreviousWeightGradient[layer] = NN.WeightGradient[layer];
			NN.WeightGradient[layer] = 0.0;

			NN.PreviousBiasGradient[layer] = NN.BiasGradient[layer];
			NN.BiasGradient[layer] = 0.0;
		}
	}

	double CDistributedBatchBackpropagation::Learn()
	{
		try
		{
			unsigned concurentThreadsSupported = thread::hardware_concurrency();
			if (distributedNeuralNetworks->size() == 0)
			{
				for (uint i = 0; i < concurentThreadsSupported; ++i)
				{
					(*distributedNeuralNetworks).push_back(make_shared<CNeuralNetwork>(CNeuralNetwork(*NeuralNetwork->Parameters)));
				}
			}
			TempMeanSquareError = 0;
			auto inputDataCount = NN.InputData->GetColumns();
			auto BatchPosition = 0u;
			auto BatchEndPosition = 0u;
			auto BatchSize = inputDataCount / concurentThreadsSupported + 1;
			unique_ptr<vector<future<uint>>> tasks = make_unique<vector<future<uint>>>(vector<future<uint>>());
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

				future<uint> calculate(async([this](uint start, uint end, uint index) { return CalculateGradients(start, end, index); }, BatchPosition, BatchEndPosition, distributionIndex));
				tasks->push_back(move(calculate));

				BatchPosition = BatchEndPosition;
				distributionIndex++;
			}

			for (auto &e : *tasks)
			{
				auto distIndex = e.get();

				NN.NeuronOutputs[0] += (*(*distributedNeuralNetworks)[distIndex]).NeuronOutputs[0];
				for (uint layer = 1; layer < NN.LayerCount; layer++)
				{
					NN.WeightGradient[layer] += (*(*distributedNeuralNetworks)[distIndex]).WeightGradient[layer];
					NN.BiasGradient[layer] += (*(*distributedNeuralNetworks)[distIndex]).BiasGradient[layer];
					NN.NeuronOutputs[layer] += (*(*distributedNeuralNetworks)[distIndex]).NeuronOutputs[layer];
				}
			}

			UpdateWeights();

			for (auto &d : (*distributedNeuralNetworks))
			{
				d->NeuronOutputs[0] = NN.NeuronOutputs[0];
				for (uint layer = 1; layer < NN.LayerCount; layer++)
				{
					d->Weight[layer] = NN.Weight[layer];
					d->Bias[layer] = NN.Bias[layer];
					d->PreviousWeightGradient[layer] = d->WeightGradient[layer];
					d->PreviousBiasGradient[layer] = d->BiasGradient[layer];
					d->NeuronOutputs[layer] = NN.NeuronOutputs[layer];
					d->WeightGradient[layer] = 0.0;
					d->BiasGradient[layer] = 0.0;
				}
			}

			BatchPosition = 0u;
			BatchEndPosition = 0u;
			BatchSize = inputDataCount / concurentThreadsSupported + 1;

			unique_ptr<vector<future<void>>> post_tasks = make_unique<vector<future<void>>>(vector<future<void>>());
			distributionIndex = 0;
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

				future<void> post_calculate(async([this](uint start, uint end, uint index) 
				{ 
					CNeuralNetwork &nn = (*(*distributedNeuralNetworks)[index]);
					for (auto VectorIndex = start; VectorIndex < end; VectorIndex++)
					{
						*nn.NetworkInput = nn.InputData->GetColumn(VectorIndex);
						*nn.Target = nn.TargetData->GetColumn(VectorIndex);
						PropagateForward(nn);
						{
							Lock lock(*locker);
							NN.OutputData->SetColumn(*nn.Output, VectorIndex);
						}
					}
				}, BatchPosition, BatchEndPosition, distributionIndex));
				post_tasks->push_back(move(post_calculate));

				BatchPosition = BatchEndPosition;
				distributionIndex++;
			}

			for (auto &e : *post_tasks)
			{
				e.get();
			}

			/*
			for (uint VectorIndex = 0; VectorIndex < inputDataCount; VectorIndex++)
			{
				CalculateGradients(VectorIndex);
				UpdateWeights();
			}
			*/
			NN.MeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)inputDataCount);
			return NN.MeanSquareError;
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	uint CDistributedBatchBackpropagation::GetHardwareThreadCount()
	{
		return thread::hardware_concurrency();
	}
}