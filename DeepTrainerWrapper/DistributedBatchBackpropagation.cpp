//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "DistributedBatchBackpropagation.h"

namespace DeepTrainer
{
	DistributedBatchBackpropagation::DistributedBatchBackpropagation(NeuralNetwork ^neuralNetwork) :
		NativeBackpropagation(new CDistributedBatchBackpropagation(*neuralNetwork->GetNative()))
	{
	}

	double DistributedBatchBackpropagation::Learn(void)
	{
		return (double)NativeBackpropagation->Learn();
	}

	DistributedBatchBackpropagation::!DistributedBatchBackpropagation()
	{
		delete NativeBackpropagation;
	}

	DistributedBatchBackpropagation::~DistributedBatchBackpropagation()
	{
		this->!DistributedBatchBackpropagation();
	}

	unsigned long long DistributedBatchBackpropagation::GetConnections()
	{
		return NativeBackpropagation->Connections;
	}

	MatrixType DistributedBatchBackpropagation::Momentum::get()
	{
		return NativeBackpropagation->GetMomentum();
	};

	void DistributedBatchBackpropagation::Momentum::set(MatrixType value)
	{
		NativeBackpropagation->SetMomentum(value);
	};

	MatrixType DistributedBatchBackpropagation::LearnRate::get()
	{
		return NativeBackpropagation->GetLearnRate();
	};

	void DistributedBatchBackpropagation::LearnRate::set(MatrixType value)
	{
		NativeBackpropagation->SetLearnRate(value);
	};

	MatrixType DistributedBatchBackpropagation::L2Lambda::get()
	{
		return NativeBackpropagation->GetL2Lambda();
	};

	void DistributedBatchBackpropagation::L2Lambda::set(MatrixType value)
	{
		NativeBackpropagation->SetL2Lambda(value);
	};

	uint DistributedBatchBackpropagation::GetHardwareThreadCount()
	{
		return NativeBackpropagation->GetHardwareThreadCount();
	}

	NeuralNetwork^ DistributedBatchBackpropagation::GetNeuralNetwork()
	{
		return gcnew NeuralNetwork(NativeBackpropagation->GetNeuralNetwork());
	}
}