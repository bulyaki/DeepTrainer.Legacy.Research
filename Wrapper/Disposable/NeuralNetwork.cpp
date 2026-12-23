//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "NeuralNetwork.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			NeuralNetwork::NeuralNetwork(NeuralNetworkParameters ^parameters)
				: DisposableWrapper<CNeuralNetwork>(new CNeuralNetwork(*parameters->GetNative()))
			{
			}

			NeuralNetwork::NeuralNetwork(const CNeuralNetwork& other)
				: DisposableWrapper<CNeuralNetwork>(new CNeuralNetwork(other))
			{
			}

			shared_ptr<CNeuralNetwork> NeuralNetwork::GetNative()
			{
				return make_shared<CNeuralNetwork>(*GetInstance());
			}

			void NeuralNetwork::Save(System::String ^filename)
			{
                msclr::interop::marshal_context context;
                try
                {
                    GetInstance()->Save(context.marshal_as<std::string>(filename));
                }
                catch (const std::exception& failure)
                {
                    throw gcnew System::IO::IOException(gcnew System::String(failure.what()));
                }
			}

			void NeuralNetwork::Load(System::String ^filename)
			{
                msclr::interop::marshal_context context;
                try
                {
                    GetInstance()->Load(context.marshal_as<std::string>(filename));
                }
                catch (const std::exception& failure)
                {
                    throw gcnew System::IO::IOException(gcnew System::String(failure.what()));
                }
			}

			void NeuralNetwork::Initialize()
			{
				GetInstance()->Initialize();
			}

			double NeuralNetwork::GetError()
			{
				return (double)GetInstance()->MeanSquareError;
			}

			void NeuralNetwork::SetWeight(unsigned int index, Matrix^ matrix)
			{
                if (matrix == nullptr || index == 0 || index >= GetInstance()->LayerCount)
                    throw gcnew System::ArgumentException("Invalid layer or matrix.");
                auto& target = GetInstance()->Weight[index];
                if (matrix->Rows != target.GetRows() || matrix->Columns != target.GetColumns())
                    throw gcnew System::ArgumentException("Matrix dimensions do not match this layer.");
                for (uint i = 0; i < matrix->Columns * matrix->Rows; ++i)
                    target[i] = static_cast<float>(matrix[i]);
			}

			void NeuralNetwork::SetBias(unsigned int index, Matrix^ matrix)
			{
                if (matrix == nullptr || index == 0 || index >= GetInstance()->LayerCount)
                    throw gcnew System::ArgumentException("Invalid layer or matrix.");
                auto& target = GetInstance()->Bias[index];
                if (matrix->Rows != target.GetRows() || matrix->Columns != target.GetColumns())
                    throw gcnew System::ArgumentException("Matrix dimensions do not match this layer.");
                for (uint i = 0; i < matrix->Columns * matrix->Rows; ++i)
                    target[i] = static_cast<float>(matrix[i]);
			}

			Matrix^ NeuralNetwork::GetWeight(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->Weight[index]);
			}

			Matrix^ NeuralNetwork::GetWeightGradient(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->WeightGradient[index]);
			}

			Matrix^ NeuralNetwork::GetWeightUpdate(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->WeightUpdate[index]);
			}

			Matrix^ NeuralNetwork::GetBias(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->Bias[index]);
			}

			Matrix^ NeuralNetwork::GetBiasGradient(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->BiasGradient[index]);
			}

			Matrix^ NeuralNetwork::GetBiasUpdate(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->BiasUpdate[index]);
			}

			Matrix^ NeuralNetwork::GetPreviousWeightGradient(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->PreviousWeightGradient[index]);
			}

			Matrix^ NeuralNetwork::GetPreviousWeightUpdate(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->PreviousWeightUpdate[index]);
			}

			Matrix^ NeuralNetwork::GetMetaWeightGradient(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->MetaWeightGradient[index]);
			}

			Matrix^ NeuralNetwork::GetPreviousBiasGradient(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->PreviousBiasGradient[index]);
			}

			Matrix^ NeuralNetwork::GetPreviousBiasUpdate(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->PreviousBiasUpdate[index]);
			}

			Matrix^ NeuralNetwork::GetMetaBiasGradient(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->MetaBiasGradient[index]);
			}

			Matrix^ NeuralNetwork::GetNeuronInputs(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->NeuronInputs[index]);
			}

			Matrix^ NeuralNetwork::GetNeuronOutputs(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->NeuronOutputs[index]);
			}

			Matrix^ NeuralNetwork::GetError(unsigned int index)
			{
				return gcnew Matrix(GetInstance()->Error[index]);
			}

			Matrix ^NeuralNetwork::GetTargets(unsigned int output)
			{
				return gcnew Matrix(GetInstance()->TargetData->GetRow(output));
			}

			Matrix ^NeuralNetwork::GetOutputs(unsigned int output)
			{
				return gcnew Matrix(GetInstance()->OutputData->GetRow(output));
			}

			Matrix ^NeuralNetwork::GetInputs(unsigned int input)
			{
				return gcnew Matrix(GetInstance()->InputData->GetRow(input));
			}

			uint NeuralNetwork::Layers::get()
			{
				return GetInstance()->LayerCount;
			}
		}
	}
}
