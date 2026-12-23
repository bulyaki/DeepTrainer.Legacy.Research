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
	{
	}

	CDistributedBase::CDistributedBase(CDistributedBase&& other)
		: CAlgorithmBase(std::move(*other.NeuralNetwork))
	{
	}

	CDistributedBase::CDistributedBase(const CDistributedBase& other)
		: CAlgorithmBase(*other.NeuralNetwork)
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
			isCancelling = false;
		}
		return *this;
	}

	CDistributedBase& CDistributedBase::operator=(CDistributedBase&& other)
	{
		if (this != &other)
		{
			CAlgorithmBase::operator=(std::move(other));
			isCancelling = false;
		}
		return *this;
	}

	double CDistributedBase::Learn()
	{
		isCancelling = false;
		return RunEpoch(0, &isCancelling);
	}

	void CDistributedBase::Stop()
	{
		isCancelling = true;
	}
}
