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
#ifndef DEEPTRAINER_API
#if defined(_WIN32) || defined(_MSC_VER)
#ifdef NNTRAINERLIB_EXPORTS
#define DEEPTRAINER_API __declspec(dllexport)
#else
#define DEEPTRAINER_API __declspec(dllimport)
#endif
#else
#define DEEPTRAINER_API __attribute__((visibility("default")))
#endif
#endif

		class LayerParameterCollection
		{
		public:
			DEEPTRAINER_API LayerParameterCollection(const LayerParameterCollection &other);
			DEEPTRAINER_API LayerParameterCollection(LayerParameterCollection &&other);
			DEEPTRAINER_API LayerParameterCollection& operator=(const LayerParameterCollection &other);
			DEEPTRAINER_API LayerParameterCollection& operator=(LayerParameterCollection &&other);
			DEEPTRAINER_API LayerParameterCollection(uint firstIndexValue = 0);
			virtual DEEPTRAINER_API shared_ptr<IMatrix> Share(uint layerIndex);
			virtual DEEPTRAINER_API IMatrix &operator[](uint layerIndex);
			virtual DEEPTRAINER_API const IMatrix& operator[](uint layerIndex) const;
			virtual DEEPTRAINER_API void AddLayerParameterVector(uint currentLayerNeuronCount);
			virtual DEEPTRAINER_API void AddLayerParameterVector(const IMatrix &matrix);
			virtual DEEPTRAINER_API void AddLayerParameterMatrix(uint currentLayerNeuronCount, uint previousLayerNeuronCount);
			virtual DEEPTRAINER_API void AddLayerParameterMatrix(uint currentLayerNeuronCount);
			virtual DEEPTRAINER_API void AddLayerParameterMatrix(const IMatrix &matrix);
			virtual DEEPTRAINER_API void AddActivation(EActivation activation);
			virtual DEEPTRAINER_API IActivation& GetActivation(uint layerIndex) const;
			static LayerParameterCollection Create(uint firstIndexValue = 0);

		private:

			int LastLayerNeuronCount();
			shared_ptr<vector<shared_ptr<IMatrix>>> layerParameters;
			shared_ptr<vector<shared_ptr<IActivation>>> activationFunctions;
			uint FirstIndexValue;
		};
	}
}
