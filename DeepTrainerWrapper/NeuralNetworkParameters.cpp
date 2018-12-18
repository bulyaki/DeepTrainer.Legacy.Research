//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "NeuralNetworkParameters.h"
#include "../DeepTrainerLib/FileUtility.h"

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

	NeuralNetworkParameters::NeuralNetworkParameters(Matrix ^inputData, List<unsigned int> ^layerCounts, List<ActivationType>^ activationFunctions)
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

		NativeNeuralNetworkParameters = new CNeuralNetworkParameters(
			(CMatrix)*inputData->GetNative(),
			vecLayers,
			vecActivation);
	}

	template < class T, class U >
	Boolean NeuralNetworkParameters::IsInstance(U u) 
	{
		Boolean ret = true;
		try {
			T^ t = safe_cast<T>(u);
		}
		catch (InvalidCastException^ ic) {
			ret = false;
		}
		return ret;
	}

	template <class T, class U>
	Nullable<T> NeuralNetworkParameters::AsInstance(U u)
	{
		if (IsInstance<T>(u))
		{
			return Nullable<T>(safe_cast<T>(u));
		}
		else 
		{
			return Nullable<T>();
		}
	}

	NeuralNetworkParameters::NeuralNetworkParameters(System::Data::DataTable ^inputData, List<unsigned int> ^layerCounts, List<ActivationType>^ activationFunctions)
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

		CMatrix inputMatrix(inputData->Rows->Count, inputData->Columns->Count);
		String^ str = "";
		for (int i = 0; i <inputData->Rows->Count; ++i)
		{
			for (int j = 0; j < inputData->Columns->Count; ++j)
			{
				System::Object^ field = inputData->Rows[i]->ItemArray[j];
				str = "";
				try 
				{
					str = safe_cast<String ^>(field);
					Double value = 0.0;
					if (Double::TryParse(str, value))
					{
						inputMatrix.Set(i, j, value);
					}
				}
				catch (InvalidCastException^ ic) 
				{
					str = "";
				}

				if (String::IsNullOrEmpty(str))
				{
					if (IsInstance<Double>(field))
					{
						inputMatrix.Set(i, j, (::double_t)AsInstance<Double>(field).GetValueOrDefault());
					}
					else if (IsInstance<float>(field))
					{
						inputMatrix.Set(i, j, (::float_t)AsInstance<float>(field).GetValueOrDefault());
					}
					else if (IsInstance<int>(field))
					{
						inputMatrix.Set(i, j, (::float_t)(float)AsInstance<int>(field).GetValueOrDefault());
					}
					else
					{
						inputMatrix.Set(i, j, (::double_t)0);
					}
				}
			}
		}

		NativeNeuralNetworkParameters = new CNeuralNetworkParameters(
			inputMatrix,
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
		return FileUtility::GetCSVColumns(context.marshal_as<std::string>(filename));
	}

	Matrix^ NeuralNetworkParameters::LoadDatafile(System::String ^filename)
	{
		msclr::interop::marshal_context context;
		CMatrix &matrix = FileUtility::LoadDatafile(context.marshal_as<std::string>(filename));
		return gcnew Matrix(matrix);
	}

	EActivation NeuralNetworkParameters::ConvertActivation(ActivationType activation)
	{
		switch (activation)
		{
		default:
		case ActivationType::Linear: return EActivation::Linear;
		case ActivationType::Input: return EActivation::Input;
		case ActivationType::Sigmoid: return EActivation::Sigmoid;
		case ActivationType::HyperbolicTangent: return EActivation::HyperbolicTangent;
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

	MatrixType NeuralNetworkParameters::NormalizationLowerBound::get()
	{
		return NativeNeuralNetworkParameters->GetNormalizationLowerBound();
	}

	void NeuralNetworkParameters::NormalizationLowerBound::set(MatrixType value)
	{
		NativeNeuralNetworkParameters->SetNormalizationLowerBound(value);
	}

	MatrixType NeuralNetworkParameters::NormalizationUpperBound::get()
	{
		return NativeNeuralNetworkParameters->GetNormalizationUpperBound();
	}

	void NeuralNetworkParameters::NormalizationUpperBound::set(MatrixType value)
	{
		NativeNeuralNetworkParameters->SetNormalizationUpperBound(value);
	}

	unsigned int NeuralNetworkParameters::GetLayerCount()
	{
		return NativeNeuralNetworkParameters->NeuronCountCollection.size();
	}
}
