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
			DEEPTRAINER_API explicit CBackpropagation(const CNeuralNetwork& neuralNetwork);
			DEEPTRAINER_API virtual ~CBackpropagation();
			DEEPTRAINER_API CBackpropagation(const CBackpropagation& other);
			DEEPTRAINER_API CBackpropagation(CBackpropagation&& other);
			DEEPTRAINER_API CBackpropagation& operator=(const CBackpropagation& other);
			DEEPTRAINER_API CBackpropagation& operator=(CBackpropagation&& other);
			DEEPTRAINER_API virtual double Learn();
			DEEPTRAINER_API virtual EAlgorithmType GetAlgorithmType() { return EAlgorithmType::Backpropagation; }

		protected:
			void CalculateGradients(unsigned int vectorIndex);
		};
	}
}
