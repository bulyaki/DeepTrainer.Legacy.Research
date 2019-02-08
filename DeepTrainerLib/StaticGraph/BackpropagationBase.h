//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "DeepTrainerAlgorithmBase.h"
#include "IBackpropagation.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		using namespace std;

		class CBackpropagationBase : virtual public CDeepTrainerAlgorithmBase, public IBackpropagation
		{
		public:
			NNTRAINERLIB_API explicit CBackpropagationBase(const CNeuralNetwork &neuralNetwork);
			NNTRAINERLIB_API virtual ~CBackpropagationBase();
			NNTRAINERLIB_API CBackpropagationBase(CBackpropagationBase&& other);
			NNTRAINERLIB_API CBackpropagationBase(const CBackpropagationBase& other);
			NNTRAINERLIB_API CBackpropagationBase& operator=(const CBackpropagationBase& other);
			NNTRAINERLIB_API CBackpropagationBase& operator=(CBackpropagationBase&& other);

			NNTRAINERLIB_API virtual void SetLearnRate(MatrixType);
			NNTRAINERLIB_API virtual void SetMomentum(MatrixType);
			NNTRAINERLIB_API virtual void SetL2Lambda(MatrixType);
			NNTRAINERLIB_API virtual MatrixType GetLearnRate();
			NNTRAINERLIB_API virtual MatrixType GetMomentum();
			NNTRAINERLIB_API virtual MatrixType GetL2Lambda();

			NNTRAINERLIB_API virtual double Learn() = 0;

		protected:
			void UpdateWeights();

			MatrixType LearnRate;
			MatrixType Momentum;
			MatrixType L2Lambda;
		};
	}
}
