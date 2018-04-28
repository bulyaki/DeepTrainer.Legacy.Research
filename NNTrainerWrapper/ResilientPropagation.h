//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../NNTrainerLib/ResilientPropagation.h"
#include "NeuralNetwork.h"

namespace NNTrainerLib
{
	public ref class ResilientPropagation
	{
	public:
		ResilientPropagation(NeuralNetwork ^neuralNetwork);
		~ResilientPropagation();
		!ResilientPropagation();
		virtual double Learn();
		unsigned long GetConnections();
		property double RPropUpdateIncrement { double get(); void set(double value); };
		property double RPropUpdateDecrement { double get(); void set(double value); };
		property double RPropMinUpdate { double get(); void set(double value); };
		property double RPropMaxUpdate { double get(); void set(double value); };

	private:
		CResilientPropagation* NativeResilientPropagation;
	};
}
