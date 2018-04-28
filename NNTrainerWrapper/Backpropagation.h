//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../NNTrainerLib/Backpropagation.h"
#include "NeuralNetwork.h"

namespace NNTrainerLib
{
	public ref class Backpropagation
	{
	public:
		Backpropagation(NeuralNetwork ^neuralNetwork);
		~Backpropagation();
		!Backpropagation();
		virtual double Learn();
		unsigned long GetConnections();
		property double Momentum { double get(); void set(double value); };
		property double LearnRate{ double get(); void set(double value); };
	private:
		CBackpropagation* NativeBackpropagation;
	};
}
