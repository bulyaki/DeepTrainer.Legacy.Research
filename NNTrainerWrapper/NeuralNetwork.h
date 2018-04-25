//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once
#include <string>
#include <msclr\marshal_cppstd.h>
#include "Matrix.h"
#include "../NNTrainerLib/CNeuralNetwork.h"

using namespace System;
using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;

namespace NNTrainerLib
{
	public ref class NeuralNetwork
	{
	private:
		CNeuralNetwork *NativeNeuralNetwork;
	public:

		NeuralNetwork(List<unsigned int> ^parameters);
		!NeuralNetwork();
		~NeuralNetwork();
		void Initialize(Matrix ^loadedData);
		void Learn(void);
		void Test(void);
		void PropagateForward(void);
		void Save(String ^filename);
		void Load(String ^filename);
		double GetError();
		shared_ptr<CNeuralNetwork> GetNative();
		unsigned long GetConnections();
		Matrix^ GetWeight(unsigned int index);
		Matrix^ GetWeightGradient(unsigned int index);
		Matrix^ GetWeightUpdate(unsigned int index);
		Matrix^ GetBias(unsigned int index);
		Matrix^ GetBiasGradient(unsigned int index);
		Matrix^ GetBiasUpdate(unsigned int index);
		Matrix^ GetPreviousWeightGradient(unsigned int index);
		Matrix^ GetPreviousWeightUpdate(unsigned int index);
		Matrix^ GetMetaWeightGradient(unsigned int index);
		Matrix^ GetPreviousBiasGradient(unsigned int index);
		Matrix^ GetPreviousBiasUpdate(unsigned int index);
		Matrix^ GetMetaBiasGradient(unsigned int index);
		Matrix^ GetNeuronInputs(unsigned int index);
		Matrix^ GetNeuronOutputs(unsigned int index);
		Matrix^ GetError(unsigned int index);
		Matrix^ NeuralNetwork::GetTargets(unsigned int outputs);
		Matrix^ NeuralNetwork::GetOutputs(unsigned int outputs);
	};
}
