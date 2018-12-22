//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "BackpropagationBase.h"

namespace Threading { class Locker; }

namespace DeepTrainer
{
	class CDistributedBase
	{
	public:
		NNTRAINERLIB_API explicit CDistributedBase(CDeepTrainerAlgorithmBase& algorithmBase, const CNeuralNetwork& neuralNetwork);
		NNTRAINERLIB_API ~CDistributedBase();
		NNTRAINERLIB_API CDistributedBase(const CDistributedBase& other);
		NNTRAINERLIB_API CDistributedBase(CDistributedBase&& other);
		NNTRAINERLIB_API CDistributedBase& operator=(const CDistributedBase& other);
		NNTRAINERLIB_API CDistributedBase& operator=(CDistributedBase&& other);
		NNTRAINERLIB_API virtual double Learn();
		NNTRAINERLIB_API virtual void UpdateWeights() = 0;
	protected:
		uint CalculateGradients(uint startDataIndex, uint endDataIndex, uint distributionIndex);
		unique_ptr<Threading::Locker> locker;
		unique_ptr<vector<unique_ptr<CNeuralNetwork>>> distributedNeuralNetworks;
		CDeepTrainerAlgorithmBase& AlgorithmBase;
	};
}