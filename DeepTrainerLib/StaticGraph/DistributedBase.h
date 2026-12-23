//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "DeepTrainerAlgorithmBase.h"
#include <atomic>
namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Threading { class Locker; }

		class CDistributedBase : virtual public CDeepTrainerAlgorithmBase
		{
		public:
			DEEPTRAINER_API explicit CDistributedBase(const CNeuralNetwork& neuralNetwork);
			DEEPTRAINER_API virtual ~CDistributedBase();
			DEEPTRAINER_API CDistributedBase(const CDistributedBase& other);
			DEEPTRAINER_API CDistributedBase(CDistributedBase&& other);
			DEEPTRAINER_API CDistributedBase& operator=(const CDistributedBase& other);
			DEEPTRAINER_API CDistributedBase& operator=(CDistributedBase&& other);
			DEEPTRAINER_API virtual double Learn();
			DEEPTRAINER_API virtual void UpdateWeights() = 0;
			DEEPTRAINER_API virtual void Stop();
		protected:
			void CalculateGradients(uint startDataIndex, uint endDataIndex, uint distributionIndex);
			unique_ptr<Threading::Locker> locker;
			unique_ptr<vector<unique_ptr<CNeuralNetwork>>> distributedNeuralNetworks;
			std::atomic<bool> isCancelling{false};
		};
	}
}
