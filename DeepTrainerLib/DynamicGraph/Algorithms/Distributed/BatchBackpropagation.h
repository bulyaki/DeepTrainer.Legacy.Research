//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../Backpropagation.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Algorithms
	{
		namespace Distributed
		{
			class CBatchBackpropagation : public CBackpropagation
			{
			public:
				DEEPTRAINER_API explicit CBatchBackpropagation(const CNeuralNetwork& neuralNetwork);
				DEEPTRAINER_API virtual ~CBatchBackpropagation();
				DEEPTRAINER_API CBatchBackpropagation(const CBatchBackpropagation& other);
				DEEPTRAINER_API CBatchBackpropagation(CBatchBackpropagation&& other);
				DEEPTRAINER_API CBatchBackpropagation& operator=(const CBatchBackpropagation& other);
				DEEPTRAINER_API CBatchBackpropagation& operator=(CBatchBackpropagation&& other);
				DEEPTRAINER_API double Learn() override;
				DEEPTRAINER_API virtual EAlgorithmType GetAlgorithmType() override { return EAlgorithmType::BatchBackpropagation; }
				uint BatchSize;
			protected:
				void CalculateGradients(uint batchStart, uint batchEnd);
			};
		}
	}
}