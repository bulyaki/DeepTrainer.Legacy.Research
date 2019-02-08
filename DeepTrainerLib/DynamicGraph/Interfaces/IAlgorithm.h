//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "IMatrix.h"
#include "IActivation.h"
#include "../Algorithms/Types.h"
#include "../Network/Layers/Layer.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Network { class CNeuralNetwork; }

	namespace Interfaces
	{
		using namespace Network;
		using namespace Network::Layers;

		class IAlgorithm
		{
		public:
			virtual double Learn() = 0;
			virtual CMatrix ActivateForward(const IMatrix& Inputs, IActivation &) = 0;
			virtual void ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation &) = 0;
			virtual void PropagateForward() = 0;
			virtual void PropagateBack() = 0;
			virtual void Test() = 0;
			virtual shared_ptr<Layer> LayerFactoryCreate(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount) = 0;
			virtual EAlgorithmType GetAlgorithmType() = 0;
			virtual const weak_ptr<CNeuralNetwork> GetNeuralNetwork() = 0;
		};
	}
}
