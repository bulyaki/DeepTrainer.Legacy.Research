//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "IAlgorithm.h"
#include "Activation.h"
#include "Matrix.h"
#include "LayerParameterCollection.h"
#include "NeuralNetwork.h"
#include "Regularization.h"

namespace DeepTrainer
{
	using namespace std;

	class CBackpropagationBase : public IAlgorithm
	{
	public:
		NNTRAINERLIB_API explicit CBackpropagationBase(const CNeuralNetwork &neuralNetwork);
		NNTRAINERLIB_API ~CBackpropagationBase();
		NNTRAINERLIB_API CBackpropagationBase(CBackpropagationBase&& other);
		NNTRAINERLIB_API CBackpropagationBase(const CBackpropagationBase& other);
		NNTRAINERLIB_API CBackpropagationBase& operator=(const CBackpropagationBase& other);
		NNTRAINERLIB_API CBackpropagationBase& operator=(CBackpropagationBase&& other);
		NNTRAINERLIB_API void Test();
		NNTRAINERLIB_API void PropagateForward();
		NNTRAINERLIB_API void PropagateForward(CNeuralNetwork &nn);
		NNTRAINERLIB_API CNeuralNetwork& GetNeuralNetwork();
		NNTRAINERLIB_API virtual void SetLearnRate(MatrixType);
		NNTRAINERLIB_API virtual void SetMomentum(MatrixType);
		NNTRAINERLIB_API virtual void SetL2Lambda(MatrixType);
		NNTRAINERLIB_API virtual MatrixType GetLearnRate();
		NNTRAINERLIB_API virtual MatrixType GetMomentum();
		NNTRAINERLIB_API virtual MatrixType GetL2Lambda();

		virtual double Learn() = 0;

		unsigned long long Connections;
		long double TempMeanSquareError;

	protected:
		CMatrix ActivateForward(const IMatrix& Inputs, IActivation &);
		void ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation &);
		void PropagateBack();
		void PropagateBack(CNeuralNetwork &nn);
		void UpdateWeights();
		unique_ptr<Threading::Locker> locker;
		shared_ptr<CNeuralNetwork> NeuralNetwork;
		CNeuralNetwork &NN;

		MatrixType LearnRate;
		MatrixType Momentum;
		MatrixType L2Lambda;
	};
}
