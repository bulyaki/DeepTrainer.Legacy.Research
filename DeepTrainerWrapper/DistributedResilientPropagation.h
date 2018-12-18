//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../DeepTrainerLib/DistributedResilientPropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"

namespace DeepTrainer
{
	public ref class DistributedResilientPropagation : ITrainingAlgorithm
	{
	public:
		DistributedResilientPropagation(NeuralNetwork ^neuralNetwork);
		~DistributedResilientPropagation();
		!DistributedResilientPropagation();
		virtual double Learn();
		virtual unsigned long long GetConnections();
		property double UpdateIncrement { double get(); void set(double value); };
		property double UpdateDecrement { double get(); void set(double value); };
		property double UpdateMinimum { double get(); void set(double value); };
		property double UpdateMaximum { double get(); void set(double value); };
		uint GetHardwareThreadCount();
		virtual NeuralNetwork^ GetNeuralNetwork();
	private:
		CDistributedResilientPropagation* NativeBackpropagation;
	};
}
