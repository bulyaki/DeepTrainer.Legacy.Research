//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "BackpropagationBase.h"

namespace Threading { class Locker; }

namespace NNTrainerLib
{
	class CDistributedBatchBackpropagation : public CBackpropagationBase
	{
	public:
		NNTRAINERLIB_API CDistributedBatchBackpropagation(const CNeuralNetwork& neuralNetwork);
		NNTRAINERLIB_API ~CDistributedBatchBackpropagation();
		NNTRAINERLIB_API CDistributedBatchBackpropagation(const CDistributedBatchBackpropagation& other);
		NNTRAINERLIB_API CDistributedBatchBackpropagation(CDistributedBatchBackpropagation&& other);
		NNTRAINERLIB_API CDistributedBatchBackpropagation& operator=(const CDistributedBatchBackpropagation& other);
		NNTRAINERLIB_API CDistributedBatchBackpropagation& operator=(CDistributedBatchBackpropagation&& other);
		NNTRAINERLIB_API virtual double Learn();
		NNTRAINERLIB_API uint GetHardwareThreadCount();
		MatrixType LearnRate;
		MatrixType Momentum;
	protected:
		void CalculateGradients(uint vectorIndex);
		uint CalculateGradients(uint startDataIndex, uint endDataIndex, uint distributionIndex);
		unique_ptr<Threading::Locker> locker;
		virtual void UpdateWeights();
		unique_ptr<vector<shared_ptr<CNeuralNetwork>>> distributedNeuralNetworks;
	};
}
