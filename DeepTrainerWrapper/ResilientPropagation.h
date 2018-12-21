//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../DeepTrainerLib/ResilientPropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"

namespace DeepTrainer
{
	public ref class ResilientPropagation : IResilientPropagationAlgorithm
	{
	public:
		ResilientPropagation(NeuralNetwork ^neuralNetwork);
		~ResilientPropagation();
		!ResilientPropagation();
		virtual double Learn();
		virtual unsigned long long GetConnections();
		virtual property MatrixType UpdateIncrement { MatrixType get(); void set(MatrixType value); };
		virtual property MatrixType UpdateDecrement { MatrixType get(); void set(MatrixType value); };
		virtual property MatrixType UpdateMinimum   { MatrixType get(); void set(MatrixType value); };
		virtual property MatrixType UpdateMaximum   { MatrixType get(); void set(MatrixType value); };
		virtual NeuralNetwork^ GetNeuralNetwork();
	private:
		CResilientPropagation* NativeResilientPropagation;
	};
}
