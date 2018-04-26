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
	private:
		CResilientPropagation* NativeResilientPropagation;
	};
}
