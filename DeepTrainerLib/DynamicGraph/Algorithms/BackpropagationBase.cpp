//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <exception>
#include <iostream>
#include <stdexcept>
#include <stdlib.h>
#include "ActivationFactory.h"
#include "BackpropagationBase.h"
#include "../Network/Layers/LayerFactory.h"
#include "../Network/NeuralNetwork.h"

namespace DeepTrainer::DynamicGraph::Algorithms
{
	CBackpropagationBase::CBackpropagationBase(const CNeuralNetwork &neuralNetwork)
		: CAlgorithmBase(neuralNetwork)
		, LearnRate(0.003f)
		, Momentum(0.6f)
		, L2Lambda(0.0f)
	{
	}

	CBackpropagationBase::CBackpropagationBase(CBackpropagationBase&& other)
		: CAlgorithmBase(std::move(*other.NeuralNetwork))
		, LearnRate(std::move(other.LearnRate))
		, Momentum(std::move(other.Momentum))
		, L2Lambda(std::move(other.L2Lambda))
	{
	}

	CBackpropagationBase::CBackpropagationBase(const CBackpropagationBase& other)
		: CAlgorithmBase(*other.NeuralNetwork)
		, LearnRate(other.LearnRate)
		, Momentum(other.Momentum)
		, L2Lambda(other.L2Lambda)
	{
	}

	CBackpropagationBase::~CBackpropagationBase()
	{
	}

	shared_ptr<Layer> CBackpropagationBase::LayerFactoryCreate(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount)
	{
		return LayerFactory::Create(activation, currentLayerNeuronCount, previousLayerNeuronCount);
	}

	CBackpropagationBase& CBackpropagationBase::operator=(const CBackpropagationBase& other)
	{
		if (this != &other)
		{
			CAlgorithmBase::operator=(other);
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
			CAlgorithmBase::operator=(std::move(other));
			LearnRate = std::move(other.LearnRate);
			Momentum = std::move(other.Momentum);
			L2Lambda = std::move(other.L2Lambda);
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
		//for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
		{
			auto& N = *CurrentLayer.value();

			*N.Weight += 
				(*N.PreviousWeightGradient * (1.0f - Momentum) 
					+ *N.WeightGradient * Momentum * -LearnRate - (*N.Weight * L2Lambda)) 
				/ (float)NN.InputData->GetColumns();

			*N.PreviousWeightGradient = *N.WeightGradient;
			N.WeightGradient->Zero();

			*N.PreviousBiasGradient = *N.BiasGradient;
			N.BiasGradient->Zero();
		}
	}
}