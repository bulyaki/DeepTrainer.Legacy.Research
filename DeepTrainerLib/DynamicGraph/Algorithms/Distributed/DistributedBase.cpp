//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <algorithm>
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
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>())
		, locker(make_unique<Locker>())
	{
	}

	CDistributedBase::CDistributedBase(CDistributedBase&& other)
		: CAlgorithmBase(std::move(*other.NeuralNetwork))
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>())
		, locker(make_unique<Locker>())
	{
	}

	CDistributedBase::CDistributedBase(const CDistributedBase& other)
		: CAlgorithmBase(*other.NeuralNetwork)
		, distributedNeuralNetworks(make_unique<vector<unique_ptr<CNeuralNetwork>>>())
		, locker(make_unique<Locker>())
	{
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
			distributedNeuralNetworks->clear();
			isCancelling = false;
		}
		return *this;
	}

	CDistributedBase& CDistributedBase::operator=(CDistributedBase&& other)
	{
		if (this != &other)
		{
			CAlgorithmBase::operator=(std::move(other));
			distributedNeuralNetworks->clear();
			isCancelling = false;
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	void CDistributedBase::CalculateGradients(uint start, uint end, uint index)
	{
		auto& nn = *distributedNeuralNetworks->at(index);
		nn.MeanSquareError = 0;
		for (uint column = start; column < end && !isCancelling; ++column)
		{
			*nn.NetworkInput = nn.InputData->GetColumn(column);
			*nn.Target = nn.TargetData->GetColumn(column);
			PropagateForward(nn);
			nn.OutputData->SetColumn(*nn.Output, column);
			PropagateBack(nn);
			for (uint layer = 1; layer < nn.LayerCount; ++layer)
			{
				auto& current = (*nn.Layers)[layer];
				auto& previous = (*nn.Layers)[layer - 1];
				*current.WeightGradient += *current.Error * previous.NeuronOutputs->Transpose();
				previous.NeuronOutputs->Transpose();
				*current.BiasGradient += *current.Error;
			}
		}
	}

	double CDistributedBase::Learn()
	{
		Lock training(*locker);
		if (isCancelling) return 0.0;
		if (!NN.InputData || !NN.TargetData || NN.InputData->GetColumns() == 0 ||
			NN.InputData->GetColumns() != NN.TargetData->GetColumns())
			throw std::invalid_argument("Training requires matching, nonempty input and target data");

		const uint samples = NN.InputData->GetColumns();
		const uint threads = (std::max)(1u, std::thread::hardware_concurrency());
		const uint count = (std::min)(threads, samples);
		auto& workers = *distributedNeuralNetworks;
		if (workers.size() != count || workers.front()->InputData != NN.InputData ||
			workers.front()->TargetData != NN.TargetData || workers.front()->OutputData != NN.OutputData)
		{
			workers.clear();
			workers.reserve(count);
			for (uint index = 0; index < count; ++index)
				workers.push_back(make_unique<CNeuralNetwork>(NN));
		}
		for (auto& worker : workers)
		{
			for (uint layer = 1; layer < NN.LayerCount; ++layer)
			{
				auto& target = (*worker->Layers)[layer];
				const auto& source = (*NN.Layers)[layer];
				*target.Weight = *source.Weight;
				*target.Bias = *source.Bias;
				target.WeightGradient->Zero();
				target.BiasGradient->Zero();
			}
		}

		// Futures belong to this invocation. They join on every exit, including failed launches.
		vector<future<void>> tasks;
		tasks.reserve(count);
		for (uint index = 0; index < count; ++index)
		{
			const auto begin = static_cast<uint>(static_cast<unsigned long long>(index) * samples / count);
			const auto end = static_cast<uint>(static_cast<unsigned long long>(index + 1) * samples / count);
			tasks.emplace_back(std::async(std::launch::async, &CDistributedBase::CalculateGradients,
				this, begin, end, index));
		}
		for (auto& task : tasks) task.get();
		if (isCancelling) return 0.0;

		// Merge only completed batches, in a stable order, on the calling thread.
		TempMeanSquareError = 0;
		for (const auto& entry : workers)
		{
			auto& worker = *entry;
			TempMeanSquareError += worker.MeanSquareError;
			for (uint layer = 1; layer < NN.LayerCount; ++layer)
			{
				auto& target = (*NN.Layers)[layer];
				const auto& source = (*worker.Layers)[layer];
				*target.WeightGradient += *source.WeightGradient;
				*target.BiasGradient += *source.BiasGradient;
			}
		}
		for (uint layer = 1; layer < NN.LayerCount; ++layer)
		{
			const auto& weights = *(*NN.Layers)[layer].Weight;
			SetConnections(GetConnections() + static_cast<unsigned long long>(samples) *
				weights.GetRows() * weights.GetColumns());
		}
		UpdateWeights();
		NN.MeanSquareError = static_cast<double>(TempMeanSquareError / samples);
		return NN.MeanSquareError;
	}

	void CDistributedBase::Stop()
	{
		isCancelling = true;
	}
}
