//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "IAlgorithm.h"
#include "NeuralNetwork.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		using namespace std;

		class CDeepTrainerAlgorithmBase : public IAlgorithm
		{
			friend class CDistributedBase;
		public:
			DEEPTRAINER_API explicit CDeepTrainerAlgorithmBase(const CNeuralNetwork &neuralNetwork);
			DEEPTRAINER_API virtual ~CDeepTrainerAlgorithmBase();
			DEEPTRAINER_API CDeepTrainerAlgorithmBase(CDeepTrainerAlgorithmBase&& other);
			DEEPTRAINER_API CDeepTrainerAlgorithmBase(const CDeepTrainerAlgorithmBase& other);
			DEEPTRAINER_API CDeepTrainerAlgorithmBase& operator=(const CDeepTrainerAlgorithmBase& other);
			DEEPTRAINER_API CDeepTrainerAlgorithmBase& operator=(CDeepTrainerAlgorithmBase&& other);

			DEEPTRAINER_API void Test();
			DEEPTRAINER_API void PropagateForward();
			DEEPTRAINER_API void PropagateForward(CNeuralNetwork &nn);
			DEEPTRAINER_API virtual const weak_ptr<CNeuralNetwork> GetNeuralNetwork();
			DEEPTRAINER_API uint GetHardwareThreadCount();
			DEEPTRAINER_API virtual void SetConnections(unsigned long long);
			DEEPTRAINER_API virtual unsigned long long GetConnections();

			DEEPTRAINER_API virtual double Learn() = 0;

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