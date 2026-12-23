//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "InputLayer.h"
#include "../../Matrix/Matrix.h"

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	using namespace Matrix;

	InputLayer::InputLayer(shared_ptr<LayerBase> next, uint inputCount)
		: LayerBase(nullptr, next)
		, NeuronOutputs(make_shared<CMatrix>(CMatrix(inputCount, 1)))
	{}

	InputLayer::InputLayer(const InputLayer &other)
		: LayerBase(other)
		, NeuronOutputs(other.NeuronOutputs)
	{}

	InputLayer::InputLayer(InputLayer &&other)
		: LayerBase(std::move(other))
		, NeuronOutputs(std::move(other.NeuronOutputs))
	{}

	InputLayer& InputLayer::operator=(const InputLayer &other)
	{
		if (this != &other)
		{
			LayerBase::operator=(other);
			NeuronOutputs = other.NeuronOutputs;
		}
		return *this;
	}

	InputLayer& InputLayer::operator=(InputLayer &&other)
	{
		if (this != &other)
		{
			LayerBase::operator=(std::move(other));
			NeuronOutputs = std::move(other.NeuronOutputs);
		}
		return *this;
	}
}
