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
			DEEPTRAINER_API explicit CBackpropagationBase(const CNeuralNetwork &neuralNetwork);
			DEEPTRAINER_API virtual ~CBackpropagationBase();
			DEEPTRAINER_API CBackpropagationBase(CBackpropagationBase&& other);
			DEEPTRAINER_API CBackpropagationBase(const CBackpropagationBase& other);
			DEEPTRAINER_API CBackpropagationBase& operator=(const CBackpropagationBase& other);
			DEEPTRAINER_API CBackpropagationBase& operator=(CBackpropagationBase&& other);

			DEEPTRAINER_API virtual void SetLearnRate(MatrixType);
			DEEPTRAINER_API virtual void SetMomentum(MatrixType);
			DEEPTRAINER_API virtual void SetL2Lambda(MatrixType);
			DEEPTRAINER_API virtual MatrixType GetLearnRate();
			DEEPTRAINER_API virtual MatrixType GetMomentum();
			DEEPTRAINER_API virtual MatrixType GetL2Lambda();

			DEEPTRAINER_API virtual double Learn() = 0;

		protected:
			void UpdateWeights();

			MatrixType LearnRate;
			MatrixType Momentum;
			MatrixType L2Lambda;
		};
	}
}
