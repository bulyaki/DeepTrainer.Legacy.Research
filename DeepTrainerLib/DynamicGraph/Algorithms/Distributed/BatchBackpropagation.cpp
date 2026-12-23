//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "../BackpropagationBase.h"
#include "../Backpropagation.h"
#include "BatchBackpropagation.h"
#include "../../Network/NeuralNetwork.h"
#include <iostream>

namespace DeepTrainer::DynamicGraph::Algorithms::Distributed
{
	CBatchBackpropagation::CBatchBackpropagation(const CNeuralNetwork& neuralNetwork)
		: CBackpropagation(neuralNetwork)
		, CAlgorithmBase(neuralNetwork)
		, BatchSize(1)
	{
	}

	CBatchBackpropagation::CBatchBackpropagation(CBatchBackpropagation&& other)
		: CBatchBackpropagation(static_cast<const CBatchBackpropagation&>(other))
	{}

	CBatchBackpropagation::CBatchBackpropagation(const CBatchBackpropagation& other)
		: CBackpropagation(other)
		, CAlgorithmBase(other)
		, BatchSize(other.BatchSize)
	{
	}

	CBatchBackpropagation::~CBatchBackpropagation()
	{
	}

	CBatchBackpropagation& CBatchBackpropagation::operator=(const CBatchBackpropagation& other)
	{
		if (this != &other)
		{
			CBackpropagation::operator=(other);
			BatchSize = other.BatchSize;
		}
		return *this;
	}

	CBatchBackpropagation& CBatchBackpropagation::operator=(CBatchBackpropagation&& other)
	{
		return *this = static_cast<const CBatchBackpropagation&>(other);
	}

	double CBatchBackpropagation::Learn()
	{
		if (!BatchSize) throw invalid_argument("Batch size must be positive");
		return RunEpoch(BatchSize);
	}
}
