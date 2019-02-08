//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../Interfaces/IAlgorithm.h"
#include <optional>

namespace DeepTrainer::DynamicGraph
{
	namespace Network { class CNeuralNetwork; }

	namespace Algorithms
	{
		using namespace Utils::Threading;
		using namespace Interfaces;
		using namespace Network;
		using namespace Network::Layers;
		using namespace std;

		class CAlgorithmBase : public IAlgorithm
		{
		public:
			NNTRAINERLIB_API explicit CAlgorithmBase(const CNeuralNetwork &neuralNetwork);
			NNTRAINERLIB_API virtual ~CAlgorithmBase();
			NNTRAINERLIB_API CAlgorithmBase(CAlgorithmBase&& other);
			NNTRAINERLIB_API CAlgorithmBase(const CAlgorithmBase& other);
			NNTRAINERLIB_API CAlgorithmBase& operator=(const CAlgorithmBase& other);
			NNTRAINERLIB_API CAlgorithmBase& operator=(CAlgorithmBase&& other);

			NNTRAINERLIB_API void Test();
			NNTRAINERLIB_API void PropagateForward();
			NNTRAINERLIB_API void PropagateForward(CNeuralNetwork &nn);
			NNTRAINERLIB_API virtual const weak_ptr<CNeuralNetwork> GetNeuralNetwork();
			NNTRAINERLIB_API uint GetHardwareThreadCount();
			NNTRAINERLIB_API virtual void SetConnections(unsigned long long);
			NNTRAINERLIB_API virtual unsigned long long GetConnections();
			NNTRAINERLIB_API virtual shared_ptr<Layer> LayerFactoryCreate(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount) = 0;
			NNTRAINERLIB_API virtual double Learn() = 0;
			NNTRAINERLIB_API virtual EAlgorithmType GetAlgorithmType() = 0;

		public:
			optional<shared_ptr<Layer>> PreviousLayer;
			optional<shared_ptr<Layer>> CurrentLayer;
			optional<shared_ptr<Layer>> NextLayer;

		protected:
			CMatrix ActivateForward(const IMatrix& Inputs, IActivation &);
			void ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation &);
			void PropagateBack();
			void PropagateBack(CNeuralNetwork &nn);

			unsigned long long Connections;
			long double TempMeanSquareError;

			shared_ptr<CNeuralNetwork> NeuralNetwork;
			CNeuralNetwork &NN;
		};
	}
}