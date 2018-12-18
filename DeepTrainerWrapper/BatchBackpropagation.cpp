//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BatchBackpropagation.h"

namespace DeepTrainer
{
	BatchBackpropagation::BatchBackpropagation(NeuralNetwork ^neuralNetwork) :
		Backpropagation(neuralNetwork),
		NativeBatchBackpropagation(new CBatchBackpropagation(*neuralNetwork->GetNative()))
	{
	}

	double BatchBackpropagation::Learn(void)
	{
		return (double)NativeBatchBackpropagation->Learn();
	}

	BatchBackpropagation::!BatchBackpropagation()
	{
		delete NativeBatchBackpropagation;
	}

	BatchBackpropagation::~BatchBackpropagation()
	{
		this->!BatchBackpropagation();
	}

	unsigned long long BatchBackpropagation::GetConnections()
	{
		return NativeBatchBackpropagation->Connections;
	}

	unsigned int BatchBackpropagation::BatchSize::get()
	{
		return NativeBatchBackpropagation->BatchSize;
	};

	void BatchBackpropagation::BatchSize::set(unsigned int value)
	{
		NativeBatchBackpropagation->BatchSize = value;
	};

	NeuralNetwork^ BatchBackpropagation::GetNeuralNetwork()
	{
		return gcnew NeuralNetwork(NativeBatchBackpropagation->GetNeuralNetwork());
	}
}