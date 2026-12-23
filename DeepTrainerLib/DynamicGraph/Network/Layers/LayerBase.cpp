//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "../../Algorithms/AlgorithmBase.h"
#include "LayerBase.h"
#include "../../Algorithms/ActivationFactory.h"
#include <optional>

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	LayerBase::LayerBase(shared_ptr<LayerBase> previous, shared_ptr<LayerBase> next)
		: Previous(previous), Next(next) {}

	LayerBase::LayerBase(const LayerBase& other) { *this = other; }
	LayerBase& LayerBase::operator=(const LayerBase& other)
	{
		if (this == &other) return *this;
		Activation.reset();
		if (other.Activation && *other.Activation)
		{
			auto& source = **other.Activation;
			auto value = ActivationFactory::CreateOrRetrieve(source.GetActivationType());
			value->SetSteepness(source.GetSteepness());
			value->SetNormalizationLowerBound(source.GetNormalizationLowerBound());
			value->SetNormalizationUpperBound(source.GetNormalizationUpperBound());
			Activation = value;
		}
		return *this;
	}
	LayerBase::LayerBase(LayerBase&&) = default;
	LayerBase& LayerBase::operator=(LayerBase&&) = default;
	LayerBase::~LayerBase() = default;
}
