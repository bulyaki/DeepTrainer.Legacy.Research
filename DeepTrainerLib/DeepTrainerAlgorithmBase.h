//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "IAlgorithm.h"
#include "NeuralNetwork.h"

namespace DeepTrainer
{
	using namespace std;

	namespace Threading { class Locker; }

	class CDeepTrainerAlgorithmBase : public IAlgorithm
	{
		friend class CDistributedBase;
	public:
		NNTRAINERLIB_API explicit CDeepTrainerAlgorithmBase(const CNeuralNetwork &neuralNetwork);
		NNTRAINERLIB_API virtual ~CDeepTrainerAlgorithmBase();
		NNTRAINERLIB_API CDeepTrainerAlgorithmBase(CDeepTrainerAlgorithmBase&& other);
		NNTRAINERLIB_API CDeepTrainerAlgorithmBase(const CDeepTrainerAlgorithmBase& other);
		NNTRAINERLIB_API CDeepTrainerAlgorithmBase& operator=(const CDeepTrainerAlgorithmBase& other);
		NNTRAINERLIB_API CDeepTrainerAlgorithmBase& operator=(CDeepTrainerAlgorithmBase&& other);

		NNTRAINERLIB_API void Test();
		NNTRAINERLIB_API void PropagateForward();
		NNTRAINERLIB_API void PropagateForward(CNeuralNetwork &nn);
		NNTRAINERLIB_API virtual const CNeuralNetwork& GetNeuralNetwork();
		NNTRAINERLIB_API uint GetHardwareThreadCount();
		NNTRAINERLIB_API virtual void SetConnections(unsigned long long);
		NNTRAINERLIB_API virtual unsigned long long GetConnections();

		NNTRAINERLIB_API virtual double Learn() = 0;

	protected:
		CMatrix ActivateForward(const IMatrix& Inputs, IActivation &);
		void ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation &);
		void PropagateBack();
		void PropagateBack(CNeuralNetwork &nn);

		unsigned long long Connections;
		long double TempMeanSquareError;

		shared_ptr<CNeuralNetwork> NeuralNetwork;
		CNeuralNetwork &NN;
		unique_ptr<Threading::Locker> locker;
	};
}