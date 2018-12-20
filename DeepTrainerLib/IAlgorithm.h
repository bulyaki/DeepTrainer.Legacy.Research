//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "IMatrix.h"
#include "IActivation.h"

namespace DeepTrainer
{
	class CMatrix;
	class CNeuralNetwork;

	class IAlgorithm
	{
	public:
		virtual double Learn() = 0;
		virtual CMatrix ActivateForward(const IMatrix& Inputs, IActivation &) = 0;
		virtual void ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation &) = 0;
		virtual void PropagateForward() = 0;
		virtual void PropagateBack() = 0;
		virtual void SetLearnRate(MatrixType) = 0;
		virtual void SetMomentum(MatrixType) = 0;
		virtual void SetL2Lambda(MatrixType) = 0;
		virtual MatrixType GetLearnRate() = 0;
		virtual MatrixType GetMomentum() = 0;
		virtual MatrixType GetL2Lambda() = 0;
		virtual void Test() = 0;
		virtual CNeuralNetwork& GetNeuralNetwork() = 0;
	};
}
