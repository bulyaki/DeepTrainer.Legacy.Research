//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <exception>
#include <stdexcept>
#include <iostream>
#include "LayerCollection.h"
#include "Layer.h"
#include "InputLayer.h"
#include "../../Network/NeuralNetwork.h"
#include "../../Algorithms/AlgorithmBase.h"
#include "../../Algorithms/ActivationFactory.h"
#include "../../Algorithms/AlgorithmFactory.h"

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	LayerCollection::LayerCollection(const LayerCollection &other)
	{
		layers = make_shared<vector<shared_ptr<Layer>>>(vector<shared_ptr<Layer>>());
		for (uint i = 0; i < other.layers->size(); ++i)
		{
			layers->push_back(make_shared<Layer>(*(*other.layers)[i]));
		}
	}

	LayerCollection::LayerCollection(LayerCollection &&other)
	{
		layers = make_shared<vector<shared_ptr<Layer>>>(vector<shared_ptr<Layer>>());
		for (uint i = 0; i < other.layers->size(); ++i)
		{
			layers->push_back(make_shared<Layer>(*(*other.layers)[i]));
			(*other.layers)[i] = nullptr;
		}
		other.layers = nullptr;
	}

	LayerCollection& LayerCollection::operator=(const LayerCollection &other)
	{
		if (this != &other)
		{
			layers = make_shared<vector<shared_ptr<Layer>>>(vector<shared_ptr<Layer>>());
			for (uint i = 0; i < other.layers->size(); ++i)
			{
				layers->push_back(make_shared<Layer>(*(*other.layers)[i]));
			}
		}
		return *this;
	}

	LayerCollection::LayerCollection()
	{
		auto tempLayerParameters = new vector<shared_ptr<Layer>>();
		layers = make_shared<vector<shared_ptr<Layer>>>(*tempLayerParameters);
	}

	LayerCollection& LayerCollection::operator=(LayerCollection &&other)
	{
		if (this != &other)
		{
			layers = make_shared<vector<shared_ptr<Layer>>>(vector<shared_ptr<Layer>>());
			for (uint i = 0; i < other.layers->size(); ++i)
			{
				layers->push_back(make_shared<Layer>(*(*other.layers)[i]));
				(*other.layers)[i] = nullptr;
			}
			other.layers = nullptr;
		}
		return *this;
	}

	Layer& LayerCollection::operator[](uint layerIndex)
	{
		if (layerIndex < 0 || layerIndex > layers->size() - 1)
		{
			throw invalid_argument("index out of range");
		}

		return *(*layers)[layerIndex];
	}

	const Layer& LayerCollection::operator[](uint layerIndex) const
	{
		if (layerIndex < 0 || layerIndex > layers->size() - 1)
		{
			throw invalid_argument("index out of range");
		}

		return *(*layers)[layerIndex];
	}

	void LayerCollection::AddLayer(const Layer &layer)
	{
		layers->push_back(make_shared<Layer>(Layer(layer)));
	}
	
	shared_ptr<LayerCollection> LayerCollection::Create(const CNeuralNetwork& neuralNetwork, vector<EActivationType>& activationFunctions, vector<uint>& neuronCounts, vector<EAlgorithmType>& algorithms)
	{
		LayerCollection layerCollection;

		// The input layer is a special one, it only contains a NeuronOutputs matrix,
		// which represents the inputs of the whole network. However, we call it as
		// 'Outputs' because if it was an actual layer this is where we would expect
		// to receive the neuron outputs.
		auto inputLayer = dynamic_pointer_cast<Layer>(make_shared<InputLayer>(InputLayer(nullptr, neuronCounts[0])));
		layerCollection.layers->push_back(inputLayer);

		for (int i = 1; i < neuronCounts.size(); ++i)
		{
			// Create the algorithm first
			auto algorithm = AlgorithmFactory::Create(neuralNetwork, algorithms[i]);

			// Create the layer
			shared_ptr<Layer> layer = algorithm->LayerFactoryCreate(activationFunctions[i], neuronCounts[i], neuronCounts[i - 1]);

			// Create the activation for the layer
			layer->Activation.emplace(ActivationFactory::CreateOrRetrieve(activationFunctions[i]));

			// Set the backward pointer to the previous layer 
			layer->Previous.emplace((*layerCollection.layers)[i - 1]);

			// Set the forward pointer of the previous layer to the current layer
			(*layerCollection.layers)[i - 1]->Next.emplace(layer);

			// Set the forward pointer of the previous algorithm to the current layer
			(*(*layerCollection.layers)[i - 1]->Algorithm.value()).NextLayer.emplace(layer);

			// Set the backward pointer of the current algorithm to the previous layer
			algorithm->PreviousLayer.emplace((*layerCollection.layers)[i - 1]);

			// Set the current pointer of the current algorithm to the current layer
			algorithm->CurrentLayer.emplace(layer);

			// Set the algorithm of the layer
			layer->Algorithm.emplace(algorithm);

			// Add current layer to the collection
			layerCollection.layers->push_back(layer);
		}
		
		return make_shared<LayerCollection>(layerCollection);
	}

	IActivation& LayerCollection::GetActivation(uint layerIndex) const
	{
		if (layerIndex < 0 || layerIndex > layers->size() - 1)
		{
			throw invalid_argument("index out of range");
		}
		
		return *(((*layers)[layerIndex])->Activation.value());
	}

	shared_ptr<Layer> LayerCollection::Share(uint layerIndex)
	{
		if (layerIndex < 0 || layerIndex > layers->size() - 1)
		{
			throw invalid_argument("index out of range");
		}
		return (*layers)[layerIndex];
	}

	LayerCollection::Iterator LayerCollection::last()
	{
		auto it = layers->end();
		return --it;
	}

	LayerCollection::Iterator LayerCollection::begin()
	{
		return layers->begin();
	}

	LayerCollection::Iterator LayerCollection::end()
	{
		return layers->end();
	}

	LayerCollection::ReverseIterator LayerCollection::rbegin()
	{
		return layers->rbegin();
	}

	LayerCollection::ReverseIterator LayerCollection::rend()
	{
		return layers->rend();
	}

	LayerCollection::Iterator begin(LayerCollection& collection)
	{
		return collection.begin();
	}

	LayerCollection::Iterator end(LayerCollection& collection)
	{
		return collection.end();
	}
}
