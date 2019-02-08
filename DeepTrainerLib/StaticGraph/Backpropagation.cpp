//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "Backpropagation.h"
#include <iostream>

namespace DeepTrainer::StaticGraph
{
	CBackpropagation::CBackpropagation(const CNeuralNetwork& neuralNetwork) 
		: CBackpropagationBase(neuralNetwork)
		, CDeepTrainerAlgorithmBase(neuralNetwork)
	{
	}

	CBackpropagation::~CBackpropagation()
	{
	}

	CBackpropagation::CBackpropagation(CBackpropagation&& other)
		: CBackpropagationBase(move(other))
		, CDeepTrainerAlgorithmBase(move(other))
	{
	}

	CBackpropagation::CBackpropagation(const CBackpropagation& other)
		: CBackpropagationBase(other)
		, CDeepTrainerAlgorithmBase(other)
	{
	}

	CBackpropagation& CBackpropagation::operator=(const CBackpropagation& other)
	{
		if (this != &other)
		{
			CBackpropagationBase::operator=(other);
			CDeepTrainerAlgorithmBase::operator=(other);
		}
		return *this;
	}

	CBackpropagation& CBackpropagation::operator=(CBackpropagation&& other)
	{
		if (this != &other)
		{
			CBackpropagationBase::operator=(move(other));
			CDeepTrainerAlgorithmBase::operator=(move(other));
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