//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Matrix.h"
#include "ActivationFactory.h"
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include <vector>

namespace DeepTrainer
{
	namespace StaticGraph
	{
#ifdef NNTRAINERLIB_EXPORTS
#define NNTRAINERLIB_API __declspec(dllexport)
#else
#define NNTRAINERLIB_API __declspec(dllimport)
#endif

		class LayerParameterCollection
		{
		public:
			NNTRAINERLIB_API LayerParameterCollection(const LayerParameterCollection &other);
			NNTRAINERLIB_API LayerParameterCollection(LayerParameterCollection &&other);
			NNTRAINERLIB_API LayerParameterCollection& operator=(const LayerParameterCollection &other);
			NNTRAINERLIB_API LayerParameterCollection& operator=(LayerParameterCollection &&other);
			NNTRAINERLIB_API LayerParameterCollection(uint firstIndexValue = 0);
			virtual NNTRAINERLIB_API shared_ptr<IMatrix> Share(uint layerIndex);
			virtual NNTRAINERLIB_API IMatrix &operator[](uint layerIndex);
			virtual NNTRAINERLIB_API const IMatrix& operator[](uint layerIndex) const;
			virtual NNTRAINERLIB_API void AddLayerParameterVector(uint currentLayerNeuronCount);
			virtual NNTRAINERLIB_API void AddLayerParameterVector(const IMatrix &matrix);
			virtual NNTRAINERLIB_API void AddLayerParameterMatrix(uint currentLayerNeuronCount, uint previousLayerNeuronCount);
			virtual NNTRAINERLIB_API void AddLayerParameterMatrix(uint currentLayerNeuronCount);
			virtual NNTRAINERLIB_API void AddLayerParameterMatrix(const IMatrix &matrix);
			virtual NNTRAINERLIB_API void AddActivation(EActivation activation);
			virtual NNTRAINERLIB_API IActivation& GetActivation(uint layerIndex) const;
			static LayerParameterCollection Create(uint firstIndexValue = 0);

		private:

			int LastLayerNeuronCount();
			shared_ptr<vector<shared_ptr<IMatrix>>> layerParameters;
			shared_ptr<vector<shared_ptr<IActivation>>> activationFunctions;
			uint FirstIndexValue;
		};
	}
}
