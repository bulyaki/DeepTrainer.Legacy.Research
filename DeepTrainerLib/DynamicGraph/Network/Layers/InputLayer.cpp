//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "InputLayer.h"
#include "../../Algorithms/ActivationFactory.h"

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	InputLayer::InputLayer(shared_ptr<LayerBase> next, uint count)
		: Layer(ActivationFactory::CreateOrRetrieve(Input), count, 0)
	{
		Next = next;
	}
}
