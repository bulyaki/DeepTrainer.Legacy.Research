//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "DeepTrainerAlgorithmBase.h"
#include "Locker.h"

namespace DeepTrainer
{
	using namespace Threading;

	CDeepTrainerAlgorithmBase::CDeepTrainerAlgorithmBase(const CNeuralNetwork &neuralNetwork)
		: NeuralNetwork(make_shared<CNeuralNetwork>(neuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(0.0)
		, Connections(0)
		, locker(make_unique<Threading::Locker>())
	{
	}

	CDeepTrainerAlgorithmBase::~CDeepTrainerAlgorithmBase()
	{
	}

	CDeepTrainerAlgorithmBase::CDeepTrainerAlgorithmBase(CDeepTrainerAlgorithmBase&& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(move(*other.NeuralNetwork)))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(move(other.TempMeanSquareError))
		, Connections(move(other.Connections))
		, locker(make_unique<Threading::Locker>())
	{
	}

	CDeepTrainerAlgorithmBase::CDeepTrainerAlgorithmBase(const CDeepTrainerAlgorithmBase& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(*other.NeuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(other.TempMeanSquareError)
		, Connections(other.Connections)
		, locker(make_unique<Threading::Locker>())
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
			NeuralNetwork = make_shared<CNeuralNetwork>(move(*other.NeuralNetwork));
			NN = *NeuralNetwork;
			TempMeanSquareError = move(other.TempMeanSquareError);
			Connections = move(other.Connections);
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
		try
		{
			for (uint layer = NN.LayerCount - 1; layer >= 1; layer--)
			{
				if (layer == NN.LayerCount - 1)
				{
					ActivateBack(NN.NeuronInputs[layer], NN.NeuronOutputs[layer], NN.NeuronOutputs.GetActivation(layer));
					NN.Error[layer] = (*NN.Target - *NN.Output);
					NN.Error[layer] *= NN.NeuronInputs[layer];
					MatrixType TempError = NN.Error[layer].Average();
					TempMeanSquareError += TempError;
				}
				else
				{
					ActivateBack(NN.NeuronInputs[layer], NN.NeuronOutputs[layer], NN.NeuronOutputs.GetActivation(layer));
					NN.Error[layer] = (NN.Error[layer + 1].Transpose() * NN.Weight[layer + 1]).Transpose();
					NN.Error[layer + 1].Transpose(); // switch back to normal
					NN.Error[layer].Transpose();
					NN.Error[layer] *= NN.NeuronInputs[layer];
				}
			}
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	uint CDeepTrainerAlgorithmBase::GetHardwareThreadCount()
	{
		return thread::hardware_concurrency();
	}

	const CNeuralNetwork& CDeepTrainerAlgorithmBase::GetNeuralNetwork()
	{
		Lock lock(*locker);
		static const CNeuralNetwork tempNetwork(*NeuralNetwork);
		return tempNetwork;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the testing error
	//
	void CDeepTrainerAlgorithmBase::Test(void)
	{
		try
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
				NN.Error[NN.LayerCount - 1] *= NN.NeuronInputs[NN.LayerCount - 1];
				MatrixType TempError = NN.Error[NN.LayerCount - 1].Average();
				TempMeanSquareError += TempError;
				NN.TestOutputData->SetColumn(*NN.TestOutput, VectorIndex);
			}
		}
		catch (const int e)
		{
			exit(e);
		}
	}

	void CDeepTrainerAlgorithmBase::PropagateForward()
	{
		try
		{
			for (uint layer = 1; layer < NN.LayerCount; layer++)
			{
				NN.NeuronInputs[layer] = NN.Weight[layer] * NN.NeuronOutputs[layer - 1];
				NN.NeuronInputs[layer] += NN.Bias[layer];
				NN.NeuronOutputs[layer] = ActivateForward(NN.NeuronInputs[layer], NN.NeuronInputs.GetActivation(layer));
			}
			*NN.Output = NN.NeuronOutputs[NN.LayerCount - 1];
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CDeepTrainerAlgorithmBase::PropagateForward(CNeuralNetwork &nn)
	{
		try
		{
			for (uint layer = 1; layer < nn.LayerCount; layer++)
			{
				nn.NeuronInputs[layer] = nn.Weight[layer] * nn.NeuronOutputs[layer - 1];
				nn.NeuronInputs[layer] += nn.Bias[layer];
				nn.NeuronOutputs[layer] = ActivateForward(nn.NeuronInputs[layer], NN.NeuronInputs.GetActivation(layer));
			}
			*nn.Output = nn.NeuronOutputs[NN.LayerCount - 1];
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	///////////////////////////////////////////////////////////////////////////////
	// Activation Function
	//
	CMatrix CDeepTrainerAlgorithmBase::ActivateForward(const IMatrix& In, IActivation& activation)
	{
		try
		{
			CMatrix out(In.GetRows(), In.GetColumns());
			for (uint index = 0; index < In.GetRows(); index++)
			{
				out.Set(index, 0, activation.Forward(In.Get(index, 0)));
			}

			return out;
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	///////////////////////////////////////////////////////////////////////////////
	// Derivative of Activation Function
	//
	void CDeepTrainerAlgorithmBase::ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation& activation)
	{
		try
		{
			MatrixType tempInput;
			for (uint index = 0; index < Outputs.GetRows(); index++)
			{
				tempInput = Inputs.Get(index, 0);
				activation.Backward(tempInput, Outputs.Get(index, 0));
				Inputs.Set(index, 0, tempInput);
			}
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CDeepTrainerAlgorithmBase::PropagateBack(CNeuralNetwork &nn)
	{
		try
		{
			for (uint layer = nn.LayerCount - 1; layer >= 1; layer--)
			{
				if (layer == nn.LayerCount - 1)
				{
					ActivateBack(nn.NeuronInputs[layer], nn.NeuronOutputs[layer], nn.NeuronOutputs.GetActivation(layer));
					nn.Error[layer] = (*nn.Target - *nn.Output);
					nn.Error[layer] *= nn.NeuronInputs[layer];
					MatrixType TempError = nn.Error[layer].Average();
					TempMeanSquareError += TempError;
				}
				else
				{
					ActivateBack(nn.NeuronInputs[layer], nn.NeuronOutputs[layer], nn.NeuronOutputs.GetActivation(layer));
					nn.Error[layer] = (nn.Error[layer + 1].Transpose() * nn.Weight[layer + 1]).Transpose();
					nn.Error[layer + 1].Transpose(); // switch back to normal
					nn.Error[layer].Transpose();
					nn.Error[layer] *= nn.NeuronInputs[layer];
				}
			}
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}
}