//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagationBase.h"
#include "../Network/NeuralNetwork.h"
#include "../Network/Layers/Layer.h"
#include "../Network/Layers/LayerFactory.h"
#include "../Network/Layers/LayerCollection.h"

namespace DeepTrainer::DynamicGraph::Algorithms
{
	CResilientPropagationBase::CResilientPropagationBase(const CNeuralNetwork &neuralNetwork)
		: CAlgorithmBase(neuralNetwork)
		, UpdateIncrement(1.2f)
		, UpdateDecrement(0.5f)
		, UpdateMaximum(50.0f)
		, UpdateMinimum(0.000001f)
	{
	}

	CResilientPropagationBase::CResilientPropagationBase(CResilientPropagationBase&& other)
		: CAlgorithmBase(std::move(*other.NeuralNetwork))
		, UpdateIncrement(std::move(other.UpdateIncrement))
		, UpdateDecrement(std::move(other.UpdateDecrement))
		, UpdateMaximum(std::move(other.UpdateMaximum))
		, UpdateMinimum(std::move(other.UpdateMinimum))
	{
	}

	CResilientPropagationBase::CResilientPropagationBase(const CResilientPropagationBase& other)
		: CAlgorithmBase(*other.NeuralNetwork)
		, UpdateIncrement(other.UpdateIncrement)
		, UpdateDecrement(other.UpdateDecrement)
		, UpdateMaximum(other.UpdateMaximum)
		, UpdateMinimum(other.UpdateMinimum)
	{
	}

	CResilientPropagationBase::~CResilientPropagationBase()
	{
	}

	shared_ptr<Layer> CResilientPropagationBase::LayerFactoryCreate(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount)
	{
		return ResilientPropagationLayerFactory::Create(activation, currentLayerNeuronCount, previousLayerNeuronCount);
	}

	CResilientPropagationBase& CResilientPropagationBase::operator=(const CResilientPropagationBase& other)
	{
		if (this != &other)
		{
			CAlgorithmBase::operator=(other);
			UpdateIncrement = other.UpdateIncrement;
			UpdateDecrement = other.UpdateDecrement;
			UpdateMaximum = other.UpdateMaximum;
			UpdateMinimum = other.UpdateMinimum;
		}
		return *this;
	}

	CResilientPropagationBase& CResilientPropagationBase::operator=(CResilientPropagationBase&& other)
	{
		if (this != &other)
		{
			CAlgorithmBase::operator=(other);
			UpdateIncrement = std::move(other.UpdateIncrement);
			UpdateDecrement = std::move(other.UpdateDecrement);
			UpdateMaximum = std::move(other.UpdateMaximum);
			UpdateMinimum = std::move(other.UpdateMinimum);
		}
		return *this;
	}

	void CResilientPropagationBase::SetUpdateIncrement(MatrixType value) { this->UpdateIncrement = value; }
	void CResilientPropagationBase::SetUpdateDecrement(MatrixType value) { this->UpdateDecrement = value; }
	void CResilientPropagationBase::SetUpdateMinimum(MatrixType value) { this->UpdateMinimum = value; }
	void CResilientPropagationBase::SetUpdateMaximum(MatrixType value) { this->UpdateMaximum = value; }
	MatrixType CResilientPropagationBase::GetUpdateIncrement() { return UpdateIncrement; }
	MatrixType CResilientPropagationBase::GetUpdateDecrement() { return UpdateDecrement; }
	MatrixType CResilientPropagationBase::GetUpdateMinimum() { return UpdateMinimum; }
	MatrixType CResilientPropagationBase::GetUpdateMaximum() { return UpdateMaximum; }

	void CResilientPropagationBase::UpdateWeights()
	{
		NN.Update(Options());
	}
}
