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
		: Layer(std::move(other))
		, MetaWeightGradient(std::move(other.MetaWeightGradient))
		, WeightDecision(std::move(other.WeightDecision))
		, WeightUpdatePositive(std::move(other.WeightUpdatePositive))
		, WeightUpdateZero(std::move(other.WeightUpdateZero))
		, WeightUpdateNegative(std::move(other.WeightUpdateNegative))
		, MetaWeightGradientPositive(std::move(other.MetaWeightGradientPositive))
		, MetaWeightGradientZero(std::move(other.MetaWeightGradientZero))
		, MetaWeightGradientNegative(std::move(other.MetaWeightGradientNegative))
		, MetaBiasGradient(std::move(other.MetaBiasGradient))
		, BiasDecision(std::move(other.BiasDecision))
		, BiasUpdatePositive(std::move(other.BiasUpdatePositive))
		, BiasUpdateZero(std::move(other.BiasUpdateZero))
		, BiasUpdateNegative(std::move(other.BiasUpdateNegative))
		, MetaBiasGradientPositive(std::move(other.MetaBiasGradientPositive))
		, MetaBiasGradientZero(std::move(other.MetaBiasGradientZero))
		, MetaBiasGradientNegative(std::move(other.MetaBiasGradientNegative))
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
			Layer::operator=(std::move(other));
			MetaWeightGradient = std::move(other.MetaWeightGradient);
			WeightDecision = std::move(other.WeightDecision);
			WeightUpdatePositive = std::move(other.WeightUpdatePositive);
			WeightUpdateZero = std::move(other.WeightUpdateZero);
			WeightUpdateNegative = std::move(other.WeightUpdateNegative);
			MetaWeightGradientPositive = std::move(other.MetaWeightGradientPositive);
			MetaWeightGradientZero = std::move(other.MetaWeightGradientZero);
			MetaWeightGradientNegative = std::move(other.MetaWeightGradientNegative);
			MetaBiasGradient = std::move(other.MetaBiasGradient);
			BiasDecision = std::move(other.BiasDecision);
			BiasUpdatePositive = std::move(other.BiasUpdatePositive);
			BiasUpdateZero = std::move(other.BiasUpdateZero);
			BiasUpdateNegative = std::move(other.BiasUpdateNegative);
			MetaBiasGradientPositive = std::move(other.MetaBiasGradientPositive);
			MetaBiasGradientZero = std::move(other.MetaBiasGradientZero);
			MetaBiasGradientNegative = std::move(other.MetaBiasGradientNegative);
		}
		return *this;
	}
}
