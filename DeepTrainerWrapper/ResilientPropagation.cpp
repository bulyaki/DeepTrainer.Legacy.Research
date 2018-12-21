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

	MatrixType ResilientPropagation::UpdateDecrement::get()
	{
		return NativeResilientPropagation->GetUpdateDecrement();
	};

	void ResilientPropagation::UpdateDecrement::set(MatrixType value)
	{
		NativeResilientPropagation->SetUpdateDecrement(value);
	};

	MatrixType ResilientPropagation::UpdateIncrement::get()
	{
		return NativeResilientPropagation->GetUpdateIncrement();
	};

	void ResilientPropagation::UpdateIncrement::set(MatrixType value)
	{
		NativeResilientPropagation->SetUpdateIncrement(value);
	};

	MatrixType ResilientPropagation::UpdateMaximum::get()
	{
		return NativeResilientPropagation->GetUpdateMaximum();
	};

	void ResilientPropagation::UpdateMaximum::set(MatrixType value)
	{
		NativeResilientPropagation->SetUpdateMaximum(value);
	};

	MatrixType ResilientPropagation::UpdateMinimum::get()
	{
		return NativeResilientPropagation->GetUpdateMinimum();
	};

	void ResilientPropagation::UpdateMinimum::set(MatrixType value)
	{
		NativeResilientPropagation->SetUpdateMinimum(value);
	};

	NeuralNetwork^ ResilientPropagation::GetNeuralNetwork()
	{
		return gcnew NeuralNetwork(NativeResilientPropagation->GetNeuralNetwork());
	}

}
