//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../ResilientPropagation.h"
#include "DistributedBase.h"


namespace DeepTrainer::DynamicGraph
{
	namespace Utils::Threading{ class Locker; }

	namespace Algorithms
	{
		namespace Distributed
		{
#pragma warning (disable:4250)
			class CDistributedResilientPropagation : public CResilientPropagationBase, public CDistributedBase
			{
			public:
				double UpdateIncrement;
				double UpdateDecrement;
				double UpdateMinimum;
				double UpdateMaximum;
			public:
				DEEPTRAINER_API explicit CDistributedResilientPropagation(const CNeuralNetwork &neuralNetwork);
				DEEPTRAINER_API virtual ~CDistributedResilientPropagation();
				DEEPTRAINER_API CDistributedResilientPropagation(const CDistributedResilientPropagation& other);
				DEEPTRAINER_API CDistributedResilientPropagation(CDistributedResilientPropagation&& other);
				DEEPTRAINER_API CDistributedResilientPropagation& operator=(const CDistributedResilientPropagation& other);
				DEEPTRAINER_API CDistributedResilientPropagation& operator=(CDistributedResilientPropagation&& other);

				DEEPTRAINER_API virtual void SetUpdateIncrement(MatrixType value) { CResilientPropagationBase::SetUpdateIncrement(value); }
				DEEPTRAINER_API virtual void SetUpdateDecrement(MatrixType value) { CResilientPropagationBase::SetUpdateDecrement(value); }
				DEEPTRAINER_API virtual void SetUpdateMinimum(MatrixType value) { CResilientPropagationBase::SetUpdateMinimum(value); }
				DEEPTRAINER_API virtual void SetUpdateMaximum(MatrixType value) { CResilientPropagationBase::SetUpdateMaximum(value); }
				DEEPTRAINER_API virtual MatrixType GetUpdateIncrement() { return CResilientPropagationBase::GetUpdateIncrement(); }
				DEEPTRAINER_API virtual MatrixType GetUpdateDecrement() { return CResilientPropagationBase::GetUpdateDecrement(); }
				DEEPTRAINER_API virtual MatrixType GetUpdateMinimum() { return CResilientPropagationBase::GetUpdateMinimum(); }
				DEEPTRAINER_API virtual MatrixType GetUpdateMaximum() { return CResilientPropagationBase::GetUpdateMaximum(); }
				DEEPTRAINER_API virtual EAlgorithmType GetAlgorithmType() { return EAlgorithmType::DistributedResilientPropagation; }
				virtual void UpdateWeights() { CResilientPropagationBase::UpdateWeights(); }

				DEEPTRAINER_API virtual double Learn() { return CDistributedBase::Learn(); }
			};
		}
	}
}
