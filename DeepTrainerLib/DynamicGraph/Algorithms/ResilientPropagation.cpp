//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagation.h"
#include "../Utils/Locker.h"
#include "../Network/NeuralNetwork.h"
#include <iostream>
#include <thread>

namespace DeepTrainer::DynamicGraph::Algorithms
{
	CResilientPropagation::CResilientPropagation(const CNeuralNetwork &neuralNetwork)
		: CResilientPropagationBase(neuralNetwork)
		, CAlgorithmBase(neuralNetwork)
	{
	}

	CResilientPropagation::CResilientPropagation(CResilientPropagation&& other)
		: CResilientPropagation(static_cast<const CResilientPropagation&>(other))
	{}

	CResilientPropagation::CResilientPropagation(const CResilientPropagation& other)
		: CResilientPropagationBase(other)
		, CAlgorithmBase(other)
	{
	}

	CResilientPropagation::~CResilientPropagation()
	{
	}

	CResilientPropagation& CResilientPropagation::operator=(const CResilientPropagation& other)
	{
		if (this != &other)
		{
			CResilientPropagationBase::operator=(other);
		}
		return *this;
	}

	CResilientPropagation& CResilientPropagation::operator=(CResilientPropagation&& other)
	{
		return *this = static_cast<const CResilientPropagation&>(other);
	}

	double CResilientPropagation::Learn()
	{
		return RunEpoch();
	}
}
