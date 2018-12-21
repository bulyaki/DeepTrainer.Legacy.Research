//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "BackpropagationBase.h"

namespace DeepTrainer
{
	namespace Threading { class Locker; }

	class CResilientPropagation : public CBackpropagationBase
	{
	public:
		NNTRAINERLIB_API explicit CResilientPropagation(const CNeuralNetwork &neuralNetwork);
		NNTRAINERLIB_API ~CResilientPropagation();
		NNTRAINERLIB_API CResilientPropagation(const CResilientPropagation& other);
		NNTRAINERLIB_API CResilientPropagation(CResilientPropagation&& other);
		NNTRAINERLIB_API CResilientPropagation& operator=(const CResilientPropagation& other);
		NNTRAINERLIB_API CResilientPropagation& operator=(CResilientPropagation&& other);
		NNTRAINERLIB_API virtual double Learn();
		NNTRAINERLIB_API virtual void SetUpdateIncrement(MatrixType);
		NNTRAINERLIB_API virtual void SetUpdateDecrement(MatrixType);
		NNTRAINERLIB_API virtual void SetUpdateMinimum(MatrixType);
		NNTRAINERLIB_API virtual void SetUpdateMaximum(MatrixType);
		NNTRAINERLIB_API virtual MatrixType GetUpdateIncrement();
		NNTRAINERLIB_API virtual MatrixType GetUpdateDecrement();
		NNTRAINERLIB_API virtual MatrixType GetUpdateMinimum();
		NNTRAINERLIB_API virtual MatrixType GetUpdateMaximum();

	protected:
		void UpdateWeights();
		MatrixType UpdateIncrement;
		MatrixType UpdateDecrement;
		MatrixType UpdateMinimum;
		MatrixType UpdateMaximum;

	private:
		void CalculateGradients();
		unique_ptr<Threading::Locker> locker;
	};
}