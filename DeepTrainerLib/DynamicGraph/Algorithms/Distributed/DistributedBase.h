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
				NNTRAINERLIB_API explicit CDistributedBase(const CNeuralNetwork& neuralNetwork);
				NNTRAINERLIB_API virtual ~CDistributedBase();
				NNTRAINERLIB_API CDistributedBase(const CDistributedBase& other);
				NNTRAINERLIB_API CDistributedBase(CDistributedBase&& other);
				NNTRAINERLIB_API CDistributedBase& operator=(const CDistributedBase& other);
				NNTRAINERLIB_API CDistributedBase& operator=(CDistributedBase&& other);
				NNTRAINERLIB_API virtual double Learn();
				NNTRAINERLIB_API virtual void UpdateWeights() = 0;
				NNTRAINERLIB_API virtual void Stop();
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