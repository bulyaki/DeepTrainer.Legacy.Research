//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <iostream>
#include <thread>
#include <future>
#include "DistributedResilientPropagation.h"
#include "../../Utils/Locker.h"

namespace DeepTrainer::DynamicGraph::Algorithms::Distributed
{
	using namespace DeepTrainer::DynamicGraph::Utils::Threading;

	CDistributedResilientPropagation::CDistributedResilientPropagation(const CNeuralNetwork &neuralNetwork)
		: CResilientPropagationBase(neuralNetwork)
		, CDistributedBase(neuralNetwork)
		, CAlgorithmBase(neuralNetwork)
	{
	}

	CDistributedResilientPropagation::~CDistributedResilientPropagation()
	{
	}

	CDistributedResilientPropagation::CDistributedResilientPropagation(CDistributedResilientPropagation&& other)
		: CResilientPropagationBase(move(other))
		, CDistributedBase(move(other))
		, CAlgorithmBase(move(other))
	{
	}

	CDistributedResilientPropagation::CDistributedResilientPropagation(const CDistributedResilientPropagation& other) 
		: CResilientPropagationBase(other)
		, CDistributedBase(other)
		, CAlgorithmBase(other)
	{
	}

	CDistributedResilientPropagation& CDistributedResilientPropagation::operator=(const CDistributedResilientPropagation& other)
	{
		if (this != &other)
		{
			CResilientPropagationBase::operator=(other);
			CDistributedBase::operator=(other);
			CAlgorithmBase::operator=(other);
		}
		return *this;
	}

	CDistributedResilientPropagation& CDistributedResilientPropagation::operator=(CDistributedResilientPropagation&& other)
	{
		if (this != &other)
		{
			CResilientPropagationBase::operator=(move(other));
			CDistributedBase::operator=(move(other));
			CAlgorithmBase::operator=(move(other));
		}
		return *this;
	}
}
