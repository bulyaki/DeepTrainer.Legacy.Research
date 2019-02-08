//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "ResilientPropagationBase.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		class CResilientPropagation : public CResilientPropagationBase
		{
		public:
			NNTRAINERLIB_API explicit CResilientPropagation(const CNeuralNetwork &neuralNetwork);
			NNTRAINERLIB_API virtual ~CResilientPropagation();
			NNTRAINERLIB_API CResilientPropagation(const CResilientPropagation& other);
			NNTRAINERLIB_API CResilientPropagation(CResilientPropagation&& other);
			NNTRAINERLIB_API CResilientPropagation& operator=(const CResilientPropagation& other);
			NNTRAINERLIB_API CResilientPropagation& operator=(CResilientPropagation&& other);
			NNTRAINERLIB_API virtual double Learn();

		protected:
			void CalculateGradients();
		};
	}
}
