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
		, Weight(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, WeightGradient(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, WeightUpdate(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, PreviousWeightGradient(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, PreviousWeightUpdate(make_shared<CMatrix>(CMatrix(neuronCount, previousLayerNeuronCount)))
		, Bias(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, BiasGradient(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, BiasUpdate(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, PreviousBiasGradient(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, PreviousBiasUpdate(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, NeuronInputs(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, NeuronOutputs(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
		, Error(make_shared<CMatrix>(CMatrix(neuronCount, 1)))
	{}

	Layer::Layer(const Layer &other)
		: LayerBase(other)
		, PreviousLayerNeuronCount(other.PreviousLayerNeuronCount)
		, NeuronCount(other.NeuronCount)
		, Weight(other.Weight)
		, WeightGradient(other.WeightGradient)
		, WeightUpdate(other.WeightUpdate)
		, PreviousWeightGradient(other.PreviousWeightGradient)
		, PreviousWeightUpdate(other.PreviousWeightUpdate)
		, Bias(other.Bias)
		, BiasGradient(other.BiasGradient)
		, BiasUpdate(other.BiasUpdate)
		, PreviousBiasGradient(other.PreviousBiasGradient)
		, PreviousBiasUpdate(other.PreviousBiasUpdate)
		, NeuronInputs(other.NeuronInputs)
		, NeuronOutputs(other.NeuronOutputs)
		, Error(other.Error)
	{}

	Layer::Layer(Layer &&other)
		: LayerBase(std::move(other))
		, PreviousLayerNeuronCount(std::move(other.PreviousLayerNeuronCount))
		, NeuronCount(std::move(other.NeuronCount))
		, Weight(std::move(other.Weight))
		, WeightGradient(std::move(other.WeightGradient))
		, WeightUpdate(std::move(other.WeightUpdate))
		, PreviousWeightGradient(std::move(other.PreviousWeightGradient))
		, PreviousWeightUpdate(std::move(other.PreviousWeightUpdate))
		, Bias(std::move(other.Bias))
		, BiasGradient(std::move(other.BiasGradient))
		, BiasUpdate(std::move(other.BiasUpdate))
		, PreviousBiasGradient(std::move(other.PreviousBiasGradient))
		, PreviousBiasUpdate(std::move(other.PreviousBiasUpdate))
		, NeuronInputs(std::move(other.NeuronInputs))
		, NeuronOutputs(std::move(other.NeuronOutputs))
		, Error(std::move(other.Error))
	{}

	Layer& Layer::operator=(const Layer &other)
	{
		if (this != &other)
		{
			LayerBase::operator=(other);
			PreviousLayerNeuronCount = other.PreviousLayerNeuronCount;
			NeuronCount = other.NeuronCount;
			Weight = other.Weight;
			WeightGradient = other.WeightGradient;
			WeightUpdate = other.WeightUpdate;
			PreviousWeightGradient = other.PreviousWeightGradient;
			PreviousWeightUpdate = other.PreviousWeightUpdate;
			Bias = other.Bias;
			BiasGradient = other.BiasGradient;
			BiasUpdate = other.BiasUpdate;
			PreviousBiasGradient = other.PreviousBiasGradient;
			PreviousBiasUpdate = other.PreviousBiasUpdate;
			NeuronInputs = other.NeuronInputs;
			NeuronOutputs = other.NeuronOutputs;
			Error = other.Error;
		}
		return *this;
	}

	Layer& Layer::operator=(Layer &&other)
	{
		if (this != &other)
		{
			LayerBase::operator=(std::move(other));
			PreviousLayerNeuronCount = std::move(other.PreviousLayerNeuronCount);
			NeuronCount = std::move(other.NeuronCount);
			Weight = std::move(other.Weight);
			WeightGradient = std::move(other.WeightGradient);
			WeightUpdate = std::move(other.WeightUpdate);
			PreviousWeightGradient = std::move(other.PreviousWeightGradient);
			PreviousWeightUpdate = std::move(other.PreviousWeightUpdate);
			Bias = std::move(other.Bias);
			BiasGradient = std::move(other.BiasGradient);
			BiasUpdate = std::move(other.BiasUpdate);
			PreviousBiasGradient = std::move(other.PreviousBiasGradient);
			PreviousBiasUpdate = std::move(other.PreviousBiasUpdate);
			NeuronInputs = std::move(other.NeuronInputs);
			NeuronOutputs = std::move(other.NeuronOutputs);
			Error = std::move(other.Error);
		}
		return *this;
	}

	Layer::~Layer() {}
}
