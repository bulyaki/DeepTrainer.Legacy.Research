//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <exception>
#include <iostream>
#include <stdexcept>
#include <stdlib.h>
#include "BackpropagationBase.h"

namespace NNTrainerLib
{

	CBackpropagationBase::CBackpropagationBase(const CNeuralNetwork &neuralNetwork) :
		NeuralNetwork(make_shared<CNeuralNetwork>(neuralNetwork)),
		NN(*NeuralNetwork),
		TempMeanSquareError(0.0),
		Connections(0)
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
		}
		return *this;
	}

	CBackpropagationBase::CBackpropagationBase(CBackpropagationBase&& other) :
		NeuralNetwork(make_shared<CNeuralNetwork>(move(*other.NeuralNetwork))),
		NN(*NeuralNetwork),
		TempMeanSquareError(move(other.TempMeanSquareError)),
		Connections(move(other.Connections))
	{
	}

	CBackpropagationBase::CBackpropagationBase(const CBackpropagationBase& other) :
		NeuralNetwork(make_shared<CNeuralNetwork>(*other.NeuralNetwork)),
		NN(*NeuralNetwork),
		TempMeanSquareError(other.TempMeanSquareError),
		Connections(other.Connections)
	{
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the testing error
	//
	void CBackpropagationBase::Test(void)
	{
		try
		{
			for (unsigned int VectorIndex = 0; VectorIndex < NN.TestInputData->GetColumns(); VectorIndex++)
			{
				*NN.NetworkTestInput = NN.TestInputData->GetColumn(VectorIndex);
				*NN.TestTarget = NN.TestTargetData->GetColumn(VectorIndex);

				for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
				{
					NN.NeuronInputs[layer] = NN.Weight[layer] * NN.NeuronOutputs[layer - 1];
					NN.NeuronInputs[layer] += NN.Bias[layer];
					NN.NeuronOutputs[layer] = ActivateForward(NN.NeuronInputs[layer]);
					Connections += (NN.Weight[layer].GetRows() * NN.Weight[layer].GetColumns());
				}
				NN.NeuronInputs[NN.LayerCount - 1] = ActivateBack(NN.NeuronOutputs[NN.LayerCount - 1]);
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
			for (unsigned int layer = 1; layer < NN.LayerCount; layer++)
			{
				NN.NeuronInputs[layer] = NN.Weight[layer] * NN.NeuronOutputs[layer - 1];
				NN.NeuronInputs[layer] += NN.Bias[layer];
				NN.NeuronOutputs[layer] = ActivateForward(NN.NeuronInputs[layer]);
			}
			*NN.Output = NN.NeuronOutputs[NN.LayerCount - 1];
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
	CMatrix CBackpropagationBase::ActivateForward(const IMatrix &In)
	{
		try
		{
			CMatrix out(In.GetRows(), In.GetColumns());
			for (unsigned int index = 0; index < In.GetRows(); index++)
				out.Set(index, 0, tanh(0.5 * In.Get(index, 0)));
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
	CMatrix CBackpropagationBase::ActivateBack(const IMatrix &Out)
	{
		try
		{
			CMatrix in(Out.GetRows(), Out.GetColumns());
			long double temp_neuron;
			for (unsigned int index = 0; index < Out.GetRows(); index++)
			{
				temp_neuron = Out.Get(index, 0);
				in.Set(index, 0, 0.5 * (1.0 - temp_neuron*temp_neuron));
			}
			return in;
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	///////////////////////////////////////////////////////////////////////////////
	// Backpropagation
	//
	void CBackpropagationBase::PropagateBack(void)
	{
		try
		{
			for (unsigned int layer = NN.LayerCount - 1; layer >= 1; layer--)
			{
				if (layer == NN.LayerCount - 1)
				{
					NN.NeuronInputs[layer] = ActivateBack(NN.NeuronOutputs[layer]);
					NN.Error[layer] = (*NN.Target - *NN.Output);
					NN.Error[layer] *= NN.NeuronInputs[layer];
					MatrixType TempError = NN.Error[layer].Average();
					TempMeanSquareError += TempError;
				}
				else
				{
					NN.NeuronInputs[layer] = ActivateBack(NN.NeuronOutputs[layer]);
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
}