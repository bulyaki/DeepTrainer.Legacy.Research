//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "BatchBackpropagation.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			BatchBackpropagation::BatchBackpropagation(NeuralNetwork ^neuralNetwork)
				: DisposableWrapper(new CBatchBackpropagation(*neuralNetwork->GetNative()))
			{
			}

			double BatchBackpropagation::Learn(void)
			{
				return (double)GetInstance()->Learn();
			}

			unsigned long long BatchBackpropagation::GetConnections()
			{
				return GetInstance()->GetConnections();
			}

			unsigned int BatchBackpropagation::BatchSize::get()
			{
				return GetInstance()->BatchSize;
			};

			void BatchBackpropagation::BatchSize::set(unsigned int value)
			{
				GetInstance()->BatchSize = value;
			};

			NeuralNetwork^ BatchBackpropagation::GetNeuralNetwork()
			{
				return gcnew NeuralNetwork(*GetInstance()->GetNeuralNetwork().lock());
			}

			MatrixType BatchBackpropagation::Momentum::get()
			{
				return GetInstance()->GetMomentum();
			};

			void BatchBackpropagation::Momentum::set(MatrixType value)
			{
				GetInstance()->SetMomentum(value);
			};

			MatrixType BatchBackpropagation::LearnRate::get()
			{
				return GetInstance()->GetLearnRate();
			};

			void BatchBackpropagation::LearnRate::set(MatrixType value)
			{
				GetInstance()->SetLearnRate(value);
			};

			MatrixType BatchBackpropagation::L2Lambda::get()
			{
				return GetInstance()->GetL2Lambda();
			};

			void BatchBackpropagation::L2Lambda::set(MatrixType value)
			{
				GetInstance()->SetL2Lambda(value);
			};
		}
	}
}