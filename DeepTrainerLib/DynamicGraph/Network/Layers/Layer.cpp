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
		: LayerBase(move(other))
		, PreviousLayerNeuronCount(move(other.PreviousLayerNeuronCount))
		, NeuronCount(move(other.NeuronCount))
		, Weight(move(other.Weight))
		, WeightGradient(move(other.WeightGradient))
		, WeightUpdate(move(other.WeightUpdate))
		, PreviousWeightGradient(move(other.PreviousWeightGradient))
		, PreviousWeightUpdate(move(other.PreviousWeightUpdate))
		, Bias(move(other.Bias))
		, BiasGradient(move(other.BiasGradient))
		, BiasUpdate(move(other.BiasUpdate))
		, PreviousBiasGradient(move(other.PreviousBiasGradient))
		, PreviousBiasUpdate(move(other.PreviousBiasUpdate))
		, NeuronInputs(move(other.NeuronInputs))
		, NeuronOutputs(move(other.NeuronOutputs))
		, Error(move(other.Error))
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
			LayerBase::operator=(move(other));
			PreviousLayerNeuronCount = move(other.PreviousLayerNeuronCount);
			NeuronCount = move(other.NeuronCount);
			Weight = move(other.Weight);
			WeightGradient = move(other.WeightGradient);
			WeightUpdate = move(other.WeightUpdate);
			PreviousWeightGradient = move(other.PreviousWeightGradient);
			PreviousWeightUpdate = move(other.PreviousWeightUpdate);
			Bias = move(other.Bias);
			BiasGradient = move(other.BiasGradient);
			BiasUpdate = move(other.BiasUpdate);
			PreviousBiasGradient = move(other.PreviousBiasGradient);
			PreviousBiasUpdate = move(other.PreviousBiasUpdate);
			NeuronInputs = move(other.NeuronInputs);
			NeuronOutputs = move(other.NeuronOutputs);
			Error = move(other.Error);
		}
		return *this;
	}

	Layer::~Layer() {}
}
