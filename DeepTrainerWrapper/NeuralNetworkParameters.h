//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once
#include <string>
#include <msclr\marshal_cppstd.h>
#include "../DeepTrainerLib/NeuralNetworkParameters.h"
#include "../DeepTrainerLib/ActivationFactory.h"
#include "Matrix.h"

using namespace System;
using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;

namespace DeepTrainer
{
	public enum class EActivation { Sigmoid, HyperbolicTangent, ArcusTangent, ReLU, PReLU, ELU, SoftPlus };

	public ref class NeuralNetworkParameters
	{
	private:
		CNeuralNetworkParameters *NativeNeuralNetworkParameters;
	public:

		NeuralNetworkParameters(System::String ^filename, List<unsigned int> ^layerCounts, EActivation activation);
		!NeuralNetworkParameters();
		~NeuralNetworkParameters();
		void UnLoadDatafile();
		void SetInputCount(const unsigned int inputs);
		void SetOutputCount(const unsigned int outputs);
		unsigned int GetInputCount();
		unsigned int GetOutputCount();
		ActivationFactory::EActivation ConvertActivation(EActivation activation);
		void SetActivation(EActivation activation);
		static unsigned int GetDataDimensionCount(System::String ^filename);
		shared_ptr<CNeuralNetworkParameters> GetNative();

	private:
		Matrix^ LoadDatafile(String ^filename);
	};
}
