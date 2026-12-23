//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <iostream>
#include <thread>
#include <future>
#include "DistributedResilientPropagation.h"
#include "Locker.h"

namespace DeepTrainer::StaticGraph
{
	using namespace Threading;

	CDistributedResilientPropagation::CDistributedResilientPropagation(const CNeuralNetwork &neuralNetwork)
		: CResilientPropagationBase(neuralNetwork)
		, CDistributedBase(neuralNetwork)
		, CDeepTrainerAlgorithmBase(neuralNetwork)
	{
	}

	CDistributedResilientPropagation::~CDistributedResilientPropagation()
	{
	}

	CDistributedResilientPropagation::CDistributedResilientPropagation(CDistributedResilientPropagation&& other)
		: CResilientPropagationBase(std::move(other))
		, CDistributedBase(std::move(other))
		, CDeepTrainerAlgorithmBase(std::move(other))
	{
	}

	CDistributedResilientPropagation::CDistributedResilientPropagation(const CDistributedResilientPropagation& other) 
		: CResilientPropagationBase(other)
		, CDistributedBase(other)
		, CDeepTrainerAlgorithmBase(other)
	{
	}

	CDistributedResilientPropagation& CDistributedResilientPropagation::operator=(const CDistributedResilientPropagation& other)
	{
		if (this != &other)
		{
			CResilientPropagationBase::operator=(other);
			CDistributedBase::operator=(other);
			CDeepTrainerAlgorithmBase::operator=(other);
		}
		return *this;
	}

	CDistributedResilientPropagation& CDistributedResilientPropagation::operator=(CDistributedResilientPropagation&& other)
	{
		if (this != &other)
		{
			CResilientPropagationBase::operator=(std::move(other));
			CDistributedBase::operator=(std::move(other));
			CDeepTrainerAlgorithmBase::operator=(std::move(other));
		}
		return *this;
	}
}
