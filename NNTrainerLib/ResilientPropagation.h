//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once
#include "BackpropagationBase.h"

namespace NNTrainerLib
{
	class CResilientPropagation : public CBackpropagationBase
	{
	public:
		long double RPropUpdateIncrement;
		long double RPropUpdateDecrement;
		long double RPropMinUpdate;
		long double RPropMaxUpdate;
	public:
		NNTRAINERLIB_API CResilientPropagation(const CNeuralNetwork &neuralNetwork);
		NNTRAINERLIB_API ~CResilientPropagation();
		NNTRAINERLIB_API CResilientPropagation(const CResilientPropagation& other);
		NNTRAINERLIB_API CResilientPropagation(CResilientPropagation&& other);
		NNTRAINERLIB_API CResilientPropagation& operator=(const CResilientPropagation& other);
		NNTRAINERLIB_API CResilientPropagation& operator=(CResilientPropagation&& other);
		NNTRAINERLIB_API virtual double Learn();
	private:
		void CalculateGradients();
		void UpdateWeights();
	};
}