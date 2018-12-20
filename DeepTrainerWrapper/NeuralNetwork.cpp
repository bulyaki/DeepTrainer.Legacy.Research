//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "NeuralNetwork.h"

namespace DeepTrainer
{
	NeuralNetwork::NeuralNetwork(NeuralNetworkParameters ^parameters)
	{
		NativeNeuralNetwork = new CNeuralNetwork(*parameters->GetNative());
	}

	NeuralNetwork::NeuralNetwork(const CNeuralNetwork& other)
	{
		NativeNeuralNetwork = new CNeuralNetwork(other);
	}

	NeuralNetwork::!NeuralNetwork()
	{ 
		delete NativeNeuralNetwork; 
	}

	NeuralNetwork::~NeuralNetwork() 
	{ 
		this->!NeuralNetwork(); 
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
		NativeNeuralNetwork->Load(context.marshal_as<std::string>(filename));
	}

	void NeuralNetwork::Initialize()
	{
		NativeNeuralNetwork->Initialize();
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

	Matrix ^NeuralNetwork::GetTargets(unsigned int output)
	{
		return gcnew Matrix(NativeNeuralNetwork->TargetData->GetRow(output));
	}

	Matrix ^NeuralNetwork::GetOutputs(unsigned int output)
	{
		return gcnew Matrix(NativeNeuralNetwork->OutputData->GetRow(output));
	}

	Matrix ^NeuralNetwork::GetInputs(unsigned int input)
	{
		return gcnew Matrix(NativeNeuralNetwork->InputData->GetRow(input));
	}
	
	uint NeuralNetwork::Layers::get()
	{
		return NativeNeuralNetwork->LayerCount;
	}
}
