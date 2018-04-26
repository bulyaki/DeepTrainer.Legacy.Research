//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "Backpropagation.h"

namespace NNTrainerLib
{
	Backpropagation::Backpropagation(NeuralNetwork ^neuralNetwork) :
		NativeBackpropagation(new CBackpropagation(*neuralNetwork->GetNative()))
	{
	}

	double Backpropagation::Learn(void)
	{
		return (double)NativeBackpropagation->Learn();
	}

	Backpropagation::!Backpropagation()
	{
		delete NativeBackpropagation;
	}

	Backpropagation::~Backpropagation()
	{
		this->!Backpropagation();
	}

	unsigned long Backpropagation::GetConnections()
	{
		return NativeBackpropagation->Connections;
	}
}