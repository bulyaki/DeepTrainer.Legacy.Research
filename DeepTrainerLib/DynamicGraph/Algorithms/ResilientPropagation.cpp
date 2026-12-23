//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagation.h"
#include "../Utils/Locker.h"
#include "../Network/NeuralNetwork.h"
#include <iostream>
#include <thread>

namespace DeepTrainer::DynamicGraph::Algorithms
{
	CResilientPropagation::CResilientPropagation(const CNeuralNetwork &neuralNetwork)
		: CResilientPropagationBase(neuralNetwork)
		, CAlgorithmBase(neuralNetwork)
	{
	}

	CResilientPropagation::CResilientPropagation(CResilientPropagation&& other)
		: CResilientPropagationBase(std::move(other))
		, CAlgorithmBase(std::move(other))
	{
	}

	CResilientPropagation::CResilientPropagation(const CResilientPropagation& other)
		: CResilientPropagationBase(other)
		, CAlgorithmBase(other)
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
			CAlgorithmBase::operator=(other);
		}
		return *this;
	}

	CResilientPropagation& CResilientPropagation::operator=(CResilientPropagation&& other)
	{
		if (this != &other)
		{
			CResilientPropagationBase::operator=(std::move(other));
			CAlgorithmBase::operator=(std::move(other));
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	void CResilientPropagation::CalculateGradients()
	{
		auto& PL = *PreviousLayer.value();
		auto& CL = *CurrentLayer.value();
		auto& NL = *NextLayer.value();

		auto inputDataCount = NN.InputData->GetColumns();
		for (uint VectorIndex = 0; VectorIndex < inputDataCount; VectorIndex++)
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