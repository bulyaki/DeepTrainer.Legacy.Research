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
				GetInstance()->Load(context.marshal_as<std::string>(filename));
			}

			void NeuralNetwork::Load(System::String ^filename)
			{
				msclr::interop::marshal_context context;
				GetInstance()->Load(context.marshal_as<std::string>(filename));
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
				uint size = matrix->Columns * matrix->Rows;
				for (int i = 0; i < size; i++)
				{
					GetInstance()->Weight[index][i] = matrix[i];
				}
			}

			void NeuralNetwork::SetBias(unsigned int index, Matrix^ matrix)
			{
				uint size = matrix->Columns * matrix->Rows;
				for (int i = 0; i < size; i++)
				{
					GetInstance()->Bias[index][i] = matrix[i];
				}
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
