//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "../BackpropagationBase.h"
#include "DistributedBatchBackpropagation.h"
#include "../../Utils/Locker.h"
#include <iostream>
#include <thread>
#include <future>

namespace DeepTrainer::DynamicGraph::Algorithms::Distributed
{
	using namespace DeepTrainer::DynamicGraph::Utils::Threading;

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(const CNeuralNetwork& neuralNetwork)
		: CBackpropagationBase(neuralNetwork)
		, CDistributedBase(neuralNetwork)
		, CAlgorithmBase(neuralNetwork)
	{
	}

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(CDistributedBatchBackpropagation&& other)
		: CBackpropagationBase(move(other))
		, CDistributedBase(move(other))
		, CAlgorithmBase(move(other))
	{
	}

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(const CDistributedBatchBackpropagation& other)
		: CBackpropagationBase(other)
		, CDistributedBase(other)
		, CAlgorithmBase(other)
	{
	}

	CDistributedBatchBackpropagation::~CDistributedBatchBackpropagation()
	{
	}

	CDistributedBatchBackpropagation& CDistributedBatchBackpropagation::operator=(const CDistributedBatchBackpropagation& other)
	{
		if (this != &other)
		{
			CBackpropagationBase::operator=(other);
			CDistributedBase::operator=(other);
			CAlgorithmBase::operator=(other);
		}
		return *this;
	}

	CDistributedBatchBackpropagation& CDistributedBatchBackpropagation::operator=(CDistributedBatchBackpropagation&& other)
	{
		if (this != &other)
		{
			CBackpropagationBase::operator=(move(other));
			CDistributedBase::operator=(move(other));
			CAlgorithmBase::operator=(move(other));
		}
		return *this;
	}
}
