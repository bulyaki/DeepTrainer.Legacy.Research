#pragma once

#include "NeuralNetworkTrainer.h"

namespace NNTrainerLib
{
	NeuralNetworkTrainer::NeuralNetworkTrainer(NeuralNetwork ^neuralNetwork)
	{
		NativeNeuralNetworkTrainer = new CNeuralNetworkTrainer(*neuralNetwork->GetNative());
	}

	NeuralNetworkTrainer::!NeuralNetworkTrainer()
	{
		delete NativeNeuralNetworkTrainer;
	}

	NeuralNetworkTrainer::~NeuralNetworkTrainer()
	{
		this->!NeuralNetworkTrainer();
	}

	Matrix^ NeuralNetworkTrainer::LoadDatafile(System::String ^filename)
	{
		msclr::interop::marshal_context context;
		CMatrix matrix = NativeNeuralNetworkTrainer->LoadDatafile(context.marshal_as<std::string>(filename));
		return gcnew Matrix(matrix);
	}

	void NeuralNetworkTrainer::UnLoadDatafile()
	{
		NativeNeuralNetworkTrainer->UnLoadDatafile();
	}

	void NeuralNetworkTrainer::CreateNetwork(List<unsigned int> ^parameters)
	{
		vector<unsigned int> vec(parameters->Count);
		vec.reserve(parameters->Count);
		int index = 0;
		for each (double v in parameters)
		{
			vec[index++] = v;
		}
		NativeNeuralNetworkTrainer->CreateNetwork(vec);
	}

	void NeuralNetworkTrainer::SetInputs(const unsigned int inputs)
	{
		NativeNeuralNetworkTrainer->SetInputs(inputs);
	}

	void NeuralNetworkTrainer::SetOutputs(const unsigned int outputs)
	{
		NativeNeuralNetworkTrainer->SetOutputs(outputs);
	}
}
