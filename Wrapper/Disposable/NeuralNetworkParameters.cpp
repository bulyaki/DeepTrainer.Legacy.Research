//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <vector>
#include "NeuralNetworkParameters.h"
#include "../../DeepTrainerLib/StaticGraph/FileUtility.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			NeuralNetworkParameters::NeuralNetworkParameters(System::String ^filename, System::Collections::Generic::List<unsigned int> ^layerCounts, System::Collections::Generic::List<ActivationType>^ activationFunctions)
				: DisposableWrapper<CNeuralNetworkParameters>(nullptr)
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
				m_Instance = new CNeuralNetworkParameters(context.marshal_as<std::string>(filename), vecLayers, vecActivation);
			}

			NeuralNetworkParameters::NeuralNetworkParameters(Matrix ^inputData, System::Collections::Generic::List<unsigned int> ^layerCounts, System::Collections::Generic::List<ActivationType>^ activationFunctions)
				: DisposableWrapper<CNeuralNetworkParameters>(nullptr)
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

				m_Instance = new CNeuralNetworkParameters(
					(CMatrix)*inputData->GetNative(),
					vecLayers,
					vecActivation);
			}

			template < class T, class U >
			System::Boolean NeuralNetworkParameters::IsInstance(U u)
			{
				System::Boolean ret = true;
				try {
					T^ t = safe_cast<T>(u);
				}
				catch (System::InvalidCastException^ ic) {
					ret = false;
				}
				return ret;
			}

			template <class T, class U>
			System::Nullable<T> NeuralNetworkParameters::AsInstance(U u)
			{
				if (IsInstance<T>(u))
				{
					return System::Nullable<T>(safe_cast<T>(u));
				}
				else
				{
					return System::Nullable<T>();
				}
			}

			NeuralNetworkParameters::NeuralNetworkParameters(System::Data::DataTable ^inputData, System::Collections::Generic::List<unsigned int> ^layerCounts, System::Collections::Generic::List<ActivationType>^ activationFunctions)
				: DisposableWrapper<CNeuralNetworkParameters>(nullptr)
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
				System::String^ str = "";
				for (int i = 0; i < inputData->Rows->Count; ++i)
				{
					for (int j = 0; j < inputData->Columns->Count; ++j)
					{
						System::Object^ field = inputData->Rows[i]->ItemArray[j];
						str = "";
						try
						{
							str = safe_cast<System::String ^>(field);
							System::Double value = 0.0;
							if (System::Double::TryParse(str, value))
							{
								inputMatrix.Set(i, j, value);
							}
						}
						catch (System::InvalidCastException^ ic)
						{
							str = "";
						}

						if (System::String::IsNullOrEmpty(str))
						{
							if (IsInstance<System::Double>(field))
							{
								inputMatrix.Set(i, j, (::double_t)AsInstance<System::Double>(field).GetValueOrDefault());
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

				m_Instance = new CNeuralNetworkParameters(
					inputMatrix,
					vecLayers,
					vecActivation);
			}

			shared_ptr<CNeuralNetworkParameters> NeuralNetworkParameters::GetNative()
			{
				return make_shared<CNeuralNetworkParameters>(*GetInstance());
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

			void NeuralNetworkParameters::SetActivation(System::Collections::Generic::List<ActivationType>^ activationFunctions)
			{
				std::vector<EActivation> vecActivation;
				vecActivation.resize(activationFunctions->Count);
				int index = 0;
				for each (ActivationType v in activationFunctions)
				{
					vecActivation[index++] = ConvertActivation(v);
				}

				GetInstance()->SetActivation(vecActivation);
			}

			void NeuralNetworkParameters::SetInputCount(const unsigned int inputs)
			{
				GetInstance()->SetInputCount(inputs);
			}

			void NeuralNetworkParameters::SetOutputCount(const unsigned int outputs)
			{
				GetInstance()->SetOutputCount(outputs);
			}

			unsigned int NeuralNetworkParameters::GetInputCount()
			{
				return GetInstance()->GetInputCount();
			}

			unsigned int NeuralNetworkParameters::GetOutputCount()
			{
				return GetInstance()->GetOutputCount();
			}

			MatrixType NeuralNetworkParameters::NormalizationLowerBound::get()
			{
				return GetInstance()->GetNormalizationLowerBound();
			}

			void NeuralNetworkParameters::NormalizationLowerBound::set(MatrixType value)
			{
				GetInstance()->SetNormalizationLowerBound(value);
			}

			MatrixType NeuralNetworkParameters::NormalizationUpperBound::get()
			{
				return GetInstance()->GetNormalizationUpperBound();
			}

			void NeuralNetworkParameters::NormalizationUpperBound::set(MatrixType value)
			{
				GetInstance()->SetNormalizationUpperBound(value);
			}

			unsigned int NeuralNetworkParameters::GetLayerCount()
			{
				return GetInstance()->NeuronCountCollection.size();
			}
		}
	}
}
