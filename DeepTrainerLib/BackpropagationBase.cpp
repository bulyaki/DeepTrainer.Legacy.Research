//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <exception>
#include <iostream>
#include <stdexcept>
#include <stdlib.h>
#include "ActivationFactory.h"
#include "BackpropagationBase.h"
#include "Locker.h"

namespace DeepTrainer
{
	using namespace Threading;

	CBackpropagationBase::CBackpropagationBase(const CNeuralNetwork &neuralNetwork)
		: NeuralNetwork(make_shared<CNeuralNetwork>(neuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(0.0)
		, LearnRate(0.003)
		, Momentum(0.6)
		, L2Lambda(0.01)
		, Connections(0)
		, locker(make_unique<Threading::Locker>())
	{
	}

	CBackpropagationBase::CBackpropagationBase(CBackpropagationBase&& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(move(*other.NeuralNetwork)))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(move(other.TempMeanSquareError))
		, Connections(move(other.Connections))
		, LearnRate(move(other.LearnRate))
		, Momentum(move(other.Momentum))
		, L2Lambda(move(other.L2Lambda))
		, locker(make_unique<Threading::Locker>())
	{
	}

	CBackpropagationBase::CBackpropagationBase(const CBackpropagationBase& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(*other.NeuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(other.TempMeanSquareError)
		, Connections(other.Connections)
		, LearnRate(other.LearnRate)
		, Momentum(other.Momentum)
		, L2Lambda(other.L2Lambda)
		, locker(make_unique<Threading::Locker>())
	{
	}

	CBackpropagationBase::~CBackpropagationBase()
	{
	}

	CBackpropagationBase& CBackpropagationBase::operator=(const CBackpropagationBase& other)
	{
		if (this != &other)
		{
			NeuralNetwork = make_shared<CNeuralNetwork>(*other.NeuralNetwork);
			NN = *NeuralNetwork;
			TempMeanSquareError = other.TempMeanSquareError;
			Connections = other.Connections;
			LearnRate = other.LearnRate;
			Momentum = other.Momentum;
			L2Lambda = other.L2Lambda;
		}
		return *this;
	}

	CBackpropagationBase& CBackpropagationBase::operator=(CBackpropagationBase&& other)
	{
		if (this != &other)
		{
			NeuralNetwork = make_shared<CNeuralNetwork>(move(*other.NeuralNetwork));
			NN = *NeuralNetwork;
			TempMeanSquareError = move(other.TempMeanSquareError);
			Connections = move(other.Connections);
			LearnRate = move(other.LearnRate);
			Momentum = move(other.Momentum);
			L2Lambda = move(other.L2Lambda);
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the testing error
	//
	void CBackpropagationBase::Test(void)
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

	void CBackpropagationBase::PropagateForward()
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

	void CBackpropagationBase::PropagateForward(CNeuralNetwork &nn)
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
	CMatrix CBackpropagationBase::ActivateForward(const IMatrix& In, IActivation& activation)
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
	void CBackpropagationBase::ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation& activation)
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

	void CBackpropagationBase::PropagateBack(CNeuralNetwork &nn)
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

	CNeuralNetwork& CBackpropagationBase::GetNeuralNetwork()
	{
		Lock lock(*locker);
		return NN;
	}

	void CBackpropagationBase::UpdateWeights()
	{
		for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
		{
			NN.Weight[layer] += (NN.PreviousWeightGradient[layer] * (1.0 - Momentum) + NN.WeightGradient[layer] * Momentum * -LearnRate - (NN.Weight[layer] * L2Lambda)) / (double)NN.InputData->GetColumns();

			NN.PreviousWeightGradient[layer] = NN.WeightGradient[layer];
			NN.WeightGradient[layer].Zero();

			NN.PreviousBiasGradient[layer] = NN.BiasGradient[layer];
			NN.BiasGradient[layer].Zero();
		}
	}

	///////////////////////////////////////////////////////////////////////////////
	// Backpropagation
	//
	void CBackpropagationBase::PropagateBack()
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

	void CBackpropagationBase::SetLearnRate(MatrixType value) { this->LearnRate = value; }
	void CBackpropagationBase::SetMomentum(MatrixType value) { this->Momentum = value; }
	void CBackpropagationBase::SetL2Lambda(MatrixType value) { this->L2Lambda = value; }
	MatrixType CBackpropagationBase::GetLearnRate() { return LearnRate; }
	MatrixType CBackpropagationBase::GetMomentum() { return Momentum; }
	MatrixType CBackpropagationBase::GetL2Lambda() { return L2Lambda; }

}