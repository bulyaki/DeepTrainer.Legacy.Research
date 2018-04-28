//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BatchBackpropagation.h"

namespace NNTrainerLib
{
	BatchBackpropagation::BatchBackpropagation(NeuralNetwork ^neuralNetwork) :
		Backpropagation(neuralNetwork),
		NativBatchBackpropagation(new CBatchBackpropagation(*neuralNetwork->GetNative()))
	{
	}

	double BatchBackpropagation::Learn(void)
	{
		return (double)NativBatchBackpropagation->Learn();
	}

	BatchBackpropagation::!BatchBackpropagation()
	{
		delete NativBatchBackpropagation;
	}

	BatchBackpropagation::~BatchBackpropagation()
	{
		this->!BatchBackpropagation();
	}

	unsigned long BatchBackpropagation::GetConnections()
	{
		return NativBatchBackpropagation->Connections;
	}

	unsigned int BatchBackpropagation::BatchSize::get()
	{
		return NativBatchBackpropagation->BatchSize;
	};

	void BatchBackpropagation::BatchSize::set(unsigned int value)
	{
		NativBatchBackpropagation->BatchSize = value;
	};
}