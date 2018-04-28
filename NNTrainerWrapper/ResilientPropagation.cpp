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

	double ResilientPropagation::RPropUpdateDecrement::get()
	{
		return NativeResilientPropagation->RPropUpdateDecrement;
	};

	void ResilientPropagation::RPropUpdateDecrement::set(double value)
	{
		NativeResilientPropagation->RPropUpdateDecrement = value;
	};

	double ResilientPropagation::RPropUpdateIncrement::get()
	{
		return NativeResilientPropagation->RPropUpdateIncrement;
	};

	void ResilientPropagation::RPropUpdateIncrement::set(double value)
	{
		NativeResilientPropagation->RPropUpdateIncrement = value;
	};

	double ResilientPropagation::RPropMaxUpdate::get()
	{
		return NativeResilientPropagation->RPropMaxUpdate;
	};

	void ResilientPropagation::RPropMaxUpdate::set(double value)
	{
		NativeResilientPropagation->RPropMaxUpdate = value;
	};

	double ResilientPropagation::RPropMinUpdate::get()
	{
		return NativeResilientPropagation->RPropMinUpdate;
	};

	void ResilientPropagation::RPropMinUpdate::set(double value)
	{
		NativeResilientPropagation->RPropMinUpdate = value;
	};
}
