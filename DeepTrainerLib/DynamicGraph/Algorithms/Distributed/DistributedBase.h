//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../AlgorithmBase.h"

namespace std { template<class T> class future; }

namespace DeepTrainer::DynamicGraph
{
	namespace Utils::Threading { class Locker; }

	using namespace Network;
	using namespace Utils::Threading;

	namespace Algorithms
	{
		namespace Distributed
		{
			using namespace std;

			class CDistributedBase : virtual public CAlgorithmBase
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
				uint CalculateGradients(uint startDataIndex, uint endDataIndex, uint distributionIndex);
				unique_ptr<Locker> locker;
				unique_ptr<vector<unique_ptr<CNeuralNetwork>>> distributedNeuralNetworks;
				unique_ptr<vector<future<uint>>> concurrentTasks;
				bool isCancelling;
			};
		}
	}
}