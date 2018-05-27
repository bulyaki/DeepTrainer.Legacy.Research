//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once
#include "IAlgorithm.h"
#include "Matrix.h"
#include "LayerParameterCollection.h"
#include "NeuralNetwork.h"
#include "Regularization.h"

namespace NNTrainerLib
{
	class CBackpropagationBase : public IAlgorithm, public Regularization
	{
	public:
		NNTRAINERLIB_API CBackpropagationBase(const CNeuralNetwork &neuralNetwork);
		NNTRAINERLIB_API ~CBackpropagationBase();
		NNTRAINERLIB_API CBackpropagationBase(CBackpropagationBase&& other);
		NNTRAINERLIB_API CBackpropagationBase(const CBackpropagationBase& other);
		NNTRAINERLIB_API CBackpropagationBase& operator=(const CBackpropagationBase& other);
		NNTRAINERLIB_API CBackpropagationBase& operator=(CBackpropagationBase&& other);
		virtual double Learn() = 0;
		//virtual double Learn(uint startDataIndex, uint endDataIndex) = 0;
		NNTRAINERLIB_API void Test();
		NNTRAINERLIB_API void PropagateForward();
		NNTRAINERLIB_API void PropagateForward(CNeuralNetwork &nn);
		unsigned long long Connections;
		long double TempMeanSquareError;

	protected:
		CMatrix ActivateForward(const IMatrix &);
		CMatrix ActivateBack(const IMatrix &);
		void PropagateBack();
		void PropagateBack(CNeuralNetwork &nn);
		shared_ptr<CNeuralNetwork> NeuralNetwork;
		CNeuralNetwork &NN;
	private:
	};
}
