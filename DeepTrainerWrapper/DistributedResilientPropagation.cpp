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

	MatrixType DistributedResilientPropagation::UpdateDecrement::get()
	{
		return NativeBackpropagation->GetUpdateDecrement();
	};

	void DistributedResilientPropagation::UpdateDecrement::set(MatrixType value)
	{
		NativeBackpropagation->SetUpdateDecrement(value);
	};

	MatrixType DistributedResilientPropagation::UpdateIncrement::get()
	{
		return NativeBackpropagation->GetUpdateIncrement();
	};

	void DistributedResilientPropagation::UpdateIncrement::set(MatrixType value)
	{
		NativeBackpropagation->SetUpdateIncrement(value);
	};

	MatrixType DistributedResilientPropagation::UpdateMaximum::get()
	{
		return NativeBackpropagation->GetUpdateMaximum();
	};

	void DistributedResilientPropagation::UpdateMaximum::set(MatrixType value)
	{
		NativeBackpropagation->SetUpdateMaximum(value);
	};

	MatrixType DistributedResilientPropagation::UpdateMinimum::get()
	{
		return NativeBackpropagation->GetUpdateMinimum();
	};

	void DistributedResilientPropagation::UpdateMinimum::set(MatrixType value)
	{
		NativeBackpropagation->SetUpdateMinimum(value);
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