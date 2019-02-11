//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <exception>
#include <iostream>
#include <stdexcept>
#include <stdlib.h>
#include "ActivationFactory.h"
#include "BackpropagationBase.h"

namespace DeepTrainer::StaticGraph
{
	CBackpropagationBase::CBackpropagationBase(const CNeuralNetwork &neuralNetwork)
		: CDeepTrainerAlgorithmBase(neuralNetwork)
		, LearnRate(0.003f)
		, Momentum(0.6f)
		, L2Lambda(0.0f)
	{
	}

	CBackpropagationBase::CBackpropagationBase(CBackpropagationBase&& other)
		: CDeepTrainerAlgorithmBase(move(*other.NeuralNetwork))
		, LearnRate(move(other.LearnRate))
		, Momentum(move(other.Momentum))
		, L2Lambda(move(other.L2Lambda))
	{
	}

	CBackpropagationBase::CBackpropagationBase(const CBackpropagationBase& other)
		: CDeepTrainerAlgorithmBase(*other.NeuralNetwork)
		, LearnRate(other.LearnRate)
		, Momentum(other.Momentum)
		, L2Lambda(other.L2Lambda)
	{
	}

	CBackpropagationBase::~CBackpropagationBase()
	{
	}

	CBackpropagationBase& CBackpropagationBase::operator=(const CBackpropagationBase& other)
	{
		if (this != &other)
		{
			CDeepTrainerAlgorithmBase::operator=(other);
			LearnRate = other.LearnRate;
			Momentum = other.Momentum;
			L2Lambda = other.L2Lambda;
		}
		return *this;
	}

	CBackpropagationBase& CBackpropagationBase::operator=(CBackpropagationBase&& other)
	{
		if (this != &other)
		{
			CDeepTrainerAlgorithmBase::operator=(move(other));
			LearnRate = move(other.LearnRate);
			Momentum = move(other.Momentum);
			L2Lambda = move(other.L2Lambda);
		}
		return *this;
	}

	void CBackpropagationBase::SetLearnRate(MatrixType value) { this->LearnRate = value; }
	void CBackpropagationBase::SetMomentum(MatrixType value) { this->Momentum = value; }
	void CBackpropagationBase::SetL2Lambda(MatrixType value) { this->L2Lambda = value; }
	MatrixType CBackpropagationBase::GetLearnRate() { return LearnRate; }
	MatrixType CBackpropagationBase::GetMomentum() { return Momentum; }
	MatrixType CBackpropagationBase::GetL2Lambda() { return L2Lambda; }

	void CBackpropagationBase::UpdateWeights()
	{
		for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
		{
			NN.Weight[layer] += 
				(NN.PreviousWeightGradient[layer] * (1.0f - Momentum) 
					+ NN.WeightGradient[layer] * Momentum * -LearnRate - (NN.Weight[layer] * L2Lambda)) 
				/ (MatrixType)NN.InputData->GetColumns();

			NN.PreviousWeightGradient[layer] = NN.WeightGradient[layer];
			NN.WeightGradient[layer].Zero();

			NN.PreviousBiasGradient[layer] = NN.BiasGradient[layer];
			NN.BiasGradient[layer].Zero();
		}
	}
}