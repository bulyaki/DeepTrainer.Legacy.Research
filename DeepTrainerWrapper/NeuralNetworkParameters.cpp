//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "NeuralNetworkParameters.h"

namespace DeepTrainer
{
	NeuralNetworkParameters::NeuralNetworkParameters(System::String ^filename, List<unsigned int> ^layerCounts)
	{
		std::vector<unsigned int> vec;
		vec.resize(layerCounts->Count);
		int index = 0;
		for each (double v in layerCounts)
		{
			vec[index++] = v;
		}
		msclr::interop::marshal_context context;

		NativeNeuralNetworkParameters = new CNeuralNetworkParameters(context.marshal_as<std::string>(filename), vec);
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
