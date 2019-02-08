//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagation.h"
#include "Locker.h"
#include <iostream>
#include <thread>

namespace DeepTrainer::StaticGraph
{
	CResilientPropagation::CResilientPropagation(const CNeuralNetwork &neuralNetwork)
		: CResilientPropagationBase(neuralNetwork)
		, CDeepTrainerAlgorithmBase(neuralNetwork)
	{
	}

	CResilientPropagation::CResilientPropagation(CResilientPropagation&& other)
		: CResilientPropagationBase(move(other))
		, CDeepTrainerAlgorithmBase(move(other))
	{
	}

	CResilientPropagation::CResilientPropagation(const CResilientPropagation& other)
		: CResilientPropagationBase(other)
		, CDeepTrainerAlgorithmBase(other)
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
			CDeepTrainerAlgorithmBase::operator=(other);
		}
		return *this;
	}

	CResilientPropagation& CResilientPropagation::operator=(CResilientPropagation&& other)
	{
		if (this != &other)
		{
			CResilientPropagationBase::operator=(move(other));
			CDeepTrainerAlgorithmBase::operator=(move(other));
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	void CResilientPropagation::CalculateGradients()
	{
		try
		{
			auto inputDataCount = NN.InputData->GetColumns();
			for (uint VectorIndex = 0; VectorIndex < inputDataCount; VectorIndex++)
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

	double CResilientPropagation::Learn()
	{
		try
		{
			auto inputDataCount = NN.InputData->GetColumns();
			if (NN.TestSetRatio != 0)
			{
				if ((NN.Iteration % NN.TestingFrequency) == 0)
				{
					TempMeanSquareError = 0;
					Test();
					NN.TestMeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)inputDataCount);
				}
			}
			TempMeanSquareError = 0;

			CalculateGradients();
			UpdateWeights();

			NN.MeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)inputDataCount);
			NN.Iteration++;


			return NN.MeanSquareError;
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

}