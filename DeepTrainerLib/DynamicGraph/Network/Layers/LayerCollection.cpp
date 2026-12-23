//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "LayerCollection.h"
#include "LayerFactory.h"
#include "InputLayer.h"
#include <random>

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	LayerCollection::LayerCollection() = default;
	LayerCollection::LayerCollection(LayerCollection&&) = default;
	LayerCollection& LayerCollection::operator=(LayerCollection&&) = default;
	LayerCollection::LayerCollection(const LayerCollection& other)
	{
		for (const auto& layer : other.layers) AddLayer(*layer);
	}

	LayerCollection& LayerCollection::operator=(const LayerCollection& other)
	{
		if (this != &other) *this = LayerCollection(other);
		return *this;
	}

	void LayerCollection::Append(shared_ptr<Layer> layer)
	{
		if (!layers.empty())
		{
			layer->Previous = layers.back();
			layers.back()->Next = layer;
		}
		layers.push_back(layer);
	}

	void LayerCollection::AddLayer(const Layer& layer)
	{
		if (auto input = dynamic_cast<const InputLayer*>(&layer))
			Append(make_shared<InputLayer>(*input));
		else if (auto resilient = dynamic_cast<const ResilientPropagationLayer*>(&layer))
			Append(make_shared<ResilientPropagationLayer>(*resilient));
		else
			Append(make_shared<Layer>(layer));
	}

	shared_ptr<LayerCollection> LayerCollection::Create(const CNeuralNetwork&,
		vector<EActivationType>& activations, vector<uint>& widths, vector<EAlgorithmType>& algorithms)
	{
		if (widths.size() < 2 || widths.size() != activations.size() || widths.size() != algorithms.size())
			throw invalid_argument("Specify a width, activation and algorithm for every layer");
		for (size_t i = 0; i < widths.size(); ++i)
			if (!widths[i] || algorithms[i] < Backpropagation || algorithms[i] > DistributedResilientPropagation ||
				(i && activations[i] == Input))
				throw invalid_argument("Invalid layer configuration");

		auto result = make_shared<LayerCollection>();
		result->Append(make_shared<InputLayer>(nullptr, widths.front()));
		mt19937 generator(random_device{}());
		for (size_t i = 1; i < widths.size(); ++i)
		{
			auto layer = algorithms[i] >= ResilientPropagation
				? ResilientPropagationLayerFactory::Create(activations[i], widths[i], widths[i-1])
				: LayerFactory::Create(activations[i], widths[i], widths[i-1]);
			const auto limit = sqrt(6.0f / (float(widths[i]) + float(widths[i-1])));
			uniform_real_distribution<MatrixType> weight(-limit, limit);
			for (uint j = 0; j < widths[i] * widths[i-1]; ++j)
				(*layer->Weight)[j] = weight(generator);
			result->Append(layer);
		}
		return result;
	}

	shared_ptr<Layer> LayerCollection::Share(uint i) { return layers.at(i); }
	Layer& LayerCollection::operator[](uint i) { return *layers.at(i); }
	const Layer& LayerCollection::operator[](uint i) const { return *layers.at(i); }
	IActivation& LayerCollection::GetActivation(uint i) const { return *layers.at(i)->Activation.value(); }
	LayerCollection::Iterator LayerCollection::last() { return layers.empty() ? layers.end() : prev(layers.end()); }
	LayerCollection::Iterator LayerCollection::begin() { return layers.begin(); }
	LayerCollection::Iterator LayerCollection::end() { return layers.end(); }
	LayerCollection::ReverseIterator LayerCollection::rbegin() { return layers.rbegin(); }
	LayerCollection::ReverseIterator LayerCollection::rend() { return layers.rend(); }
}
