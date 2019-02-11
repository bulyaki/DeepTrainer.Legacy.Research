//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "DeepTrainerAlgorithmBase.h"
#include "IResilientPropagation.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		class CResilientPropagationBase : virtual public CDeepTrainerAlgorithmBase, public IResilientPropagation
		{
			friend class CDistributedBase;
		public:
			DEEPTRAINER_API explicit CResilientPropagationBase(const CNeuralNetwork &neuralNetwork);
			DEEPTRAINER_API virtual ~CResilientPropagationBase();
			DEEPTRAINER_API CResilientPropagationBase(CResilientPropagationBase&& other);
			DEEPTRAINER_API CResilientPropagationBase(const CResilientPropagationBase& other);
			DEEPTRAINER_API CResilientPropagationBase& operator=(const CResilientPropagationBase& other);
			DEEPTRAINER_API CResilientPropagationBase& operator=(CResilientPropagationBase&& other);

			DEEPTRAINER_API virtual void SetUpdateIncrement(MatrixType);
			DEEPTRAINER_API virtual void SetUpdateDecrement(MatrixType);
			DEEPTRAINER_API virtual void SetUpdateMinimum(MatrixType);
			DEEPTRAINER_API virtual void SetUpdateMaximum(MatrixType);
			DEEPTRAINER_API virtual MatrixType GetUpdateIncrement();
			DEEPTRAINER_API virtual MatrixType GetUpdateDecrement();
			DEEPTRAINER_API virtual MatrixType GetUpdateMinimum();
			DEEPTRAINER_API virtual MatrixType GetUpdateMaximum();

			DEEPTRAINER_API virtual double Learn() = 0;

		protected:
			void UpdateWeights();

			MatrixType UpdateIncrement;
			MatrixType UpdateDecrement;
			MatrixType UpdateMinimum;
			MatrixType UpdateMaximum;
		};
	}
}
