//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../Interfaces/IActivation.h"
#include <optional>
#include <memory>

namespace DeepTrainer::DynamicGraph
{
	namespace Algorithms { class CAlgorithmBase; }

	using namespace Algorithms;
	using namespace Interfaces;

	namespace Network
	{
		namespace Layers
		{
			class LayerBase
			{
			public:
				DEEPTRAINER_API LayerBase(shared_ptr<LayerBase> previous, shared_ptr<LayerBase> next);
				DEEPTRAINER_API LayerBase(const LayerBase &other);
				DEEPTRAINER_API LayerBase(LayerBase &&other);
				DEEPTRAINER_API LayerBase& operator=(const LayerBase &other);
				DEEPTRAINER_API LayerBase& operator=(LayerBase &&other);
				DEEPTRAINER_API virtual ~LayerBase();
			public:
				optional<shared_ptr<CAlgorithmBase>> Algorithm;
				optional<shared_ptr<IActivation>> Activation;
				optional<shared_ptr<LayerBase>> Previous;
				optional<shared_ptr<LayerBase>> Next;
			};
		}
	}
}