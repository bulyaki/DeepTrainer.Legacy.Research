//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "BatchBackpropagation.h"

namespace NNTrainerLib
{
	BatchBackpropagation::BatchBackpropagation(NeuralNetwork ^neuralNetwork) :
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
}