//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "ResilientPropagationBase.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Algorithms
	{
		class CResilientPropagation : public CResilientPropagationBase
		{
		public:
			DEEPTRAINER_API explicit CResilientPropagation(const CNeuralNetwork &neuralNetwork);
			DEEPTRAINER_API virtual ~CResilientPropagation();
			DEEPTRAINER_API CResilientPropagation(const CResilientPropagation& other);
			DEEPTRAINER_API CResilientPropagation(CResilientPropagation&& other);
			DEEPTRAINER_API CResilientPropagation& operator=(const CResilientPropagation& other);
			DEEPTRAINER_API CResilientPropagation& operator=(CResilientPropagation&& other);
			DEEPTRAINER_API virtual double Learn();
			DEEPTRAINER_API virtual EAlgorithmType GetAlgorithmType() { return EAlgorithmType::ResilientPropagation; }
		protected:
			void CalculateGradients();
		};
	}
}
