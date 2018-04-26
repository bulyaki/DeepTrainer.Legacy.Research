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
