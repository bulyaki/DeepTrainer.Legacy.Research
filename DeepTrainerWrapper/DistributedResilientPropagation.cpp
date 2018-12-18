//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "DistributedResilientPropagation.h"

namespace DeepTrainer
{
	DistributedResilientPropagation::DistributedResilientPropagation(NeuralNetwork ^neuralNetwork) :
		NativeBackpropagation(new CDistributedResilientPropagation(*neuralNetwork->GetNative()))
	{
	}

	double DistributedResilientPropagation::Learn(void)
	{
		return (double)NativeBackpropagation->Learn();
	}

	DistributedResilientPropagation::!DistributedResilientPropagation()
	{
		delete NativeBackpropagation;
	}

	DistributedResilientPropagation::~DistributedResilientPropagation()
	{
		this->!DistributedResilientPropagation();
	}

	unsigned long long DistributedResilientPropagation::GetConnections()
	{
		return NativeBackpropagation->Connections;
	}

	double DistributedResilientPropagation::UpdateDecrement::get()
	{
		return NativeBackpropagation->UpdateDecrement;
	};

	void DistributedResilientPropagation::UpdateDecrement::set(double value)
	{
		NativeBackpropagation->UpdateDecrement = value;
	};

	double DistributedResilientPropagation::UpdateIncrement::get()
	{
		return NativeBackpropagation->UpdateIncrement;
	};

	void DistributedResilientPropagation::UpdateIncrement::set(double value)
	{
		NativeBackpropagation->UpdateIncrement = value;
	};

	double DistributedResilientPropagation::UpdateMaximum::get()
	{
		return NativeBackpropagation->UpdateMaximum;
	};

	void DistributedResilientPropagation::UpdateMaximum::set(double value)
	{
		NativeBackpropagation->UpdateMaximum = value;
	};

	double DistributedResilientPropagation::UpdateMinimum::get()
	{
		return NativeBackpropagation->UpdateMinimum;
	};

	void DistributedResilientPropagation::UpdateMinimum::set(double value)
	{
		NativeBackpropagation->UpdateMinimum = value;
	};

	uint DistributedResilientPropagation::GetHardwareThreadCount()
	{
		return NativeBackpropagation->GetHardwareThreadCount();
	}

	NeuralNetwork^ DistributedResilientPropagation::GetNeuralNetwork()
	{
		return gcnew NeuralNetwork(NativeBackpropagation->GetNeuralNetwork());
	}
}