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
		: CBackpropagation(move(other))
		, CAlgorithmBase(move(other))
		, BatchSize(move(other.BatchSize))
	{
	}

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
			CAlgorithmBase::operator=(other);
			NeuralNetwork = other.NeuralNetwork;
			BatchSize = other.BatchSize;
		}
		return *this;
	}

	CBatchBackpropagation& CBatchBackpropagation::operator=(CBatchBackpropagation&& other)
	{
		if (this != &other)
		{
			CBackpropagation::operator=(move(other));
			CAlgorithmBase::operator=(move(other));
			NeuralNetwork = move(other.NeuralNetwork);
			BatchSize = move(other.BatchSize);
		}
		return *this;
	}

	void CBatchBackpropagation::CalculateGradients(uint batchStart, uint batchEnd)
	{
		try
		{
			auto& PL = *PreviousLayer.value();
			auto& CL = *CurrentLayer.value();
			auto& NL = *NextLayer.value();

			for (uint VectorIndex = batchStart; VectorIndex < batchEnd; VectorIndex++)
			{
				*NN.NetworkInput = NN.InputData->GetColumn(VectorIndex);
				*NN.Target = NN.TargetData->GetColumn(VectorIndex);

				PropagateForward();
				NN.OutputData->SetColumn(*NN.Output, VectorIndex);

				PropagateBack();

				//for (uint layer = 1; layer < NN.LayerCount; layer++)
				{
					*CL.WeightGradient += *CL.Error * PL.NeuronOutputs->Transpose();
					PL.NeuronOutputs->Transpose(); // switch back to normal
					*CL.BiasGradient += *CL.Error;
					SetConnections(GetConnections() + (unsigned long long)(CL.WeightGradient->GetRows() * CL.WeightGradient->GetColumns()));
				}
			}
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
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