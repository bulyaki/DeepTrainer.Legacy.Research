//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagation.h"

namespace DeepTrainer
{
	ResilientPropagation::ResilientPropagation(NeuralNetwork ^neuralNetwork) :
		NativeResilientPropagation(new CResilientPropagation(*neuralNetwork->GetNative()))
	{
	}

	double ResilientPropagation::Learn(void)
	{
		return (double)NativeResilientPropagation->Learn();
	}

	ResilientPropagation::!ResilientPropagation()
	{
		delete NativeResilientPropagation;
	}

	ResilientPropagation::~ResilientPropagation()
	{
		this->!ResilientPropagation();
	}

	unsigned long long ResilientPropagation::GetConnections()
	{
		return NativeResilientPropagation->Connections;
	}

	double ResilientPropagation::UpdateDecrement::get()
	{
		return NativeResilientPropagation->UpdateDecrement;
	};

	void ResilientPropagation::UpdateDecrement::set(double value)
	{
		NativeResilientPropagation->UpdateDecrement = value;
	};

	double ResilientPropagation::UpdateIncrement::get()
	{
		return NativeResilientPropagation->UpdateIncrement;
	};

	void ResilientPropagation::UpdateIncrement::set(double value)
	{
		NativeResilientPropagation->UpdateIncrement = value;
	};

	double ResilientPropagation::UpdateMaximum::get()
	{
		return NativeResilientPropagation->UpdateMaximum;
	};

	void ResilientPropagation::UpdateMaximum::set(double value)
	{
		NativeResilientPropagation->UpdateMaximum = value;
	};

	double ResilientPropagation::UpdateMinimum::get()
	{
		return NativeResilientPropagation->UpdateMinimum;
	};

	void ResilientPropagation::UpdateMinimum::set(double value)
	{
		NativeResilientPropagation->UpdateMinimum = value;
	};

	NeuralNetwork^ ResilientPropagation::GetNeuralNetwork()
	{
		return gcnew NeuralNetwork(NativeResilientPropagation->GetNeuralNetwork());
	}

}
