//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <iostream>
#include <thread>
#include <future>
#include "DistributedResilientPropagation.h"
#include "Locker.h"

namespace DeepTrainer
{
	using namespace Threading;

	CDistributedResilientPropagation::CDistributedResilientPropagation(const CNeuralNetwork &neuralNetwork)
		: CResilientPropagationBase(neuralNetwork)
		, CDistributedBase(*this, neuralNetwork)
	{
	}

	CDistributedResilientPropagation::~CDistributedResilientPropagation()
	{
	}

	CDistributedResilientPropagation::CDistributedResilientPropagation(CDistributedResilientPropagation&& other)
		: CResilientPropagationBase(other)
		, CDistributedBase(other)
	{
	}

	CDistributedResilientPropagation::CDistributedResilientPropagation(const CDistributedResilientPropagation& other) 
		: CResilientPropagationBase(other)
		, CDistributedBase(other)
	{
	}

	CDistributedResilientPropagation& CDistributedResilientPropagation::operator=(const CDistributedResilientPropagation& other)
	{
		if (this != &other)
		{
		}
		return *this;
	}

	CDistributedResilientPropagation& CDistributedResilientPropagation::operator=(CDistributedResilientPropagation&& other)
	{
		if (this != &other)
		{
		}
		return *this;
	}
}
