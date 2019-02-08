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
				NNTRAINERLIB_API LayerBase(shared_ptr<LayerBase> previous, shared_ptr<LayerBase> next);
				NNTRAINERLIB_API LayerBase(const LayerBase &other);
				NNTRAINERLIB_API LayerBase(LayerBase &&other);
				NNTRAINERLIB_API LayerBase& operator=(const LayerBase &other);
				NNTRAINERLIB_API LayerBase& operator=(LayerBase &&other);
				NNTRAINERLIB_API virtual ~LayerBase();
			public:
				shared_ptr<CAlgorithmBase> Algorithm;
				shared_ptr<IActivation> Activation;
				optional<shared_ptr<LayerBase>> Previous;
				optional<shared_ptr<LayerBase>> Next;
			};
		}
	}
}