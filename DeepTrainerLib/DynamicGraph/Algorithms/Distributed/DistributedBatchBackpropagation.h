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
			class CDistributedBatchBackpropagation : public CBackpropagationBase, public CDistributedBase
			{
			public:
				NNTRAINERLIB_API explicit CDistributedBatchBackpropagation(const CNeuralNetwork& neuralNetwork);
				NNTRAINERLIB_API virtual ~CDistributedBatchBackpropagation();
				NNTRAINERLIB_API CDistributedBatchBackpropagation(const CDistributedBatchBackpropagation& other);
				NNTRAINERLIB_API CDistributedBatchBackpropagation(CDistributedBatchBackpropagation&& other);
				NNTRAINERLIB_API CDistributedBatchBackpropagation& operator=(const CDistributedBatchBackpropagation& other);
				NNTRAINERLIB_API CDistributedBatchBackpropagation& operator=(CDistributedBatchBackpropagation&& other);

				NNTRAINERLIB_API virtual void SetLearnRate(MatrixType value) { CBackpropagationBase::SetLearnRate(value); }
				NNTRAINERLIB_API virtual void SetMomentum(MatrixType value) { CBackpropagationBase::SetMomentum(value); }
				NNTRAINERLIB_API virtual void SetL2Lambda(MatrixType value) { CBackpropagationBase::SetL2Lambda(value); }
				NNTRAINERLIB_API virtual MatrixType GetLearnRate() { return CBackpropagationBase::GetLearnRate(); }
				NNTRAINERLIB_API virtual MatrixType GetMomentum() { return CBackpropagationBase::GetMomentum(); }
				NNTRAINERLIB_API virtual MatrixType GetL2Lambda() { return CBackpropagationBase::GetL2Lambda(); }
				NNTRAINERLIB_API virtual EAlgorithmType GetAlgorithmType() { return EAlgorithmType::DistributedBatchBackpropagation; }
				virtual void UpdateWeights() { CBackpropagationBase::UpdateWeights(); }

				NNTRAINERLIB_API virtual double Learn() { return CDistributedBase::Learn(); }
			};
		}
	}
}