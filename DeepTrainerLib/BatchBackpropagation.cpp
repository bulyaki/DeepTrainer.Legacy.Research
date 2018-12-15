//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "Backpropagation.h"
#include <iostream>

#include "BatchBackpropagation.h"

namespace DeepTrainer
{

	CBatchBackpropagation::CBatchBackpropagation(const CNeuralNetwork& neuralNetwork)
		: CBackpropagation(neuralNetwork)
		, BatchSize(1)
	{
	}

	CBatchBackpropagation::CBatchBackpropagation(CBatchBackpropagation&& other)
		: CBackpropagation(other)
		, BatchSize(move(other.BatchSize))
	{
	}

	CBatchBackpropagation::CBatchBackpropagation(const CBatchBackpropagation& other)
		: CBackpropagation(other)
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
			NeuralNetwork = other.NeuralNetwork;
			BatchSize = other.BatchSize;
		}
		return *this;
	}

	CBatchBackpropagation& CBatchBackpropagation::operator=(CBatchBackpropagation&& other)
	{
		if (this != &other)
		{
			NeuralNetwork = move(other.NeuralNetwork);
			BatchSize = move(other.BatchSize);
		}
		return *this;
	}

	void CBatchBackpropagation::CalculateGradients(uint batchStart, uint batchEnd)
	{
		try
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
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CBatchBackpropagation::UpdateWeights()
	{
		MatrixType PatternCount = NN.InputData->GetColumns();
		for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
		{
			NN.Weight[layer] += (NN.WeightGradient[layer] * (-LearnRate) * Momentum + NN.PreviousWeightGradient[layer] * (1.0 - Momentum)) / PatternCount;
				//- NN.WeightGradient[layer] * L2Multiplier(PatternCount);

			NN.PreviousWeightGradient[layer] = NN.WeightGradient[layer];
			NN.WeightGradient[layer] = 0.0;

			NN.PreviousBiasGradient[layer] = NN.BiasGradient[layer];
			NN.BiasGradient[layer] = 0.0;
		}
	}

	double CBatchBackpropagation::Learn()
	{
		try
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
			NN.MeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)inputDataCount);
			return NN.MeanSquareError;
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}
}