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
		return NativeBackpropagation->Momentum;
	};

	void DistributedBatchBackpropagation::Momentum::set(MatrixType value)
	{
		NativeBackpropagation->Momentum = value;
	};

	MatrixType DistributedBatchBackpropagation::LearnRate::get()
	{
		return NativeBackpropagation->LearnRate;
	};

	void DistributedBatchBackpropagation::LearnRate::set(MatrixType value)
	{
		NativeBackpropagation->LearnRate = value;
	};

	MatrixType DistributedBatchBackpropagation::L2Lambda::get()
	{
		return NativeBackpropagation->L2Lambda;
	};

	void DistributedBatchBackpropagation::L2Lambda::set(MatrixType value)
	{
		NativeBackpropagation->L2Lambda = value;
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