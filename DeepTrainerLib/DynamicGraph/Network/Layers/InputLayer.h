//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "LayerBase.h"
#include "../../mtype.h"
#include "../../Matrix/Matrix.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Network
	{
		namespace Layers
		{
			class InputLayer : public LayerBase
			{
			public:
				NNTRAINERLIB_API InputLayer(shared_ptr<LayerBase> next, uint inputCount);
				NNTRAINERLIB_API InputLayer(const InputLayer &other);
				NNTRAINERLIB_API InputLayer(InputLayer &&other);
				NNTRAINERLIB_API InputLayer& operator=(const InputLayer &other);
				NNTRAINERLIB_API InputLayer& operator=(InputLayer &&other);
			public:
				union {
					uint NeuronCount;
					uint InputCount;
					uint MatrixRows;
				};

				shared_ptr<CMatrix> NeuronOutputs;
			};
		}
	}
}
