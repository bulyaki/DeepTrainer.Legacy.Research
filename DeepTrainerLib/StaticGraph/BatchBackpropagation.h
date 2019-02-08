//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Backpropagation.h"
namespace DeepTrainer
{
	namespace StaticGraph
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
			uint BatchSize;
		protected:
			void CalculateGradients(uint batchStart, uint batchEnd);
		};
	}
}