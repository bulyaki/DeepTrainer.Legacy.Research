//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "Backpropagation.h"
#include "../Network/NeuralNetwork.h"
#include <iostream>

namespace DeepTrainer::DynamicGraph::Algorithms
{
	CBackpropagation::CBackpropagation(const CNeuralNetwork& neuralNetwork) 
		: CBackpropagationBase(neuralNetwork)
		, CAlgorithmBase(neuralNetwork)
	{
	}

	CBackpropagation::~CBackpropagation()
	{
	}

	CBackpropagation::CBackpropagation(CBackpropagation&& other)
		: CBackpropagation(static_cast<const CBackpropagation&>(other))
	{}

	CBackpropagation::CBackpropagation(const CBackpropagation& other)
		: CBackpropagationBase(other)
		, CAlgorithmBase(other)
	{
	}

	CBackpropagation& CBackpropagation::operator=(const CBackpropagation& other)
	{
		if (this != &other)
		{
			CBackpropagationBase::operator=(other);
		}
		return *this;
	}

	CBackpropagation& CBackpropagation::operator=(CBackpropagation&& other)
	{
		return *this = static_cast<const CBackpropagation&>(other);
	}

	double CBackpropagation::Learn()
	{
		return RunEpoch();
	}
}
