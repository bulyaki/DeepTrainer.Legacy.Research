//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "Layer.h"
#include "../../Algorithms/AlgorithmBase.h"

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	Layer::Layer(shared_ptr<IActivation> activation, uint neuronCount, uint previousLayerNeuronCount)
		: LayerBase(nullptr, nullptr)
		, NeuronCount(neuronCount)
		, PreviousLayerNeuronCount(previousLayerNeuronCount)
		, Weight(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, WeightGradient(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, WeightUpdate(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, PreviousWeightGradient(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, PreviousWeightUpdate(make_shared<CMatrix>(neuronCount, previousLayerNeuronCount))
		, Bias(make_shared<CMatrix>(neuronCount, 1))
		, BiasGradient(make_shared<CMatrix>(neuronCount, 1))
		, BiasUpdate(make_shared<CMatrix>(neuronCount, 1))
		, PreviousBiasGradient(make_shared<CMatrix>(neuronCount, 1))
		, PreviousBiasUpdate(make_shared<CMatrix>(neuronCount, 1))
		, NeuronInputs(make_shared<CMatrix>(neuronCount, 1))
		, NeuronOutputs(make_shared<CMatrix>(neuronCount, 1))
		, Error(make_shared<CMatrix>(neuronCount, 1))
	{ Activation = activation; }

	Layer::Layer(const Layer& other)
		: LayerBase(other)
		, NeuronCount(other.NeuronCount), PreviousLayerNeuronCount(other.PreviousLayerNeuronCount)
		, Weight(make_shared<CMatrix>(*other.Weight))
		, WeightGradient(make_shared<CMatrix>(*other.WeightGradient))
		, WeightUpdate(make_shared<CMatrix>(*other.WeightUpdate))
		, Bias(make_shared<CMatrix>(*other.Bias))
		, BiasGradient(make_shared<CMatrix>(*other.BiasGradient))
		, BiasUpdate(make_shared<CMatrix>(*other.BiasUpdate))
		, PreviousWeightGradient(make_shared<CMatrix>(*other.PreviousWeightGradient))
		, PreviousWeightUpdate(make_shared<CMatrix>(*other.PreviousWeightUpdate))
		, PreviousBiasGradient(make_shared<CMatrix>(*other.PreviousBiasGradient))
		, PreviousBiasUpdate(make_shared<CMatrix>(*other.PreviousBiasUpdate))
		, NeuronInputs(make_shared<CMatrix>(*other.NeuronInputs))
		, NeuronOutputs(make_shared<CMatrix>(*other.NeuronOutputs))
		, Error(make_shared<CMatrix>(*other.Error))
	{}

	Layer& Layer::operator=(const Layer& other)
	{
		if (this != &other) *this = Layer(other);
		return *this;
	}

	Layer::Layer(Layer&&) = default;
	Layer& Layer::operator=(Layer&&) = default;
	Layer::~Layer() = default;
}
