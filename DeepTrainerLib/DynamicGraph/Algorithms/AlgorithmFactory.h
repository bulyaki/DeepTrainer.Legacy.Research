//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "AlgorithmBase.h"
#include "Backpropagation.h"
#include "ResilientPropagation.h"
#include "../Algorithms/Distributed/BatchBackpropagation.h"
#include "../Algorithms/Distributed/DistributedBatchBackpropagation.h"
#include "../Algorithms/Distributed/DistributedResilientPropagation.h"

namespace DeepTrainer::DynamicGraph
{
	using namespace Network;
	using namespace Algorithms;

	namespace Algorithms
	{
		using namespace Distributed;
		using namespace std;

		class AlgorithmFactory
		{
		public:
			static shared_ptr<CAlgorithmBase> Create(const CNeuralNetwork& neuralNetwork, EAlgorithmType algorithm)
			{
				switch (algorithm)
				{
				default:
				case EAlgorithmType::Backpropagation: return dynamic_pointer_cast<CAlgorithmBase>(make_shared<CBackpropagation>(CBackpropagation(neuralNetwork)));
				case EAlgorithmType::BatchBackpropagation: return dynamic_pointer_cast<CAlgorithmBase>(make_shared<CBatchBackpropagation>(CBatchBackpropagation(neuralNetwork)));
				case EAlgorithmType::DistributedBatchBackpropagation: return dynamic_pointer_cast<CAlgorithmBase>(make_shared<CDistributedBatchBackpropagation>(CDistributedBatchBackpropagation(neuralNetwork)));
				case EAlgorithmType::ResilientPropagation: return dynamic_pointer_cast<CAlgorithmBase>(make_shared<CResilientPropagation>(CResilientPropagation(neuralNetwork)));
				case EAlgorithmType::DistributedResilientPropagation: return dynamic_pointer_cast<CAlgorithmBase>(make_shared<CDistributedResilientPropagation>(CDistributedResilientPropagation(neuralNetwork)));
				}
			}

		private:
			AlgorithmFactory();
			AlgorithmFactory(AlgorithmFactory const&);
			void operator=(AlgorithmFactory const&);
		};
	}
}
