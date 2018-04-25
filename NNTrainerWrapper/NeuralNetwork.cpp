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

	Matrix^ NeuralNetwork::GetWeight(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->Weight[index]);
	}

	Matrix^ NeuralNetwork::GetWeightGradient(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->WeightGradient[index]);
	}

	Matrix^ NeuralNetwork::GetWeightUpdate(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->WeightUpdate[index]);
	}
	Matrix^ NeuralNetwork::GetBias(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->Bias[index]);
	}

	Matrix^ NeuralNetwork::GetBiasGradient(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->BiasGradient[index]);
	}

	Matrix^ NeuralNetwork::GetBiasUpdate(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->BiasUpdate[index]);
	}

	Matrix^ NeuralNetwork::GetPreviousWeightGradient(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->PreviousWeightGradient[index]);
	}

	Matrix^ NeuralNetwork::GetPreviousWeightUpdate(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->PreviousWeightUpdate[index]);
	}

	Matrix^ NeuralNetwork::GetMetaWeightGradient(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->MetaWeightGradient[index]);
	}

	Matrix^ NeuralNetwork::GetPreviousBiasGradient(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->PreviousBiasGradient[index]);
	}

	Matrix^ NeuralNetwork::GetPreviousBiasUpdate(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->PreviousBiasUpdate[index]);
	}

	Matrix^ NeuralNetwork::GetMetaBiasGradient(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->MetaBiasGradient[index]);
	}

	Matrix^ NeuralNetwork::GetNeuronInputs(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->NeuronInputs[index]);
	}

	Matrix^ NeuralNetwork::GetNeuronOutputs(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->NeuronOutputs[index]);
	}

	Matrix^ NeuralNetwork::GetError(unsigned int index)
	{
		return gcnew Matrix(NativeNeuralNetwork->Error[index]);
	}

	unsigned long NeuralNetwork::GetConnections()
	{
		return NativeNeuralNetwork->Connections;
	}

	Matrix ^NeuralNetwork::GetTargets(unsigned int output)
	{
		return gcnew Matrix(NativeNeuralNetwork->TargetData->GetRow(output));
	}

	Matrix ^NeuralNetwork::GetOutputs(unsigned int output)
	{
		return gcnew Matrix(NativeNeuralNetwork->OutputData->GetRow(output));
	}

}
