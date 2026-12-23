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
				case EAlgorithmType::Backpropagation: return make_shared<CBackpropagation>(neuralNetwork);
				case EAlgorithmType::BatchBackpropagation: return make_shared<CBatchBackpropagation>(neuralNetwork);
				case EAlgorithmType::DistributedBatchBackpropagation: return make_shared<CDistributedBatchBackpropagation>(neuralNetwork);
				case EAlgorithmType::ResilientPropagation: return make_shared<CResilientPropagation>(neuralNetwork);
				case EAlgorithmType::DistributedResilientPropagation: return make_shared<CDistributedResilientPropagation>(neuralNetwork);
				}
				throw std::invalid_argument("Unknown algorithm");
			}

		private:
			AlgorithmFactory();
			AlgorithmFactory(AlgorithmFactory const&);
			void operator=(AlgorithmFactory const&);
		};
	}
}
