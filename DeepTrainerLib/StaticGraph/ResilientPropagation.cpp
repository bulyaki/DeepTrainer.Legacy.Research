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
		: CResilientPropagationBase(std::move(other))
		, CDeepTrainerAlgorithmBase(std::move(other))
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
			CResilientPropagationBase::operator=(std::move(other));
			CDeepTrainerAlgorithmBase::operator=(std::move(other));
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	void CResilientPropagation::CalculateGradients()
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

	double CResilientPropagation::Learn()
	{
		auto inputDataCount = NN.InputData->GetColumns();
		if (NN.TestSetRatio != 0 && NN.TestingFrequency && NN.TestInputData && NN.TestInputData->GetColumns())
		{
			if ((NN.Iteration % NN.TestingFrequency) == 0)
			{
				TempMeanSquareError = 0;
				Test();
				NN.TestMeanSquareError = TempMeanSquareError / NN.TestInputData->GetColumns();
			}
		}
		TempMeanSquareError = 0;

		CalculateGradients();
		UpdateWeights();

		NN.MeanSquareError = TempMeanSquareError / inputDataCount;
		NN.Iteration++;

		return NN.MeanSquareError;
	}

}