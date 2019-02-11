//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../BackpropagationBase.h"
#include "DistributedBase.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Algorithms
	{
		namespace Distributed
		{
#pragma warning (disable:4250)
			class CDistributedBatchBackpropagation : public CBackpropagationBase, public CDistributedBase
			{
			public:
				DEEPTRAINER_API explicit CDistributedBatchBackpropagation(const CNeuralNetwork& neuralNetwork);
				DEEPTRAINER_API virtual ~CDistributedBatchBackpropagation();
				DEEPTRAINER_API CDistributedBatchBackpropagation(const CDistributedBatchBackpropagation& other);
				DEEPTRAINER_API CDistributedBatchBackpropagation(CDistributedBatchBackpropagation&& other);
				DEEPTRAINER_API CDistributedBatchBackpropagation& operator=(const CDistributedBatchBackpropagation& other);
				DEEPTRAINER_API CDistributedBatchBackpropagation& operator=(CDistributedBatchBackpropagation&& other);

				DEEPTRAINER_API virtual void SetLearnRate(MatrixType value) { CBackpropagationBase::SetLearnRate(value); }
				DEEPTRAINER_API virtual void SetMomentum(MatrixType value) { CBackpropagationBase::SetMomentum(value); }
				DEEPTRAINER_API virtual void SetL2Lambda(MatrixType value) { CBackpropagationBase::SetL2Lambda(value); }
				DEEPTRAINER_API virtual MatrixType GetLearnRate() { return CBackpropagationBase::GetLearnRate(); }
				DEEPTRAINER_API virtual MatrixType GetMomentum() { return CBackpropagationBase::GetMomentum(); }
				DEEPTRAINER_API virtual MatrixType GetL2Lambda() { return CBackpropagationBase::GetL2Lambda(); }
				DEEPTRAINER_API virtual EAlgorithmType GetAlgorithmType() { return EAlgorithmType::DistributedBatchBackpropagation; }
				virtual void UpdateWeights() { CBackpropagationBase::UpdateWeights(); }

				DEEPTRAINER_API virtual double Learn() { return CDistributedBase::Learn(); }
			};
		}
	}
}