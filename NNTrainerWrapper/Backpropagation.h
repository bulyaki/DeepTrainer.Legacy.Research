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
	private:
		CBackpropagation* NativeBackpropagation;
	};
}
