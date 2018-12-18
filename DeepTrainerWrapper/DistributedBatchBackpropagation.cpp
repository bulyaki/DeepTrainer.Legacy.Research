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

	double DistributedBatchBackpropagation::Momentum::get()
	{
		return NativeBackpropagation->Momentum;
	};

	void DistributedBatchBackpropagation::Momentum::set(double value)
	{
		NativeBackpropagation->Momentum = value;
	};

	double DistributedBatchBackpropagation::LearnRate::get()
	{
		return NativeBackpropagation->LearnRate;
	};

	void DistributedBatchBackpropagation::LearnRate::set(double value)
	{
		NativeBackpropagation->LearnRate = value;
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