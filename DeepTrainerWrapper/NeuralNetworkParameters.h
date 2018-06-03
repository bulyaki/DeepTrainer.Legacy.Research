//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once
#include <string>
#include <msclr\marshal_cppstd.h>
#include "../DeepTrainerLib/NeuralNetworkParameters.h"
#include "Matrix.h"

using namespace System;
using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;

namespace DeepTrainer
{
	public ref class NeuralNetworkParameters
	{
	private:
		CNeuralNetworkParameters *NativeNeuralNetworkParameters;
	public:

		NeuralNetworkParameters(System::String ^filename, List<unsigned int> ^layerCounts);
		!NeuralNetworkParameters();
		~NeuralNetworkParameters();
		void UnLoadDatafile();
		void SetInputs(const unsigned int inputs);
		void SetOutputs(const unsigned int outputs);
		unsigned int GetInputs();
		unsigned int GetOutputs();
		static unsigned int GetDataDimensionCount(System::String ^filename);
		shared_ptr<CNeuralNetworkParameters> GetNative();

	private:
		Matrix^ LoadDatafile(String ^filename);
	};
}
