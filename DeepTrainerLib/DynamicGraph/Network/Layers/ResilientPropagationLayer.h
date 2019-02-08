//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Layer.h"

namespace DeepTrainer::DynamicGraph::Network::Layers
{
	using namespace DeepTrainer::DynamicGraph::Matrix;

	class ResilientPropagationLayer : public Layer
	{
	public:
		NNTRAINERLIB_API ResilientPropagationLayer(shared_ptr<IActivation> activation, uint previousLayerNeuronCount, uint neuronCount);
		NNTRAINERLIB_API ResilientPropagationLayer(const ResilientPropagationLayer &other);
		NNTRAINERLIB_API ResilientPropagationLayer(ResilientPropagationLayer &&other);
		NNTRAINERLIB_API ResilientPropagationLayer& operator=(const ResilientPropagationLayer &other);
		NNTRAINERLIB_API ResilientPropagationLayer& operator=(ResilientPropagationLayer &&other);

		shared_ptr<CMatrix> MetaWeightGradient;
		shared_ptr<CMatrix> WeightDecision;
		shared_ptr<CMatrix> WeightUpdatePositive;
		shared_ptr<CMatrix> WeightUpdateZero;
		shared_ptr<CMatrix> WeightUpdateNegative;
		shared_ptr<CMatrix> MetaWeightGradientPositive;
		shared_ptr<CMatrix> MetaWeightGradientZero;
		shared_ptr<CMatrix> MetaWeightGradientNegative;

		shared_ptr<CMatrix> MetaBiasGradient;
		shared_ptr<CMatrix> BiasDecision;
		shared_ptr<CMatrix> BiasUpdatePositive;
		shared_ptr<CMatrix> BiasUpdateZero;
		shared_ptr<CMatrix> BiasUpdateNegative;
		shared_ptr<CMatrix> MetaBiasGradientPositive;
		shared_ptr<CMatrix> MetaBiasGradientZero;
		shared_ptr<CMatrix> MetaBiasGradientNegative;

		virtual ~ResilientPropagationLayer();
	};
}