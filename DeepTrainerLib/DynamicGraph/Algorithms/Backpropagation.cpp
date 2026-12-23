//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "BackpropagationBase.h"
#include "Backpropagation.h"
#include "../Network/NeuralNetwork.h"
#include <iostream>

namespace DeepTrainer::DynamicGraph::Algorithms
{
	CBackpropagation::CBackpropagation(const CNeuralNetwork& neuralNetwork) 
		: CBackpropagationBase(neuralNetwork)
		, CAlgorithmBase(neuralNetwork)
	{
	}

	CBackpropagation::~CBackpropagation()
	{
	}

	CBackpropagation::CBackpropagation(CBackpropagation&& other)
		: CBackpropagationBase(std::move(other))
		, CAlgorithmBase(std::move(other))
	{
	}

	CBackpropagation::CBackpropagation(const CBackpropagation& other)
		: CBackpropagationBase(other)
		, CAlgorithmBase(other)
	{
	}

	CBackpropagation& CBackpropagation::operator=(const CBackpropagation& other)
	{
		if (this != &other)
		{
			CBackpropagationBase::operator=(other);
			CAlgorithmBase::operator=(other);
		}
		return *this;
	}

	CBackpropagation& CBackpropagation::operator=(CBackpropagation&& other)
	{
		if (this != &other)
		{
			CBackpropagationBase::operator=(std::move(other));
			CAlgorithmBase::operator=(std::move(other));
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	void CBackpropagation::CalculateGradients(unsigned int vectorIndex)
	{
		*NN.NetworkInput = NN.InputData->GetColumn(vectorIndex);
		*NN.Target = NN.TargetData->GetColumn(vectorIndex);

		PropagateForward();
		NN.OutputData->SetColumn(*NN.Output, vectorIndex);

		PropagateBack();

		auto& PL = *PreviousLayer.value();
		auto& CL = *CurrentLayer.value();
		auto& NL = *NextLayer.value();

		//for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
		{
			*CL.WeightGradient += *CL.Error * PL.NeuronOutputs->Transpose();
			PL.NeuronOutputs->Transpose(); // switch back to normal
			*CL.BiasGradient += *CL.Error;
			Connections += CL.WeightGradient->GetRows() * CL.WeightGradient->GetColumns();
		}
	}

	double CBackpropagation::Learn()
	{
		TempMeanSquareError = 0;
		auto inputDataCount = NN.InputData->GetColumns();
		for (unsigned int VectorIndex = 0; VectorIndex < inputDataCount; VectorIndex++)
		{
			CalculateGradients(VectorIndex);
			UpdateWeights();
		}
		NN.MeanSquareError = TempMeanSquareError / inputDataCount;
		return NN.MeanSquareError;
	}
}