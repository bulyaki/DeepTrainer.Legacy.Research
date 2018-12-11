//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "ResilientPropagation.h"

namespace Threading { class Locker; }

namespace DeepTrainer
{
	class CDistributedResilientPropagation : public CResilientPropagation
	{
	public:
		double UpdateIncrement;
		double UpdateDecrement;
		double UpdateMinimum;
		double UpdateMaximum;
	public:
		NNTRAINERLIB_API explicit CDistributedResilientPropagation(const CNeuralNetwork &neuralNetwork);
		NNTRAINERLIB_API ~CDistributedResilientPropagation();
		NNTRAINERLIB_API CDistributedResilientPropagation(const CDistributedResilientPropagation& other);
		NNTRAINERLIB_API CDistributedResilientPropagation(CDistributedResilientPropagation&& other);
		NNTRAINERLIB_API CDistributedResilientPropagation& operator=(const CDistributedResilientPropagation& other);
		NNTRAINERLIB_API CDistributedResilientPropagation& operator=(CDistributedResilientPropagation&& other);
		NNTRAINERLIB_API virtual double Learn() override;
		NNTRAINERLIB_API uint GetHardwareThreadCount();
	private:
		uint CalculateGradients(uint startDataIndex, uint endDataIndex, uint distributionIndex);
		unique_ptr<Threading::Locker> locker;
		unique_ptr<vector<unique_ptr<CNeuralNetwork>>> distributedNeuralNetworks;
	};
}