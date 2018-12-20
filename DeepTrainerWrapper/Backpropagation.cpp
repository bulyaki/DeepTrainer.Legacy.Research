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

	MatrixType Backpropagation::Momentum::get()
	{
		return NativeBackpropagation->Momentum;
	};

	void Backpropagation::Momentum::set(MatrixType value)
	{
		NativeBackpropagation->Momentum = value;
	};

	MatrixType Backpropagation::LearnRate::get()
	{
		return NativeBackpropagation->LearnRate;
	};

	void Backpropagation::LearnRate::set(MatrixType value)
	{
		NativeBackpropagation->LearnRate = value;
	};

	MatrixType Backpropagation::L2Lambda::get()
	{
		return NativeBackpropagation->L2Lambda;
	};

	void Backpropagation::L2Lambda::set(MatrixType value)
	{
		NativeBackpropagation->L2Lambda = value;
	};

	NeuralNetwork^ Backpropagation::GetNeuralNetwork()
	{
		return gcnew NeuralNetwork(NativeBackpropagation->GetNeuralNetwork());
	}
}