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
		virtual double Learn() = 0;
		NNTRAINERLIB_API void Test();
		NNTRAINERLIB_API void PropagateForward();
		NNTRAINERLIB_API void PropagateForward(CNeuralNetwork &nn);
		NNTRAINERLIB_API CNeuralNetwork& GetNeuralNetwork();
		unsigned long long Connections;
		long double TempMeanSquareError;
		MatrixType LearnRate;

	protected:
		CMatrix ActivateForward(const IMatrix& Inputs, IActivation &);
		void ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation &);
		void PropagateBack();
		void PropagateBack(CNeuralNetwork &nn);
		unique_ptr<Threading::Locker> locker;
		shared_ptr<CNeuralNetwork> NeuralNetwork;
		CNeuralNetwork &NN;
	};
}
