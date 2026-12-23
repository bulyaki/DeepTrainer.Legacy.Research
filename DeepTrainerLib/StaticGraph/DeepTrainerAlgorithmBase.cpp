//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "DeepTrainerAlgorithmBase.h"
#include "Locker.h"
#include <thread>

namespace DeepTrainer::StaticGraph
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

	using namespace Threading;

	CDeepTrainerAlgorithmBase::CDeepTrainerAlgorithmBase(const CNeuralNetwork &neuralNetwork)
		: NeuralNetwork(make_shared<CNeuralNetwork>(neuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(0.0)
		, Connections(0)
	{
	}

	CDeepTrainerAlgorithmBase::~CDeepTrainerAlgorithmBase()
	{
	}

	CDeepTrainerAlgorithmBase::CDeepTrainerAlgorithmBase(CDeepTrainerAlgorithmBase&& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(std::move(*other.NeuralNetwork)))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(std::move(other.TempMeanSquareError))
		, Connections(std::move(other.Connections))
	{
	}

	CDeepTrainerAlgorithmBase::CDeepTrainerAlgorithmBase(const CDeepTrainerAlgorithmBase& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(*other.NeuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(other.TempMeanSquareError)
		, Connections(other.Connections)
	{
	}

	CDeepTrainerAlgorithmBase& CDeepTrainerAlgorithmBase::operator=(const CDeepTrainerAlgorithmBase& other)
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

	CDeepTrainerAlgorithmBase& CDeepTrainerAlgorithmBase::operator=(CDeepTrainerAlgorithmBase&& other)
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

	void CDeepTrainerAlgorithmBase::SetConnections(unsigned long long connections) { Connections = connections; }

	unsigned long long CDeepTrainerAlgorithmBase::GetConnections() { return Connections; }

	///////////////////////////////////////////////////////////////////////////////
	// Backpropagation
	//
	void CDeepTrainerAlgorithmBase::PropagateBack()
	{
		for (uint layer = NN.LayerCount - 1; layer >= 1; layer--)
		{
			if (layer == NN.LayerCount - 1)
			{
				ActivateBack(NN.NeuronInputs[layer], NN.NeuronOutputs[layer], NN.NeuronOutputs.GetActivation(layer));
				NN.Error[layer] = (*NN.Target - *NN.Output);
				TempMeanSquareError += meanSquare(NN.Error[layer]);
				NN.Error[layer] *= NN.NeuronInputs[layer];
			}
			else
			{
				ActivateBack(NN.NeuronInputs[layer], NN.NeuronOutputs[layer], NN.NeuronOutputs.GetActivation(layer));
				NN.Error[layer] = (NN.Error[layer + 1].Transpose() * NN.Weight[layer + 1]).Transpose();
				NN.Error[layer + 1].Transpose(); // switch back to normal
				NN.Error[layer] *= NN.NeuronInputs[layer];
			}
		}
	}

	uint CDeepTrainerAlgorithmBase::GetHardwareThreadCount()
	{
		return std::thread::hardware_concurrency();
	}

	const weak_ptr<CNeuralNetwork> CDeepTrainerAlgorithmBase::GetNeuralNetwork()
	{
		return NeuralNetwork;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the testing error
	//
	void CDeepTrainerAlgorithmBase::Test(void)
	{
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
	}

	void CDeepTrainerAlgorithmBase::PropagateForward()
	{
		for (uint layer = 1; layer < NN.LayerCount; layer++)
		{
			NN.NeuronInputs[layer] = NN.Weight[layer] * NN.NeuronOutputs[layer - 1];
			NN.NeuronInputs[layer] += NN.Bias[layer];
			NN.NeuronOutputs[layer] = ActivateForward(NN.NeuronInputs[layer], NN.NeuronInputs.GetActivation(layer));
		}
		*NN.Output = NN.NeuronOutputs[NN.LayerCount - 1];
	}

	void CDeepTrainerAlgorithmBase::PropagateForward(CNeuralNetwork &nn)
	{
		for (uint layer = 1; layer < nn.LayerCount; layer++)
		{
			nn.NeuronInputs[layer] = nn.Weight[layer] * nn.NeuronOutputs[layer - 1];
			nn.NeuronInputs[layer] += nn.Bias[layer];
			nn.NeuronOutputs[layer] = ActivateForward(nn.NeuronInputs[layer], nn.NeuronInputs.GetActivation(layer));
		}
		*nn.Output = nn.NeuronOutputs[nn.LayerCount - 1];
	}

	///////////////////////////////////////////////////////////////////////////////
	// Activation Function
	//
	CMatrix CDeepTrainerAlgorithmBase::ActivateForward(const IMatrix& In, IActivation& activation)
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
	void CDeepTrainerAlgorithmBase::ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation& activation)
	{
		MatrixType tempInput;
		for (uint index = 0; index < Outputs.GetRows(); index++)
		{
			tempInput = Inputs.Get(index, 0);
			activation.Backward(tempInput, Outputs.Get(index, 0));
			Inputs.Set(index, 0, tempInput);
		}
	}

	void CDeepTrainerAlgorithmBase::PropagateBack(CNeuralNetwork &nn)
	{
		for (uint layer = nn.LayerCount - 1; layer >= 1; layer--)
		{
			if (layer == nn.LayerCount - 1)
			{
				ActivateBack(nn.NeuronInputs[layer], nn.NeuronOutputs[layer], nn.NeuronOutputs.GetActivation(layer));
				nn.Error[layer] = (*nn.Target - *nn.Output);
				nn.MeanSquareError += meanSquare(nn.Error[layer]);
				nn.Error[layer] *= nn.NeuronInputs[layer];
			}
			else
			{
				ActivateBack(nn.NeuronInputs[layer], nn.NeuronOutputs[layer], nn.NeuronOutputs.GetActivation(layer));
				nn.Error[layer] = (nn.Error[layer + 1].Transpose() * nn.Weight[layer + 1]).Transpose();
				nn.Error[layer + 1].Transpose(); // switch back to normal
				nn.Error[layer] *= nn.NeuronInputs[layer];
			}
		}
	}
}