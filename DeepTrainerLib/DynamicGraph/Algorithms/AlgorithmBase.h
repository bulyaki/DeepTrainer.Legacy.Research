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
			DEEPTRAINER_API explicit CAlgorithmBase(const CNeuralNetwork &neuralNetwork);
			DEEPTRAINER_API virtual ~CAlgorithmBase();
			DEEPTRAINER_API CAlgorithmBase(CAlgorithmBase&& other);
			DEEPTRAINER_API CAlgorithmBase(const CAlgorithmBase& other);
			DEEPTRAINER_API CAlgorithmBase& operator=(const CAlgorithmBase& other);
			DEEPTRAINER_API CAlgorithmBase& operator=(CAlgorithmBase&& other);

			DEEPTRAINER_API void Test();
			DEEPTRAINER_API void PropagateForward();
			DEEPTRAINER_API void PropagateForward(CNeuralNetwork &nn);
			DEEPTRAINER_API void PropagateBack();
			DEEPTRAINER_API void PropagateBack(CNeuralNetwork &nn);
			DEEPTRAINER_API virtual const weak_ptr<CNeuralNetwork> GetNeuralNetwork();
			DEEPTRAINER_API uint GetHardwareThreadCount();
			DEEPTRAINER_API virtual void SetConnections(unsigned long long);
			DEEPTRAINER_API virtual unsigned long long GetConnections();
			DEEPTRAINER_API virtual long double GetTempMeanSquareError();
			DEEPTRAINER_API virtual shared_ptr<Layer> LayerFactoryCreate(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount) = 0;
			DEEPTRAINER_API virtual double Learn() = 0;
			DEEPTRAINER_API virtual EAlgorithmType GetAlgorithmType() = 0;

		public:
			optional<shared_ptr<Layer>> PreviousLayer;
			optional<shared_ptr<Layer>> CurrentLayer;
			optional<shared_ptr<Layer>> NextLayer;

		protected:
			CMatrix ActivateForward(const IMatrix& Inputs, IActivation &);
			void ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation &);

			unsigned long long Connections;
			long double TempMeanSquareError;

			shared_ptr<CNeuralNetwork> NeuralNetwork;
			CNeuralNetwork &NN;
		};
	}
}