//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "BackpropagationBase.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Algorithms
	{
		class CBackpropagation : public CBackpropagationBase
		{
		public:
			NNTRAINERLIB_API explicit CBackpropagation(const CNeuralNetwork& neuralNetwork);
			NNTRAINERLIB_API virtual ~CBackpropagation();
			NNTRAINERLIB_API CBackpropagation(const CBackpropagation& other);
			NNTRAINERLIB_API CBackpropagation(CBackpropagation&& other);
			NNTRAINERLIB_API CBackpropagation& operator=(const CBackpropagation& other);
			NNTRAINERLIB_API CBackpropagation& operator=(CBackpropagation&& other);
			NNTRAINERLIB_API virtual double Learn();
			NNTRAINERLIB_API virtual EAlgorithmType GetAlgorithmType() { return EAlgorithmType::Backpropagation; }

		protected:
			void CalculateGradients(unsigned int vectorIndex);
		};
	}
}
