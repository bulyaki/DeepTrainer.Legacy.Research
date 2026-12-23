//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "../../Algorithms/AlgorithmBase.h"
#include "LayerBase.h"
#include <optional>

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	LayerBase::LayerBase(shared_ptr<LayerBase> previous, shared_ptr<LayerBase> next)
		: Previous(make_optional<shared_ptr<LayerBase>>(previous))
		, Next(make_optional<shared_ptr<LayerBase>>(next))
		, Algorithm(nullptr)
		, Activation(nullptr)
	{}

	LayerBase::LayerBase(const LayerBase &other)
		: Previous(other.Previous)
		, Next(other.Next)
		, Algorithm(other.Algorithm)
		, Activation(other.Activation)
	{}

	LayerBase::LayerBase(LayerBase &&other)
		: Previous(std::move(other.Previous))
		, Next(std::move(other.Next))
		, Algorithm(std::move(other.Algorithm))
		, Activation(std::move(other.Activation))
	{}

	LayerBase& LayerBase::operator=(const LayerBase &other)
	{
		if (this != &other)
		{
			Previous = other.Previous;
			Next = other.Next;
			Algorithm = other.Algorithm;
			Activation = other.Activation;
		}
		return *this;
	}

	LayerBase& LayerBase::operator=(LayerBase &&other)
	{
		if (this != &other)
		{
			Previous = std::move(other.Previous);
			Next = std::move(other.Next);
			Algorithm = std::move(other.Algorithm);
			Activation = std::move(other.Activation);
		}
		return *this;
	}

	LayerBase::~LayerBase()
	{
		Previous.reset();
		Next.reset();
	}
}
