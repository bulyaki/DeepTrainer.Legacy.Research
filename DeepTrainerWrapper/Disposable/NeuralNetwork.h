//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <string>
#include <msclr\marshal_cppstd.h>
#include "Matrix.h"
#include "NeuralNetworkParameters.h"
#include "../../DeepTrainerLib/NeuralNetwork.h"
#include "ManagedWrapper.h"


namespace DeepTrainer
{
	namespace Disposable
	{
		using namespace System;
		using namespace System::Runtime::InteropServices;
		using namespace System::Collections::Generic;

		public ref class NeuralNetwork : DisposableWrapper<CNeuralNetwork>
		{
		public:
			NeuralNetwork(NeuralNetworkParameters ^parameters);
			NeuralNetwork(const CNeuralNetwork& other);
			//!NeuralNetwork();
			void Initialize();
			void Save(String ^filename);
			void Load(String ^filename);
			double GetError();
			shared_ptr<CNeuralNetwork> GetNative();
			property uint Layers { uint get(); };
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
			Matrix^ NeuralNetwork::GetInputs(unsigned int input);
			Matrix^ NeuralNetwork::GetTargets(unsigned int output);
			Matrix^ NeuralNetwork::GetOutputs(unsigned int output);
		};
	}
}
