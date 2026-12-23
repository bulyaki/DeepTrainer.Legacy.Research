//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagationLayer.h"

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	ResilientPropagationLayer::ResilientPropagationLayer(shared_ptr<IActivation> activation, uint neuronCount, uint previousLayerNeuronCount)
		: Layer(activation, neuronCount, previousLayerNeuronCount)
		, MetaWeightGradient(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, WeightDecision(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, WeightUpdatePositive(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, WeightUpdateZero(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, WeightUpdateNegative(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, MetaWeightGradientPositive(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, MetaWeightGradientZero(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, MetaWeightGradientNegative(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, MetaBiasGradient(make_shared<CMatrix>(neuronCount, 1))
		, BiasDecision(make_shared<CMatrix>(neuronCount, 1))
		, BiasUpdatePositive(make_shared<CMatrix>(neuronCount, 1))
		, BiasUpdateZero(make_shared<CMatrix>(neuronCount, 1))
		, BiasUpdateNegative(make_shared<CMatrix>(neuronCount, 1))
		, MetaBiasGradientPositive(make_shared<CMatrix>(neuronCount, 1))
		, MetaBiasGradientZero(make_shared<CMatrix>(neuronCount, 1))
		, MetaBiasGradientNegative(make_shared<CMatrix>(neuronCount, 1))
	{}

	ResilientPropagationLayer::ResilientPropagationLayer(const ResilientPropagationLayer& other)
		: Layer(other)
		, MetaWeightGradient(make_shared<CMatrix>(*other.MetaWeightGradient))
		, WeightDecision(make_shared<CMatrix>(*other.WeightDecision))
		, WeightUpdatePositive(make_shared<CMatrix>(*other.WeightUpdatePositive))
		, WeightUpdateZero(make_shared<CMatrix>(*other.WeightUpdateZero))
		, WeightUpdateNegative(make_shared<CMatrix>(*other.WeightUpdateNegative))
		, MetaWeightGradientPositive(make_shared<CMatrix>(*other.MetaWeightGradientPositive))
		, MetaWeightGradientZero(make_shared<CMatrix>(*other.MetaWeightGradientZero))
		, MetaWeightGradientNegative(make_shared<CMatrix>(*other.MetaWeightGradientNegative))
		, MetaBiasGradient(make_shared<CMatrix>(*other.MetaBiasGradient))
		, BiasDecision(make_shared<CMatrix>(*other.BiasDecision))
		, BiasUpdatePositive(make_shared<CMatrix>(*other.BiasUpdatePositive))
		, BiasUpdateZero(make_shared<CMatrix>(*other.BiasUpdateZero))
		, BiasUpdateNegative(make_shared<CMatrix>(*other.BiasUpdateNegative))
		, MetaBiasGradientPositive(make_shared<CMatrix>(*other.MetaBiasGradientPositive))
		, MetaBiasGradientZero(make_shared<CMatrix>(*other.MetaBiasGradientZero))
		, MetaBiasGradientNegative(make_shared<CMatrix>(*other.MetaBiasGradientNegative))
	{}

	ResilientPropagationLayer& ResilientPropagationLayer::operator=(const ResilientPropagationLayer& other)
	{
		if (this != &other) *this = ResilientPropagationLayer(other);
		return *this;
	}

	ResilientPropagationLayer::ResilientPropagationLayer(ResilientPropagationLayer&&) = default;
	ResilientPropagationLayer& ResilientPropagationLayer::operator=(ResilientPropagationLayer&&) = default;
	ResilientPropagationLayer::~ResilientPropagationLayer() = default;
}
