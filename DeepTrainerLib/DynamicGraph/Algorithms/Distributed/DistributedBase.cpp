//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <iostream>
#include <thread>
#include <future>
#include "../../Utils/Locker.h"
#include "DistributedBase.h"
#include "../../Network/NeuralNetwork.h"
#include "../../Network/Layers/Layer.h"
#include "../../Network/Layers/ResilientPropagationLayer.h"
#include "../../Network/Layers/InputLayer.h"
#include "../../Network/Layers/LayerCollection.h"

namespace DeepTrainer::DynamicGraph::Algorithms::Distributed
{
	using namespace DeepTrainer::DynamicGraph::Utils::Threading;

	CDistributedBase::CDistributedBase(const CNeuralNetwork& neuralNetwork)
		: CAlgorithmBase(neuralNetwork)
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Locker>())
	{
		isCancelling = false;
	}

	CDistributedBase::CDistributedBase(CDistributedBase&& other)
		: CAlgorithmBase(move(*other.NeuralNetwork))
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Locker>())
	{
		isCancelling = false;
	}

	CDistributedBase::CDistributedBase(const CDistributedBase& other)
		: CAlgorithmBase(*other.NeuralNetwork)
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>(vector<unique_ptr<CNeuralNetwork>>()))
		, locker(make_unique<Locker>())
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
			CAlgorithmBase::operator=(other);
			isCancelling = false;
		}
		return *this;
	}

	CDistributedBase& CDistributedBase::operator=(CDistributedBase&& other)
	{
		if (this != &other)
		{
			CAlgorithmBase::operator=(move(other));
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
			bool found = false;
			uint index = 1;
			while (found || !(*nn.NetworkLayers)[index].Next.has_value())
			{
				found = &((*nn.NetworkLayers)[index]) == &*CurrentLayer.value();
				if (!found) index++; else break;
			}
			auto PL = dynamic_cast<Layer&>((*nn.NetworkLayers)[index - 1]);
			auto CL = dynamic_cast<Layer&>((*nn.NetworkLayers)[index]);
			auto NL = dynamic_cast<Layer&>((*nn.NetworkLayers)[index + 1]);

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
					*CL.WeightGradient += *CL.Error * PL.NeuronOutputs->Transpose();
					PL.NeuronOutputs->Transpose(); // switch back to normal
					*CL.BiasGradient += *CL.Error;
					{
						Lock lock(*locker);
						SetConnections(GetConnections() + (unsigned long long)(CL.WeightGradient->GetRows() * CL.WeightGradient->GetColumns()));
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
				auto inputLayer = dynamic_cast<InputLayer&>((*NN.NetworkLayers)[0]);
				auto distInputLayer = dynamic_cast<InputLayer&>((*(*(*distributedNeuralNetworks)[distIndex]).NetworkLayers)[0]);
				*inputLayer.NeuronOutputs += *distInputLayer.NeuronOutputs;
				for (uint layer = 1; layer < NN.LayerCount; layer++)
				{
					auto &L = dynamic_cast<Layer&>((*NN.NetworkLayers)[layer]);
					auto &dL = dynamic_cast<Layer&>((*(*(*distributedNeuralNetworks)[distIndex]).NetworkLayers)[layer]);

					if (isCancelling) return 0.0;
					*L.WeightGradient += *dL.WeightGradient;
					*L.BiasGradient += *dL.BiasGradient;
					*L.NeuronOutputs += *dL.NeuronOutputs;
				}
			}

			UpdateWeights();

			for (auto &d : (*distributedNeuralNetworks))
			{
				if (isCancelling) return 0.0;
				auto inputLayer = dynamic_cast<InputLayer&>((*NN.NetworkLayers)[0]);
				auto distInputLayer = dynamic_cast<InputLayer&>((*d->NetworkLayers)[0]);
				*inputLayer.NeuronOutputs += *distInputLayer.NeuronOutputs;
				for (uint layer = 1; layer < NN.LayerCount; layer++)
				{
					auto L = dynamic_cast<Layer&>((*NN.NetworkLayers)[layer]);
					auto dL = dynamic_cast<Layer&>((*d->NetworkLayers)[layer]);

					if (isCancelling) return 0.0;
					*dL.Weight = *L.Weight;
					*dL.Bias = *L.Bias;
					*dL.PreviousWeightGradient = *dL.WeightGradient;
					*dL.PreviousBiasGradient = *dL.BiasGradient;
					dL.WeightGradient->Zero();
					dL.BiasGradient->Zero();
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
