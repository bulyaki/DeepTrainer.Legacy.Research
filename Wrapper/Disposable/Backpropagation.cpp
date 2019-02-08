//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "Backpropagation.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			Backpropagation::Backpropagation(NeuralNetwork ^neuralNetwork)
				: DisposableWrapper(new CBackpropagation(*neuralNetwork->GetNative()))
			{
			}

			double Backpropagation::Learn(void)
			{
				return (double)GetInstance()->Learn();
			}

			unsigned long long Backpropagation::GetConnections()
			{
				return GetInstance()->GetConnections();
			}

			MatrixType Backpropagation::Momentum::get()
			{
				return GetInstance()->GetMomentum();
			};

			void Backpropagation::Momentum::set(MatrixType value)
			{
				GetInstance()->SetMomentum(value);
			};

			MatrixType Backpropagation::LearnRate::get()
			{
				return GetInstance()->GetLearnRate();
			};

			void Backpropagation::LearnRate::set(MatrixType value)
			{
				GetInstance()->SetLearnRate(value);
			};

			MatrixType Backpropagation::L2Lambda::get()
			{
				return GetInstance()->GetL2Lambda();
			};

			void Backpropagation::L2Lambda::set(MatrixType value)
			{
				GetInstance()->SetL2Lambda(value);
			};

			NeuralNetwork^ Backpropagation::GetNeuralNetwork()
			{
				return gcnew NeuralNetwork(*GetInstance()->GetNeuralNetwork().lock());
			}
		}
	}
}
