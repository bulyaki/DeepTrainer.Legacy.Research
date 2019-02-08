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
				NNTRAINERLIB_API explicit CBatchBackpropagation(const CNeuralNetwork& neuralNetwork);
				NNTRAINERLIB_API virtual ~CBatchBackpropagation();
				NNTRAINERLIB_API CBatchBackpropagation(const CBatchBackpropagation& other);
				NNTRAINERLIB_API CBatchBackpropagation(CBatchBackpropagation&& other);
				NNTRAINERLIB_API CBatchBackpropagation& operator=(const CBatchBackpropagation& other);
				NNTRAINERLIB_API CBatchBackpropagation& operator=(CBatchBackpropagation&& other);
				NNTRAINERLIB_API virtual double Learn();
				NNTRAINERLIB_API virtual EAlgorithmType GetAlgorithmType() override { return EAlgorithmType::BatchBackpropagation; }
				uint BatchSize;
			protected:
				void CalculateGradients(uint batchStart, uint batchEnd);
			};
		}
	}
}