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
			class CDistributedResilientPropagation : public CResilientPropagationBase, public CDistributedBase
			{
			public:
				double UpdateIncrement;
				double UpdateDecrement;
				double UpdateMinimum;
				double UpdateMaximum;
			public:
				NNTRAINERLIB_API explicit CDistributedResilientPropagation(const CNeuralNetwork &neuralNetwork);
				NNTRAINERLIB_API virtual ~CDistributedResilientPropagation();
				NNTRAINERLIB_API CDistributedResilientPropagation(const CDistributedResilientPropagation& other);
				NNTRAINERLIB_API CDistributedResilientPropagation(CDistributedResilientPropagation&& other);
				NNTRAINERLIB_API CDistributedResilientPropagation& operator=(const CDistributedResilientPropagation& other);
				NNTRAINERLIB_API CDistributedResilientPropagation& operator=(CDistributedResilientPropagation&& other);

				NNTRAINERLIB_API virtual void SetUpdateIncrement(MatrixType value) { CResilientPropagationBase::SetUpdateIncrement(value); }
				NNTRAINERLIB_API virtual void SetUpdateDecrement(MatrixType value) { CResilientPropagationBase::SetUpdateDecrement(value); }
				NNTRAINERLIB_API virtual void SetUpdateMinimum(MatrixType value) { CResilientPropagationBase::SetUpdateMinimum(value); }
				NNTRAINERLIB_API virtual void SetUpdateMaximum(MatrixType value) { CResilientPropagationBase::SetUpdateMaximum(value); }
				NNTRAINERLIB_API virtual MatrixType GetUpdateIncrement() { return CResilientPropagationBase::GetUpdateIncrement(); }
				NNTRAINERLIB_API virtual MatrixType GetUpdateDecrement() { return CResilientPropagationBase::GetUpdateDecrement(); }
				NNTRAINERLIB_API virtual MatrixType GetUpdateMinimum() { return CResilientPropagationBase::GetUpdateMinimum(); }
				NNTRAINERLIB_API virtual MatrixType GetUpdateMaximum() { return CResilientPropagationBase::GetUpdateMaximum(); }
				NNTRAINERLIB_API virtual EAlgorithmType GetAlgorithmType() { return EAlgorithmType::DistributedResilientPropagation; }
				virtual void UpdateWeights() { CResilientPropagationBase::UpdateWeights(); }

				NNTRAINERLIB_API virtual double Learn() { return CDistributedBase::Learn(); }
			};
		}
	}
}
