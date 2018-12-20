//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../DeepTrainerLib/Backpropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"

namespace DeepTrainer
{
	public ref class Backpropagation : IBackpropagationAlgorithm
	{
	public:
		Backpropagation(NeuralNetwork ^neuralNetwork);
		~Backpropagation();
		!Backpropagation();
		virtual double Learn();
		virtual unsigned long long GetConnections();
		virtual property MatrixType Momentum { MatrixType get(); void set(MatrixType value); };
		virtual property MatrixType LearnRate{ MatrixType get(); void set(MatrixType value); };
		virtual property MatrixType L2Lambda { MatrixType get(); void set(MatrixType value); };
		virtual NeuralNetwork^ GetNeuralNetwork();
	private:
		CBackpropagation* NativeBackpropagation;
	};
}
