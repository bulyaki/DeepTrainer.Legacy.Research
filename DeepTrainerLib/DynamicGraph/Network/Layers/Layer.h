//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "LayerBase.h"
#include "../../Matrix/Matrix.h"
#include "../../Interfaces/IActivation.h"

namespace DeepTrainer::DynamicGraph
{
	using namespace Matrix;

	namespace Network
	{
		namespace Layers
		{
			class Layer : public LayerBase
			{
			public:
				DEEPTRAINER_API Layer(shared_ptr<IActivation> activation, uint neuronCount, uint previousLayerNeuronCount);
				DEEPTRAINER_API Layer(const Layer &other);
				DEEPTRAINER_API Layer(Layer &&other);
				DEEPTRAINER_API Layer& operator=(const Layer &other);
				DEEPTRAINER_API Layer& operator=(Layer &&other);
				DEEPTRAINER_API virtual ~Layer();
				union {
					uint NeuronCount;
					uint InputCount;
					uint MatrixRows;
				};
				union {
					uint PreviousLayerNeuronCount;
					uint MatrixColumns;
				};

				shared_ptr<CMatrix> Weight;
				shared_ptr<CMatrix> WeightGradient;
				shared_ptr<CMatrix> WeightUpdate;
				shared_ptr<CMatrix> Bias;
				shared_ptr<CMatrix> BiasGradient;
				shared_ptr<CMatrix> BiasUpdate;
				shared_ptr<CMatrix> PreviousWeightGradient;
				shared_ptr<CMatrix> PreviousWeightUpdate;
				shared_ptr<CMatrix> PreviousBiasGradient;
				shared_ptr<CMatrix> PreviousBiasUpdate;
				shared_ptr<CMatrix> NeuronInputs;
				shared_ptr<CMatrix> NeuronOutputs;
				shared_ptr<CMatrix> Error;
			};
		}
	}
}
