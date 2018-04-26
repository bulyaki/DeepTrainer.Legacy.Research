//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "Backpropagation.h"
#include <iostream>

CBackpropagation::CBackpropagation(CNeuralNetwork neuralNetwork) :
	CBackpropagationBase(neuralNetwork),
	BatchSize(50)
{
}

CBackpropagation::~CBackpropagation()
{
}

CBackpropagation::CBackpropagation(CBackpropagation&& other) : 
	CBackpropagationBase(other),
	BatchSize(move(other.BatchSize))
{

}
CBackpropagation::CBackpropagation(const CBackpropagation& other) :
	CBackpropagationBase(other),
	BatchSize(other.BatchSize)
{

}
CBackpropagation& CBackpropagation::operator=(const CBackpropagation& other)
{
	if (this != &other)
	{
		NeuralNetwork = other.NeuralNetwork;
		BatchSize = other.BatchSize;
	}
	return *this;
}

CBackpropagation& CBackpropagation::operator=(CBackpropagation&& other)
{
	if (this != &other)
	{
		NeuralNetwork = move(other.NeuralNetwork);
		BatchSize = move(other.BatchSize);
	}
	return *this;
}

double CBackpropagation::Learn()
{
	try
	{
		auto BatchPosition = 0u;
		auto BatchEndPosition = 0u;
		TempMeanSquareError = 0;
		while (BatchEndPosition < NN.InputData->GetColumns() - 2)
		{
			if (BatchPosition >= NN.InputData->GetColumns() - 1)
			{
				BatchPosition = 0;
			}
			BatchEndPosition = BatchPosition + BatchSize;
			if (BatchEndPosition >= NN.InputData->GetColumns() - 1)
			{
				BatchEndPosition = NN.InputData->GetColumns() - 1;
			}

			for (unsigned int VectorIndex = BatchPosition; VectorIndex < BatchEndPosition; VectorIndex++)
			{
				*NN.NetworkInput = NN.InputData->GetColumn(VectorIndex);
				*NN.Target = NN.TargetData->GetColumn(VectorIndex);
				PropagateForward();
				NN.OutputData->SetColumn(*NN.Output, VectorIndex);

				PropagateBack();

				for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
				{
					NN.WeightGradient[layer] += NN.Error[layer] * NN.NeuronOutputs[layer - 1].Transpose();

					NN.NeuronOutputs[layer - 1].Transpose(); // switch back to normal
					NN.BiasGradient[layer] += NN.Error[layer];

					Connections += NN.WeightGradient[layer].GetRows() * NN.WeightGradient[layer].GetColumns();

				}
			}

			for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
			{
				NN.Weight[layer] +=
					(NN.PreviousWeightGradient[layer] * (1.0 - 0.6)
						+ NN.WeightGradient[layer] * 0.6 * -0.001)
					/ NN.InputData->GetColumns();

				NN.PreviousWeightGradient[layer] = NN.WeightGradient[layer];
				NN.WeightGradient[layer] = 0.0;

				NN.PreviousBiasGradient[layer] = NN.BiasGradient[layer];
				NN.BiasGradient[layer] = 0.0;
			}
			BatchPosition = BatchEndPosition;
		}
		NN.MeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)NN.InputData->GetColumns());
		return NN.MeanSquareError;
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}
