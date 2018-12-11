//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "BackpropagationBase.h"

namespace DeepTrainer
{
	class CBackpropagation : public CBackpropagationBase
	{
	public:
		NNTRAINERLIB_API explicit CBackpropagation(const CNeuralNetwork& neuralNetwork);
		NNTRAINERLIB_API ~CBackpropagation();
		NNTRAINERLIB_API CBackpropagation(const CBackpropagation& other);
		NNTRAINERLIB_API CBackpropagation(CBackpropagation&& other);
		NNTRAINERLIB_API CBackpropagation& operator=(const CBackpropagation& other);
		NNTRAINERLIB_API CBackpropagation& operator=(CBackpropagation&& other);
		NNTRAINERLIB_API virtual double Learn();
		MatrixType Momentum;
	protected:
		void CalculateGradients(unsigned int vectorIndex);
		virtual void UpdateWeights();
	};
}
