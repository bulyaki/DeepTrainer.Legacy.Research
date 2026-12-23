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
		for (uint layer = 1; layer < NN.LayerCount; layer++)
		{ 
			auto N = dynamic_cast<ResilientPropagationLayer&>((*NN.Layers)[layer]);
			//	WEIGHTS
			//	Product of current and previous gradients. Only their sign matters.
			*N.WeightDecision = N.WeightGradient->Signum();
			*N.WeightDecision *= N.PreviousWeightGradient->Signum();

			//	Separate the decision matrix by the sign of its content.
			//	This step is instead of the three "if" conditions.
			N.WeightDecision->SeparateBySign(*N.WeightUpdateNegative, *N.WeightUpdateZero, *N.WeightUpdatePositive);
			N.WeightDecision->SeparateBySign(*N.MetaWeightGradientNegative, *N.MetaWeightGradientZero, *N.MetaWeightGradientPositive);

			//	Determine the MetaGradient in the case of positive decision values.
			//	This happens if the current step didn't change the sign of the gradient.
			*N.MetaWeightGradientPositive *= (*N.MetaWeightGradient * UpdateIncrement);
			*N.MetaWeightGradientPositive = N.MetaWeightGradientPositive->MinimumWhereNotZero(*N.MetaWeightGradientPositive, UpdateMaximum);

			//	Determine the MetaGradient in the case of zero decision values.
			//	This happens if the previous step changed the sign of the gradient.
			*N.MetaWeightGradientZero *= *N.MetaWeightGradient;

			//	Determine the MetaGradient in the case of negative decision values.
			//	This happens if the current step changed the sign of the gradient.
			*N.MetaWeightGradientNegative *= (*N.MetaWeightGradient * UpdateDecrement);
			*N.MetaWeightGradientNegative = N.MetaWeightGradientNegative->MaximumWhereNotZero(*N.MetaWeightGradientNegative, UpdateMinimum);

			//	Determine the WeightUpdate in the case of positive decision values.
			//	This happens if the current step didn't change the sign of the gradient.
			*N.WeightUpdatePositive *= N.WeightGradient->Signum();
			*N.WeightUpdatePositive *= *N.MetaWeightGradientPositive;

			//	Determine the WeightUpdate in the case of zero decision values.
			//	This happens if the previous step changed the sign of the gradient.
			*N.WeightUpdateZero *= N.WeightGradient->Signum();
			*N.WeightUpdateZero *= *N.MetaWeightGradientZero;

			//	Determine the WeightUpdate in the case of negative decision values.
			//	This happens if the current step changed the sign of the gradient.
			*N.WeightUpdateNegative *= -*N.PreviousWeightUpdate;

			//	Change the negative gradient values  to zero.
			N.WeightGradient->Mask(*N.WeightDecision);

			//	Conjoin the three matrices to one. This is the same step as adding them
			//	together, but this function uses four copy constructors less.
			N.MetaWeightGradient->ConjoinBySign(*N.MetaWeightGradientPositive, *N.MetaWeightGradientZero, *N.MetaWeightGradientNegative);
			N.WeightUpdate->ConjoinBySign(*N.WeightUpdatePositive, *N.WeightUpdateZero, *N.WeightUpdateNegative);

			//	Update the actual weights by the weight update.
			*N.Weight += *N.WeightUpdate;

			//NN.Weight += (NN.PreviousWeightUpdate * (1.0 - 0.6) + NN.WeightUpdate * 0.6 * (-0.03));

			//	Set Previous Update and the Previous Gradient matrices.
			*N.PreviousWeightUpdate = *N.WeightUpdate;
			*N.PreviousWeightGradient = *N.WeightGradient;

			//	Set the gradient matrix to zero.
			N.WeightGradient->Zero();

			//	BIASES
			//	The method of determining the biases is the same as in the case of the weights.
			*N.BiasDecision = N.BiasGradient->Signum();
			*N.BiasDecision *= N.PreviousBiasGradient->Signum();

			N.BiasDecision->SeparateBySign(*N.BiasUpdateNegative, *N.BiasUpdateZero, *N.BiasUpdatePositive);
			N.BiasDecision->SeparateBySign(*N.MetaBiasGradientNegative, *N.MetaBiasGradientZero, *N.MetaBiasGradientPositive);

			*N.MetaBiasGradientPositive *= *N.MetaBiasGradient * UpdateIncrement;
			*N.MetaBiasGradientPositive = N.MetaBiasGradientPositive->MinimumWhereNotZero(*N.MetaBiasGradientPositive, UpdateMaximum);

			*N.MetaBiasGradientZero *= *N.MetaBiasGradient;

			*N.MetaBiasGradientNegative *= *N.MetaBiasGradient * UpdateDecrement;
			*N.MetaBiasGradientNegative = N.MetaBiasGradientNegative->MaximumWhereNotZero(*N.MetaBiasGradientNegative, UpdateMinimum);

			*N.BiasUpdatePositive *= N.BiasGradient->Signum();
			*N.BiasUpdatePositive *= *N.MetaBiasGradientPositive;

			*N.BiasUpdateZero *= N.BiasGradient->Signum();
			*N.BiasUpdateZero *= *N.MetaBiasGradientZero;

			*N.BiasUpdateNegative *= -*N.PreviousBiasUpdate;

			N.BiasGradient->Mask(*N.BiasDecision);

			N.MetaBiasGradient->ConjoinBySign(*N.MetaBiasGradientPositive, *N.MetaBiasGradientZero, *N.MetaBiasGradientNegative);
			N.BiasUpdate->ConjoinBySign(*N.BiasUpdatePositive, *N.BiasUpdateZero, *N.BiasUpdateNegative);

			*N.Bias += *N.BiasUpdate;

			*N.PreviousBiasUpdate = *N.BiasUpdate;
			*N.PreviousBiasGradient = *N.BiasGradient;
			N.BiasGradient->Zero();
		}
	}

}