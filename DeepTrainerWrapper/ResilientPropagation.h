//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../DeepTrainerLib/ResilientPropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"

namespace DeepTrainer
{
	public ref class ResilientPropagation : ITrainingAlgorithm
	{
	public:
		ResilientPropagation(NeuralNetwork ^neuralNetwork);
		~ResilientPropagation();
		!ResilientPropagation();
		virtual double Learn();
		virtual unsigned long long GetConnections();
		property double UpdateIncrement { double get(); void set(double value); };
		property double UpdateDecrement { double get(); void set(double value); };
		property double UpdateMinimum { double get(); void set(double value); };
		property double UpdateMaximum { double get(); void set(double value); };
		virtual NeuralNetwork^ GetNeuralNetwork();
	private:
		CResilientPropagation* NativeResilientPropagation;
	};
}
