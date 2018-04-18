#pragma once

#include "NeuralNetwork.h"

namespace NNTrainerLib
{
	NeuralNetwork::NeuralNetwork(List<unsigned int> ^parameters)
	{
		std::vector<unsigned int> vec(parameters->Count);
		vec.resize(parameters->Count);
		int index = 0;
		for each (double v in parameters)
		{
			vec[index++] = v;
		}
		NativeNeuralNetwork = new CNeuralNetwork(vec);
	}

	NeuralNetwork::!NeuralNetwork()
	{ 
		delete NativeNeuralNetwork; 
	}

	NeuralNetwork::~NeuralNetwork() 
	{ 
		this->!NeuralNetwork(); 
	}

	void NeuralNetwork::Learn(void) 
	{ 
		NativeNeuralNetwork->Learn(); 
	}

	void NeuralNetwork::Test(void) 
	{ 
		NativeNeuralNetwork->Test(); 
	}

	void NeuralNetwork::PropagateForward(void) 
	{ 
		NativeNeuralNetwork->PropagateForward(); 
	}

	shared_ptr<CNeuralNetwork> NeuralNetwork::GetNative()
	{
		return make_shared<CNeuralNetwork> (*NativeNeuralNetwork);
	}

	void NeuralNetwork::Save(String ^filename)
	{
		msclr::interop::marshal_context context;
		NativeNeuralNetwork->Load(context.marshal_as<std::string>(filename));
	}

	void NeuralNetwork::Load(String ^filename)
	{
		msclr::interop::marshal_context context;
		NativeNeuralNetwork->Save(context.marshal_as<std::string>(filename));
	}

	void NeuralNetwork::Initialize(Matrix ^loadedData)
	{
		NativeNeuralNetwork->Initialize(*loadedData->GetNative());
	}

	double NeuralNetwork::GetError()
	{
		return (double)NativeNeuralNetwork->MeanSquareError;
	}
}
