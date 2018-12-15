//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "Backpropagation.h"
#include <iostream>

namespace DeepTrainer
{
	CBackpropagation::CBackpropagation(const CNeuralNetwork& neuralNetwork) 
		: CBackpropagationBase(neuralNetwork)
		, Momentum(0.6)
	{
	}

	CBackpropagation::~CBackpropagation()
	{
	}

	CBackpropagation::CBackpropagation(CBackpropagation&& other)
		: CBackpropagationBase(other)
		, Momentum(move(other.Momentum))
	{
	}

	CBackpropagation::CBackpropagation(const CBackpropagation& other)
		: CBackpropagationBase(other)
		, Momentum(other.Momentum)
	{
	}

	CBackpropagation& CBackpropagation::operator=(const CBackpropagation& other)
	{
		if (this != &other)
		{
			NeuralNetwork = other.NeuralNetwork;
		}
		return *this;
	}

	CBackpropagation& CBackpropagation::operator=(CBackpropagation&& other)
	{
		if (this != &other)
		{
			NeuralNetwork = move(other.NeuralNetwork);
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	void CBackpropagation::CalculateGradients(unsigned int vectorIndex)
	{
		try
		{
			*NN.NetworkInput = NN.InputData->GetColumn(vectorIndex);
			*NN.Target = NN.TargetData->GetColumn(vectorIndex);

			PropagateForward();
			NN.OutputData->SetColumn(*NN.Output, vectorIndex);

			PropagateBack();
			for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
			{
				NN.WeightGradient[layer] += NN.Error[layer] * NN.NeuronOutputs[layer - 1].Transpose();
				NN.NeuronOutputs[layer - 1].Transpose(); // switch back to normal
				NN.BiasGradient[layer] += NN.Error[layer];
				Connections += NN.WeightGradient[layer].GetRows() * NN.WeightGradient[layer].GetColumns();
			}
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CBackpropagation::UpdateWeights()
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

	double CBackpropagation::Learn()
	{
		try
		{
			TempMeanSquareError = 0;
			auto inputDataCount = NN.InputData->GetColumns();
			for (unsigned int VectorIndex = 0; VectorIndex < inputDataCount; VectorIndex++)
			{
				CalculateGradients(VectorIndex);
				UpdateWeights();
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