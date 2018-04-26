//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagation.h"

namespace NNTrainerLib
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

	unsigned long ResilientPropagation::GetConnections()
	{
		return NativeResilientPropagation->Connections;
	}
}
