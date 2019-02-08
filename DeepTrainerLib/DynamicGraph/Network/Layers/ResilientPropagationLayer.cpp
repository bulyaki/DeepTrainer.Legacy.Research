//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagationLayer.h"

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	ResilientPropagationLayer::ResilientPropagationLayer(shared_ptr<IActivation> activation, uint neuronCount, uint previousLayerNeuronCount)
		: Layer(activation, neuronCount, previousLayerNeuronCount)
		, MetaWeightGradient(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, WeightDecision(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, WeightUpdatePositive(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, WeightUpdateZero(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, WeightUpdateNegative(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, MetaWeightGradientPositive(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, MetaWeightGradientZero(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, MetaWeightGradientNegative(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, MetaBiasGradient(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, BiasDecision(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, BiasUpdatePositive(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, BiasUpdateZero(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, BiasUpdateNegative(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, MetaBiasGradientPositive(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, MetaBiasGradientZero(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, MetaBiasGradientNegative(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
	{}

	ResilientPropagationLayer::ResilientPropagationLayer(const ResilientPropagationLayer &other)
		: Layer(other)
		, MetaWeightGradient(other.MetaWeightGradient)
		, WeightDecision(other.WeightDecision)
		, WeightUpdatePositive(other.WeightUpdatePositive)
		, WeightUpdateZero(other.WeightUpdateZero)
		, WeightUpdateNegative(other.WeightUpdateNegative)
		, MetaWeightGradientPositive(other.MetaWeightGradientPositive)
		, MetaWeightGradientZero(other.MetaWeightGradientZero)
		, MetaWeightGradientNegative(other.MetaWeightGradientNegative)
		, MetaBiasGradient(other.MetaBiasGradient)
		, BiasDecision(other.BiasDecision)
		, BiasUpdatePositive(other.BiasUpdatePositive)
		, BiasUpdateZero(other.BiasUpdateZero)
		, BiasUpdateNegative(other.BiasUpdateNegative)
		, MetaBiasGradientPositive(other.MetaBiasGradientPositive)
		, MetaBiasGradientZero(other.MetaBiasGradientZero)
		, MetaBiasGradientNegative(other.MetaBiasGradientNegative)
	{}

	ResilientPropagationLayer::ResilientPropagationLayer(ResilientPropagationLayer &&other)
		: Layer(move(other))
		, MetaWeightGradient(move(other.MetaWeightGradient))
		, WeightDecision(move(other.WeightDecision))
		, WeightUpdatePositive(move(other.WeightUpdatePositive))
		, WeightUpdateZero(move(other.WeightUpdateZero))
		, WeightUpdateNegative(move(other.WeightUpdateNegative))
		, MetaWeightGradientPositive(move(other.MetaWeightGradientPositive))
		, MetaWeightGradientZero(move(other.MetaWeightGradientZero))
		, MetaWeightGradientNegative(move(other.MetaWeightGradientNegative))
		, MetaBiasGradient(move(other.MetaBiasGradient))
		, BiasDecision(move(other.BiasDecision))
		, BiasUpdatePositive(move(other.BiasUpdatePositive))
		, BiasUpdateZero(move(other.BiasUpdateZero))
		, BiasUpdateNegative(move(other.BiasUpdateNegative))
		, MetaBiasGradientPositive(move(other.MetaBiasGradientPositive))
		, MetaBiasGradientZero(move(other.MetaBiasGradientZero))
		, MetaBiasGradientNegative(move(other.MetaBiasGradientNegative))
	{}

	ResilientPropagationLayer& ResilientPropagationLayer::operator=(const ResilientPropagationLayer &other)
	{
		if (this != &other)
		{
			Layer::operator=(other);
			MetaWeightGradient = other.MetaWeightGradient;
			WeightDecision = other.WeightDecision;
			WeightUpdatePositive = other.WeightUpdatePositive;
			WeightUpdateZero = other.WeightUpdateZero;
			WeightUpdateNegative = other.WeightUpdateNegative;
			MetaWeightGradientPositive = other.MetaWeightGradientPositive;
			MetaWeightGradientZero = other.MetaWeightGradientZero;
			MetaWeightGradientNegative = other.MetaWeightGradientNegative;
			MetaBiasGradient = other.MetaBiasGradient;
			BiasDecision = other.BiasDecision;
			BiasUpdatePositive = other.BiasUpdatePositive;
			BiasUpdateZero = other.BiasUpdateZero;
			BiasUpdateNegative = other.BiasUpdateNegative;
			MetaBiasGradientPositive = other.MetaBiasGradientPositive;
			MetaBiasGradientZero = other.MetaBiasGradientZero;
			MetaBiasGradientNegative = other.MetaBiasGradientNegative;
		}
		return *this;
	}

	ResilientPropagationLayer& ResilientPropagationLayer::operator=(ResilientPropagationLayer &&other)
	{
		if (this != &other)
		{
			Layer::operator=(move(other));
			MetaWeightGradient = move(other.MetaWeightGradient);
			WeightDecision = move(other.WeightDecision);
			WeightUpdatePositive = move(other.WeightUpdatePositive);
			WeightUpdateZero = move(other.WeightUpdateZero);
			WeightUpdateNegative = move(other.WeightUpdateNegative);
			MetaWeightGradientPositive = move(other.MetaWeightGradientPositive);
			MetaWeightGradientZero = move(other.MetaWeightGradientZero);
			MetaWeightGradientNegative = move(other.MetaWeightGradientNegative);
			MetaBiasGradient = move(other.MetaBiasGradient);
			BiasDecision = move(other.BiasDecision);
			BiasUpdatePositive = move(other.BiasUpdatePositive);
			BiasUpdateZero = move(other.BiasUpdateZero);
			BiasUpdateNegative = move(other.BiasUpdateNegative);
			MetaBiasGradientPositive = move(other.MetaBiasGradientPositive);
			MetaBiasGradientZero = move(other.MetaBiasGradientZero);
			MetaBiasGradientNegative = move(other.MetaBiasGradientNegative);
		}
		return *this;
	}
}
