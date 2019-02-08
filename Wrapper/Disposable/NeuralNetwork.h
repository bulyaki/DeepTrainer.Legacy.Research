//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <string>
#include <msclr\marshal_cppstd.h>
#include "Matrix.h"
#include "NeuralNetworkParameters.h"
#include "../../DeepTrainerLib/StaticGraph/NeuralNetwork.h"
#include "DisposableWrapper.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			public ref class NeuralNetwork : DisposableWrapper<CNeuralNetwork>
			{
			public:
				NeuralNetwork(NeuralNetworkParameters ^parameters);
				NeuralNetwork(const CNeuralNetwork& other);
				void Initialize();
				void Save(System::String ^filename);
				void Load(System::String ^filename);
				double GetError();
				shared_ptr<CNeuralNetwork> GetNative();
				property uint Layers { uint get(); };
				void SetWeight(unsigned int index, Matrix^ matrix);
				void SetBias(unsigned int index, Matrix^ matrix);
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
}
