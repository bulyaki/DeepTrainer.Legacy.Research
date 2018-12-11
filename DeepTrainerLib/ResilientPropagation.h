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
		double UpdateIncrement;
		double UpdateDecrement;
		double UpdateMinimum;
		double UpdateMaximum;
	public:
		NNTRAINERLIB_API explicit CResilientPropagation(const CNeuralNetwork &neuralNetwork);
		NNTRAINERLIB_API ~CResilientPropagation();
		NNTRAINERLIB_API CResilientPropagation(const CResilientPropagation& other);
		NNTRAINERLIB_API CResilientPropagation(CResilientPropagation&& other);
		NNTRAINERLIB_API CResilientPropagation& operator=(const CResilientPropagation& other);
		NNTRAINERLIB_API CResilientPropagation& operator=(CResilientPropagation&& other);
		NNTRAINERLIB_API virtual double Learn();
	protected:
		void UpdateWeights();
	private:
		void CalculateGradients();
		unique_ptr<Threading::Locker> locker;
	};
}