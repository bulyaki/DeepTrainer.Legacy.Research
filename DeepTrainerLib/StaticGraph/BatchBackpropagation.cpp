//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "Backpropagation.h"
#include <iostream>

#include "BatchBackpropagation.h"

namespace DeepTrainer::StaticGraph
{

	CBatchBackpropagation::CBatchBackpropagation(const CNeuralNetwork& neuralNetwork)
		: CBackpropagation(neuralNetwork)
		, CDeepTrainerAlgorithmBase(neuralNetwork)
		, BatchSize(1)
	{
	}

	CBatchBackpropagation::CBatchBackpropagation(CBatchBackpropagation&& other)
		: CBackpropagation(std::move(other))
		, CDeepTrainerAlgorithmBase(std::move(other))
		, BatchSize(std::move(other.BatchSize))
	{
	}

	CBatchBackpropagation::CBatchBackpropagation(const CBatchBackpropagation& other)
		: CBackpropagation(other)
		, CDeepTrainerAlgorithmBase(other)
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
			CDeepTrainerAlgorithmBase::operator=(other);
			NeuralNetwork = other.NeuralNetwork;
			BatchSize = other.BatchSize;
		}
		return *this;
	}

	CBatchBackpropagation& CBatchBackpropagation::operator=(CBatchBackpropagation&& other)
	{
		if (this != &other)
		{
			CBackpropagation::operator=(std::move(other));
			CDeepTrainerAlgorithmBase::operator=(std::move(other));
			NeuralNetwork = std::move(other.NeuralNetwork);
			BatchSize = std::move(other.BatchSize);
		}
		return *this;
	}

	void CBatchBackpropagation::CalculateGradients(uint batchStart, uint batchEnd)
	{
		for (uint VectorIndex = batchStart; VectorIndex < batchEnd; VectorIndex++)
		{
			*NN.NetworkInput = NN.InputData->GetColumn(VectorIndex);
			*NN.Target = NN.TargetData->GetColumn(VectorIndex);

			PropagateForward();
			NN.OutputData->SetColumn(*NN.Output, VectorIndex);

			PropagateBack();

			for (uint layer = 1; layer < NN.LayerCount; layer++)
			{
				NN.WeightGradient[layer] += NN.Error[layer] * NN.NeuronOutputs[layer - 1].Transpose();
				NN.NeuronOutputs[layer - 1].Transpose(); // switch back to normal
				NN.BiasGradient[layer] += NN.Error[layer];
				Connections += (unsigned long long)(NN.WeightGradient[layer].GetRows() * NN.WeightGradient[layer].GetColumns());
			}
		}
	}

	double CBatchBackpropagation::Learn()
	{
		auto BatchPosition = 0u;
		auto BatchEndPosition = 0u;
		TempMeanSquareError = 0;
		auto inputDataCount = NN.InputData->GetColumns();
		while (BatchPosition < inputDataCount)
		{
			if (BatchPosition >= inputDataCount)
			{
				BatchPosition = 0;
			}
			BatchEndPosition = BatchPosition + BatchSize;
			if (BatchEndPosition > inputDataCount)
			{
				BatchEndPosition = inputDataCount;
			}

			CalculateGradients(BatchPosition, BatchEndPosition);

			UpdateWeights();

			BatchPosition = BatchEndPosition;
		}
		NN.MeanSquareError = TempMeanSquareError / inputDataCount;
		return NN.MeanSquareError;
	}
}