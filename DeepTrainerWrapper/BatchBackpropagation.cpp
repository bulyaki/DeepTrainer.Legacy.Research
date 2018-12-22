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
		return (double)NativeBatchBackpropagation.GetInstance()->Learn();
	}

	unsigned long long BatchBackpropagation::GetConnections()
	{
		return NativeBatchBackpropagation.GetInstance()->GetConnections();
	}

	unsigned int BatchBackpropagation::BatchSize::get()
	{
		return NativeBatchBackpropagation.GetInstance()->BatchSize;
	};

	void BatchBackpropagation::BatchSize::set(unsigned int value)
	{
		NativeBatchBackpropagation.GetInstance()->BatchSize = value;
	};

	NeuralNetwork^ BatchBackpropagation::GetNeuralNetwork()
	{
		return gcnew NeuralNetwork(NativeBatchBackpropagation.GetInstance()->GetNeuralNetwork());
	}
}