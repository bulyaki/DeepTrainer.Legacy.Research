//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "DistributedBatchBackpropagation.h"
#include "Locker.h"
#include <iostream>
#include <thread>
#include <future>

namespace DeepTrainer
{
	using namespace Threading;

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(const CNeuralNetwork& neuralNetwork)
		: CBackpropagationBase(neuralNetwork)
		, CDistributedBase(*this, neuralNetwork)
	{
	}

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(CDistributedBatchBackpropagation&& other)
		: CBackpropagationBase(other)
		, CDistributedBase(other)
	{
	}

	CDistributedBatchBackpropagation::CDistributedBatchBackpropagation(const CDistributedBatchBackpropagation& other)
		: CBackpropagationBase(other)
		, CDistributedBase(other)
	{
	}

	CDistributedBatchBackpropagation::~CDistributedBatchBackpropagation()
	{
	}

	CDistributedBatchBackpropagation& CDistributedBatchBackpropagation::operator=(const CDistributedBatchBackpropagation& other)
	{
		if (this != &other)
		{
			CDistributedBase::operator=(other);
		}
		return *this;
	}

	CDistributedBatchBackpropagation& CDistributedBatchBackpropagation::operator=(CDistributedBatchBackpropagation&& other)
	{
		if (this != &other)
		{
			CDistributedBase::operator=(other);
		}
		return *this;
	}

}