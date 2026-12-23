//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once
#include <atomic>

#include "../Interfaces/IAlgorithm.h"
#include <optional>

namespace DeepTrainer::DynamicGraph
{
	namespace Network { class CNeuralNetwork; struct TrainingOptions; }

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

			DEEPTRAINER_API void Test() override;
			DEEPTRAINER_API void PropagateForward() override;
			DEEPTRAINER_API void PropagateForward(CNeuralNetwork &nn);
			DEEPTRAINER_API void PropagateBack() override;
			DEEPTRAINER_API void PropagateBack(CNeuralNetwork &nn);
			DEEPTRAINER_API virtual const weak_ptr<CNeuralNetwork> GetNeuralNetwork() override;
			DEEPTRAINER_API uint GetHardwareThreadCount();
			DEEPTRAINER_API virtual void SetConnections(unsigned long long);
			DEEPTRAINER_API virtual unsigned long long GetConnections();
			DEEPTRAINER_API virtual long double GetTempMeanSquareError();
			DEEPTRAINER_API virtual shared_ptr<Layer> LayerFactoryCreate(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount) override = 0;
			DEEPTRAINER_API virtual double Learn() override = 0;
			DEEPTRAINER_API virtual EAlgorithmType GetAlgorithmType() override = 0;

		public:
			optional<shared_ptr<Layer>> PreviousLayer;
			optional<shared_ptr<Layer>> CurrentLayer;
			optional<shared_ptr<Layer>> NextLayer;

		protected:
			CMatrix ActivateForward(const IMatrix& inputs, IActivation& activation) override;
			void ActivateBack(IMatrix& inputs, const IMatrix& outputs, IActivation& activation) override;
			TrainingOptions Options();
			double RunEpoch(uint batchSize = 0, const atomic<bool>* cancelled = nullptr);
			unsigned long long Connections;
			long double TempMeanSquareError;
			shared_ptr<CNeuralNetwork> NeuralNetwork;
			CNeuralNetwork &NN;
		};
	}
}
