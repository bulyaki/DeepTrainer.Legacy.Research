//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../Interfaces/IActivation.h"
#include "../../Algorithms/Types.h"
#include "../../Algorithms/ActivationFactory.h"
#include "../../Algorithms/AlgorithmBase.h"
#include "Layer.h"
#include "LayerCollection.h"
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include <vector>


namespace DeepTrainer::DynamicGraph
{
	using namespace Algorithms;

	namespace Network
	{
		namespace Layers
		{
			class LayerCollection
			{
			public:
				NNTRAINERLIB_API LayerCollection();
				NNTRAINERLIB_API LayerCollection(const LayerCollection &other);
				NNTRAINERLIB_API LayerCollection(LayerCollection &&other);
				NNTRAINERLIB_API LayerCollection& operator=(const LayerCollection &other);
				NNTRAINERLIB_API LayerCollection& operator=(LayerCollection &&other);
				NNTRAINERLIB_API virtual shared_ptr<Layer> Share(uint layerIndex);
				NNTRAINERLIB_API virtual Layer& operator[](uint layerIndex);
				NNTRAINERLIB_API virtual const Layer& operator[](uint layerIndex) const;
				NNTRAINERLIB_API virtual void AddLayer(const Layer& matrix);
				NNTRAINERLIB_API virtual IActivation& GetActivation(uint layerIndex) const;
				static shared_ptr<LayerCollection> Create(const CNeuralNetwork& neuralNetwork, vector<EActivationType>& activationFunctions, vector<uint>& neuronCounts, vector<EAlgorithmType>& algorithms);

			private:
				shared_ptr<vector<shared_ptr<Layer>>> layers;
			};
		}
	}
}
