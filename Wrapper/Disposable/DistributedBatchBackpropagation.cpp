//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "DistributedBatchBackpropagation.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			DistributedBatchBackpropagation::DistributedBatchBackpropagation(NeuralNetwork ^neuralNetwork) :
				DisposableWrapper(new CDistributedBatchBackpropagation(*neuralNetwork->GetNative()))
			{
			}

			double DistributedBatchBackpropagation::Learn(void)
			{
				return (double)GetInstance()->Learn();
			}

			unsigned long long DistributedBatchBackpropagation::GetConnections()
			{
				return GetInstance()->GetConnections();
			}

			MatrixType DistributedBatchBackpropagation::Momentum::get()
			{
				return GetInstance()->GetMomentum();
			};

			void DistributedBatchBackpropagation::Momentum::set(MatrixType value)
			{
				GetInstance()->SetMomentum(value);
			};

			MatrixType DistributedBatchBackpropagation::LearnRate::get()
			{
				return GetInstance()->GetLearnRate();
			};

			void DistributedBatchBackpropagation::LearnRate::set(MatrixType value)
			{
				GetInstance()->SetLearnRate(value);
			};

			MatrixType DistributedBatchBackpropagation::L2Lambda::get()
			{
				return GetInstance()->GetL2Lambda();
			};

			void DistributedBatchBackpropagation::L2Lambda::set(MatrixType value)
			{
				GetInstance()->SetL2Lambda(value);
			};

			uint DistributedBatchBackpropagation::GetHardwareThreadCount()
			{
				return GetInstance()->GetHardwareThreadCount();
			}

			NeuralNetwork^ DistributedBatchBackpropagation::GetNeuralNetwork()
			{
				return gcnew NeuralNetwork(*GetInstance()->GetNeuralNetwork().lock());
			}
		}
	}
}