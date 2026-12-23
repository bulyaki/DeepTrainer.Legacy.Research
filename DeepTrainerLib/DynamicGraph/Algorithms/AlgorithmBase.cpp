//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "AlgorithmBase.h"
#include "../Utils/Locker.h"
#include "../Network/NeuralNetwork.h"
#include "../Network/Layers/LayerCollection.h"
#include <thread>

namespace DeepTrainer::DynamicGraph::Algorithms
{
    static double meanSquare(const IMatrix& residual)
    {
        double sum = 0;
        for (uint i = 0; i < residual.GetRows(); ++i)
        {
            const double value = residual.Get(i, 0);
            sum += value * value;
        }
        return sum / residual.GetRows();
    }

	CAlgorithmBase::CAlgorithmBase(const CNeuralNetwork &neuralNetwork)
		: NeuralNetwork(make_shared<CNeuralNetwork>(neuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(0.0)
		, Connections(0)
	{
	}

	CAlgorithmBase::~CAlgorithmBase()
	{
		PreviousLayer.reset();
		CurrentLayer.reset();
		NextLayer.reset();
	}

	CAlgorithmBase::CAlgorithmBase(CAlgorithmBase&& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(std::move(*other.NeuralNetwork)))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(std::move(other.TempMeanSquareError))
		, Connections(std::move(other.Connections))
	{
	}

	CAlgorithmBase::CAlgorithmBase(const CAlgorithmBase& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(*other.NeuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(other.TempMeanSquareError)
		, Connections(other.Connections)
	{
	}

	CAlgorithmBase& CAlgorithmBase::operator=(const CAlgorithmBase& other)
	{
		if (this != &other)
		{
			NeuralNetwork = make_shared<CNeuralNetwork>(*other.NeuralNetwork);
			NN = *NeuralNetwork;
			TempMeanSquareError = other.TempMeanSquareError;
			Connections = other.Connections;
		}
		return *this;
	}

	CAlgorithmBase& CAlgorithmBase::operator=(CAlgorithmBase&& other)
	{
		if (this != &other)
		{
			NeuralNetwork = make_shared<CNeuralNetwork>(std::move(*other.NeuralNetwork));
			NN = *NeuralNetwork;
			TempMeanSquareError = std::move(other.TempMeanSquareError);
			Connections = std::move(other.Connections);
		}
		return *this;
	}

	void CAlgorithmBase::SetConnections(unsigned long long connections) { Connections = connections; }

	unsigned long long CAlgorithmBase::GetConnections() { return Connections; }

	long double CAlgorithmBase::GetTempMeanSquareError() { return TempMeanSquareError; }

	///////////////////////////////////////////////////////////////////////////////
	// Backpropagation
	//
	void CAlgorithmBase::PropagateBack()
	{
		auto PL = *PreviousLayer.value();
		auto CL = *CurrentLayer.value();
		auto NL = *NextLayer.value();
		//for (uint layer = NN.LayerCount - 1; layer >= 1; layer--)
		{
			//if (layer == NN.LayerCount - 1)
			if (!NextLayer.has_value())
			{
				ActivateBack(*CL.NeuronInputs, *CL.NeuronOutputs, *CL.Activation.value());
				*CL.Error = (*NN.Target - *NN.Output);
				TempMeanSquareError += meanSquare(*CL.Error);
				*CL.Error *= *CL.NeuronInputs;
			}
			else
			{
				ActivateBack(*CL.NeuronInputs, *CL.NeuronOutputs, *CL.Activation.value());
				*CL.Error = (NL.Error->Transpose() * *NL.Weight).Transpose();
				NL.Error->Transpose(); // switch back to normal
				*CL.Error *= *CL.NeuronInputs;
			}
		}
	}

	uint CAlgorithmBase::GetHardwareThreadCount()
	{
		return std::thread::hardware_concurrency();
	}

	const weak_ptr<CNeuralNetwork> CAlgorithmBase::GetNeuralNetwork()
	{
		return NeuralNetwork;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the testing error
	//
	void CAlgorithmBase::Test(void)
	{
		/*
		for (uint VectorIndex = 0; VectorIndex < NN.TestInputData->GetColumns(); VectorIndex++)
		{
			*NN.NetworkTestInput = NN.TestInputData->GetColumn(VectorIndex);
			*NN.TestTarget = NN.TestTargetData->GetColumn(VectorIndex);

			for (uint layer = 1; layer < NN.LayerCount; layer++)
			{

				NN.NeuronInputs[layer] = NN.Weight[layer] * NN.NeuronOutputs[layer - 1];
				NN.NeuronInputs[layer] += NN.Bias[layer];

				NN.NeuronOutputs[layer] = ActivateForward(NN.NeuronInputs[layer], NN.NeuronInputs.GetActivation(layer));
				Connections += (NN.Weight[layer].GetRows() * NN.Weight[layer].GetColumns());
			}

			ActivateBack(NN.NeuronInputs[NN.LayerCount - 1], NN.NeuronOutputs[NN.LayerCount - 1], NN.NeuronOutputs.GetActivation(NN.LayerCount - 1));
			*NN.TestOutput = NN.NeuronOutputs[NN.LayerCount - 1];
			NN.Error[NN.LayerCount - 1] = (*NN.TestTarget - *NN.TestOutput);
			TempMeanSquareError += meanSquare(NN.Error[NN.LayerCount - 1]);
			NN.Error[NN.LayerCount - 1] *= NN.NeuronInputs[NN.LayerCount - 1];
			NN.TestOutputData->SetColumn(*NN.TestOutput, VectorIndex);
		}
		*/
	}

	void CAlgorithmBase::PropagateForward()
	{
		auto& PL = *PreviousLayer.value();
		auto& CL = *CurrentLayer.value();
		auto& NL = *NextLayer.value();
		//for (uint layer = 1; layer < NN.LayerCount; layer++)
		{
			*CL.NeuronInputs = *CL.Weight * *PL.NeuronOutputs;
			*CL.NeuronInputs += *CL.Bias;
			*CL.NeuronOutputs = ActivateForward(*CL.NeuronInputs, *CL.Activation.value());
		}
		if (!NextLayer.has_value())
		{
			*NN.Output = *CL.NeuronOutputs;
		}
	}

	void CAlgorithmBase::PropagateForward(CNeuralNetwork &nn)
	{
		for (uint index = 1; index < nn.LayerCount; ++index)
		{
			auto& current = (*nn.Layers)[index];
			const auto& previous = (*nn.Layers)[index - 1];
			*current.NeuronInputs = *current.Weight * *previous.NeuronOutputs;
			*current.NeuronInputs += *current.Bias;
			*current.NeuronOutputs = ActivateForward(*current.NeuronInputs, *current.Activation.value());
			if (current.NeuronOutputs->GetRows() == previous.NeuronOutputs->GetRows() &&
				current.NeuronOutputs->GetColumns() == previous.NeuronOutputs->GetColumns())
			{
				*current.NeuronOutputs += *previous.NeuronOutputs;
			}
		}
		*nn.Output = *(*nn.Layers)[nn.LayerCount - 1].NeuronOutputs;
	}

	CMatrix CAlgorithmBase::ActivateForward(const IMatrix& In, IActivation& activation)
	{
		CMatrix out(In.GetRows(), In.GetColumns());
		for (uint index = 0; index < In.GetRows(); index++)
		{
			out.Set(index, 0, activation.Forward(In.Get(index, 0)));
		}

		return out;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Derivative of Activation Function
	//
	void CAlgorithmBase::ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation& activation)
	{
		MatrixType tempInput;
		for (uint index = 0; index < Outputs.GetRows(); index++)
		{
			tempInput = Inputs.Get(index, 0);
			activation.Backward(tempInput, Outputs.Get(index, 0));
			Inputs.Set(index, 0, tempInput);
		}
	}

	void CAlgorithmBase::PropagateBack(CNeuralNetwork &nn)
	{
		for (uint index = nn.LayerCount - 1; index > 0; --index)
		{
			auto& current = (*nn.Layers)[index];
			ActivateBack(*current.NeuronInputs, *current.NeuronOutputs, *current.Activation.value());
			if (index == nn.LayerCount - 1)
			{
				*current.Error = *nn.Target - *nn.Output;
				nn.MeanSquareError += meanSquare(*current.Error);
			}
			else
			{
				auto& next = (*nn.Layers)[index + 1];
				*current.Error = (next.Error->Transpose() * *next.Weight).Transpose();
				next.Error->Transpose();
			}
			*current.Error *= *current.NeuronInputs;
		}
	}
}
