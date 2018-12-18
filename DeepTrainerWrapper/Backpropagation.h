//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../DeepTrainerLib/Backpropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"

namespace DeepTrainer
{
	public ref class Backpropagation : ITrainingAlgorithm
	{
	public:
		Backpropagation(NeuralNetwork ^neuralNetwork);
		~Backpropagation();
		!Backpropagation();
		virtual double Learn();
		virtual unsigned long long GetConnections();
		property double Momentum { double get(); void set(double value); };
		property double LearnRate{ double get(); void set(double value); };
		virtual NeuralNetwork^ GetNeuralNetwork();
	private:
		CBackpropagation* NativeBackpropagation;
	};
}
