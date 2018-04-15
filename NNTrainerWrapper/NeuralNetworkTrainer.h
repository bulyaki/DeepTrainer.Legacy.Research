//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once
#include <string>
#include <msclr\marshal_cppstd.h>
#include "../NNTrainerLib/CNeuralNetworkTrainer.h"
#include "Matrix.h"
#include "NeuralNetwork.h"

using namespace System;
using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;

namespace NNTrainerLib
{
	public ref class NeuralNetworkTrainer
	{
	private:
		CNeuralNetworkTrainer *NativeNeuralNetworkTrainer;
	public:

		NeuralNetworkTrainer(NeuralNetwork ^neuralNetwork);
		!NeuralNetworkTrainer();
		~NeuralNetworkTrainer();
		Matrix^ LoadDatafile(String ^filename);
		void UnLoadDatafile();
		void CreateNetwork(List<unsigned int> ^parameters);
		void SetInputs(const unsigned int inputs);
		void SetOutputs(const unsigned int outputs);
	};
}
