//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Layer.h"
#include "ResilientPropagationLayer.h"
#include "../../Interfaces/IActivation.h"
#include "../../Algorithms/ActivationFactory.h"
#include <memory>

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	using namespace DeepTrainer::DynamicGraph::Algorithms;

	class LayerFactory
	{
	public:
		static shared_ptr<Layer> Create(EActivationType activation, uint currentLayerNeuronCount)
		{
			return make_shared<Layer>(Layer(ActivationFactory::CreateOrRetrieve(activation), currentLayerNeuronCount, 1));
		}

		static shared_ptr<Layer> Create(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount)
		{
			return make_shared<Layer>(Layer(ActivationFactory::CreateOrRetrieve(activation), currentLayerNeuronCount, previousLayerNeuronCount));
		}
	};

	class ResilientPropagationLayerFactory
	{
	public:
		static shared_ptr<Layer> Create(EActivationType activation, uint currentLayerNeuronCount)
		{
			return make_shared<Layer>(ResilientPropagationLayer(ActivationFactory::CreateOrRetrieve(activation), currentLayerNeuronCount, 1));
		}

		static shared_ptr<Layer> Create(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount)
		{
			return make_shared<Layer>(ResilientPropagationLayer(ActivationFactory::CreateOrRetrieve(activation), currentLayerNeuronCount, previousLayerNeuronCount));
		}
	};
}