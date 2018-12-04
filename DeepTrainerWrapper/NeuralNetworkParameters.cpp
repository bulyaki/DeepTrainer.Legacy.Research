//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "NeuralNetworkParameters.h"

namespace DeepTrainer
{

	NeuralNetworkParameters::NeuralNetworkParameters(System::String ^filename, List<unsigned int> ^layerCounts, List<ActivationType>^ activationFunctions)
	{
		std::vector<unsigned int> vecLayers;
		vecLayers.resize(layerCounts->Count);
		int index = 0;
		for each (double v in layerCounts)
		{
			vecLayers[index++] = v;
		}

		std::vector<EActivation> vecActivation;
		vecActivation.resize(activationFunctions->Count);
		index = 0;
		for each (ActivationType v in activationFunctions)
		{
			vecActivation[index++] = ConvertActivation(v);
		}

		msclr::interop::marshal_context context;

		NativeNeuralNetworkParameters = new CNeuralNetworkParameters(
			context.marshal_as<std::string>(filename), 
			vecLayers, 
			vecActivation);
	}

	NeuralNetworkParameters::!NeuralNetworkParameters()
	{
		delete NativeNeuralNetworkParameters;
	}

	NeuralNetworkParameters::~NeuralNetworkParameters()
	{
		this->!NeuralNetworkParameters();
	}

	shared_ptr<CNeuralNetworkParameters> NeuralNetworkParameters::GetNative()
	{ 
		return make_shared<CNeuralNetworkParameters>(*NativeNeuralNetworkParameters);
	}

	unsigned int NeuralNetworkParameters::GetDataDimensionCount(System::String ^filename)
	{
		msclr::interop::marshal_context context;
		return CNeuralNetworkParameters::GetCSVColumns(context.marshal_as<std::string>(filename));
	}

	Matrix^ NeuralNetworkParameters::LoadDatafile(System::String ^filename)
	{
		msclr::interop::marshal_context context;
		CMatrix &matrix = NativeNeuralNetworkParameters->LoadDatafile(context.marshal_as<std::string>(filename));
		return gcnew Matrix(matrix);
	}

	EActivation NeuralNetworkParameters::ConvertActivation(ActivationType activation)
	{
		switch (activation)
		{
		default:
		case ActivationType::Linear: return EActivation::Linear;
		case ActivationType::Input: return EActivation::Input;
		case ActivationType::Output: return EActivation::Output;
		case ActivationType::Sigmoid: return EActivation::Sigmoid;
		case ActivationType::HyperbolicTangent: EActivation::HyperbolicTangent;
		case ActivationType::ArcusTangent: return EActivation::ArcusTangent;
		case ActivationType::ReLU: return EActivation::ReLU;
		case ActivationType::PReLU: return EActivation::PReLU;
		case ActivationType::ELU: return EActivation::ELU;
		case ActivationType::SoftPlus: return EActivation::SoftPlus;
		}
	}

	void NeuralNetworkParameters::SetActivation(List<ActivationType>^ activationFunctions)
	{
		std::vector<EActivation> vecActivation;
		vecActivation.resize(activationFunctions->Count);
		int index = 0;
		for each (ActivationType v in activationFunctions)
		{
			vecActivation[index++] = ConvertActivation(v);
		}

		NativeNeuralNetworkParameters->SetActivation(vecActivation);
	}

	void NeuralNetworkParameters::UnLoadDatafile()
	{
		NativeNeuralNetworkParameters->UnLoadDatafile();
	}

	void NeuralNetworkParameters::SetInputCount(const unsigned int inputs)
	{
		NativeNeuralNetworkParameters->SetInputCount(inputs);
	}

	void NeuralNetworkParameters::SetOutputCount(const unsigned int outputs)
	{
		NativeNeuralNetworkParameters->SetOutputCount(outputs);
	}

	unsigned int NeuralNetworkParameters::GetInputCount()
	{
		return NativeNeuralNetworkParameters->GetInputCount();
	}

	unsigned int NeuralNetworkParameters::GetOutputCount()
	{
		return NativeNeuralNetworkParameters->GetOutputCount();
	}
}
