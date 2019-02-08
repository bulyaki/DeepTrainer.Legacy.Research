//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "DistributedResilientPropagation.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			DistributedResilientPropagation::DistributedResilientPropagation(NeuralNetwork ^neuralNetwork) :
				DisposableWrapper(new CDistributedResilientPropagation(*neuralNetwork->GetNative()))
			{
			}

			double DistributedResilientPropagation::Learn(void)
			{
				return (double)GetInstance()->Learn();
			}

			unsigned long long DistributedResilientPropagation::GetConnections()
			{
				return GetInstance()->GetConnections();
			}

			MatrixType DistributedResilientPropagation::UpdateDecrement::get()
			{
				return GetInstance()->GetUpdateDecrement();
			};

			void DistributedResilientPropagation::UpdateDecrement::set(MatrixType value)
			{
				GetInstance()->SetUpdateDecrement(value);
			};

			MatrixType DistributedResilientPropagation::UpdateIncrement::get()
			{
				return GetInstance()->GetUpdateIncrement();
			};

			void DistributedResilientPropagation::UpdateIncrement::set(MatrixType value)
			{
				GetInstance()->SetUpdateIncrement(value);
			};

			MatrixType DistributedResilientPropagation::UpdateMaximum::get()
			{
				return GetInstance()->GetUpdateMaximum();
			};

			void DistributedResilientPropagation::UpdateMaximum::set(MatrixType value)
			{
				GetInstance()->SetUpdateMaximum(value);
			};

			MatrixType DistributedResilientPropagation::UpdateMinimum::get()
			{
				return GetInstance()->GetUpdateMinimum();
			};

			void DistributedResilientPropagation::UpdateMinimum::set(MatrixType value)
			{
				GetInstance()->SetUpdateMinimum(value);
			};

			uint DistributedResilientPropagation::GetHardwareThreadCount()
			{
				return GetInstance()->GetHardwareThreadCount();
			}

			NeuralNetwork^ DistributedResilientPropagation::GetNeuralNetwork()
			{
				return gcnew NeuralNetwork(*GetInstance()->GetNeuralNetwork().lock());
			}
		}
	}
}
