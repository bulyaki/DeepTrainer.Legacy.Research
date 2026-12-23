//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Layer.h"
#include "../../mtype.h"
#include "../../Matrix/Matrix.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Network
	{
		namespace Layers
		{
			class InputLayer : public Layer
			{
			public:
				DEEPTRAINER_API InputLayer(shared_ptr<LayerBase> next, uint inputCount);
			};
		}
	}
}
