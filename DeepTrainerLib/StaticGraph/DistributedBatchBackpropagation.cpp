//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "DistributedBatchBackpropagation.h"
#include "Locker.h"
#include <iostream>
#include <thread>
#include <future>

namespace DeepTrainer::StaticGraph
{
	using namespace Threading;

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(const CNeuralNetwork& neuralNetwork)
		: CBackpropagationBase(neuralNetwork)
		, CDistributedBase(neuralNetwork)
		, CDeepTrainerAlgorithmBase(neuralNetwork)
	{
	}

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(CDistributedBatchBackpropagation&& other)
		: CBackpropagationBase(move(other))
		, CDistributedBase(move(other))
		, CDeepTrainerAlgorithmBase(move(other))
	{
	}

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(const CDistributedBatchBackpropagation& other)
		: CBackpropagationBase(other)
		, CDistributedBase(other)
		, CDeepTrainerAlgorithmBase(other)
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
			CDeepTrainerAlgorithmBase::operator=(other);
		}
		return *this;
	}

	CDistributedBatchBackpropagation& CDistributedBatchBackpropagation::operator=(CDistributedBatchBackpropagation&& other)
	{
		if (this != &other)
		{
			CBackpropagationBase::operator=(move(other));
			CDistributedBase::operator=(move(other));
			CDeepTrainerAlgorithmBase::operator=(move(other));
		}
		return *this;
	}
}
