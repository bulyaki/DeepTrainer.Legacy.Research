//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "Backpropagation.h"

namespace DeepTrainer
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

	unsigned long long Backpropagation::GetConnections()
	{
		return NativeBackpropagation->Connections;
	}

	double Backpropagation::Momentum::get()
	{
		return NativeBackpropagation->Momentum;
	};

	void Backpropagation::Momentum::set(double value)
	{
		NativeBackpropagation->Momentum = value;
	};

	double Backpropagation::LearnRate::get()
	{
		return NativeBackpropagation->LearnRate;
	};

	void Backpropagation::LearnRate::set(double value)
	{
		NativeBackpropagation->LearnRate = value;
	};

	NeuralNetwork^ Backpropagation::GetNeuralNetwork()
	{
		return gcnew NeuralNetwork(NativeBackpropagation->GetNeuralNetwork());
	}
}