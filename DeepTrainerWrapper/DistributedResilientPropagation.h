//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../DeepTrainerLib/DistributedResilientPropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"
#include "ManagedWrapper.h"

namespace DeepTrainer
{
	public ref class DistributedResilientPropagation : ManagedWrapper<CDistributedResilientPropagation>, IResilientPropagationAlgorithm
	{
	public:
		DistributedResilientPropagation(NeuralNetwork ^neuralNetwork);
		virtual double Learn();
		virtual unsigned long long GetConnections();
		virtual property MatrixType UpdateIncrement { MatrixType get(); void set(MatrixType value); };
		virtual property MatrixType UpdateDecrement { MatrixType get(); void set(MatrixType value); };
		virtual property MatrixType UpdateMinimum { MatrixType get(); void set(MatrixType value); };
		virtual property MatrixType UpdateMaximum { MatrixType get(); void set(MatrixType value); };
		uint GetHardwareThreadCount();
		virtual NeuralNetwork^ GetNeuralNetwork();
	};
}
