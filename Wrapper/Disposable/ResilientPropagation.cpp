//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagation.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			ResilientPropagation::ResilientPropagation(NeuralNetwork ^neuralNetwork) :
				DisposableWrapper<CResilientPropagation>(new CResilientPropagation(*neuralNetwork->GetNative()))
			{
			}

			double ResilientPropagation::Learn(void)
			{
				return (double)GetInstance()->Learn();
			}

			unsigned long long ResilientPropagation::GetConnections()
			{
				return GetInstance()->GetConnections();
			}

			MatrixType ResilientPropagation::UpdateDecrement::get()
			{
				return GetInstance()->GetUpdateDecrement();
			};

			void ResilientPropagation::UpdateDecrement::set(MatrixType value)
			{
				GetInstance()->SetUpdateDecrement(value);
			};

			MatrixType ResilientPropagation::UpdateIncrement::get()
			{
				return GetInstance()->GetUpdateIncrement();
			};

			void ResilientPropagation::UpdateIncrement::set(MatrixType value)
			{
				GetInstance()->SetUpdateIncrement(value);
			};

			MatrixType ResilientPropagation::UpdateMaximum::get()
			{
				return GetInstance()->GetUpdateMaximum();
			};

			void ResilientPropagation::UpdateMaximum::set(MatrixType value)
			{
				GetInstance()->SetUpdateMaximum(value);
			};

			MatrixType ResilientPropagation::UpdateMinimum::get()
			{
				return GetInstance()->GetUpdateMinimum();
			};

			void ResilientPropagation::UpdateMinimum::set(MatrixType value)
			{
				GetInstance()->SetUpdateMinimum(value);
			};

			NeuralNetwork^ ResilientPropagation::GetNeuralNetwork()
			{
				return gcnew NeuralNetwork(*GetInstance()->GetNeuralNetwork().lock());
			}
		}
	}
}
