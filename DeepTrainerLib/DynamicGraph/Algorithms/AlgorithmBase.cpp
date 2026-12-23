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
		: NeuralNetwork(make_shared<CNeuralNetwork>(move(*other.NeuralNetwork)))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(move(other.TempMeanSquareError))
		, Connections(move(other.Connections))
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
			NeuralNetwork = make_shared<CNeuralNetwork>(move(*other.NeuralNetwork));
			NN = *NeuralNetwork;
			TempMeanSquareError = move(other.TempMeanSquareError);
			Connections = move(other.Connections);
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
		try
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
					*CL.Error *= *CL.NeuronInputs;
					MatrixType TempError = CL.Error->Average();
					TempMeanSquareError += TempError;
				}
				else
				{
					ActivateBack(*CL.NeuronInputs, *CL.NeuronOutputs, *CL.Activation.value());
					*CL.Error = (NL.Error->Transpose() * *NL.Weight).Transpose();
					NL.Error->Transpose(); // switch back to normal
					CL.Error->Transpose();
					*CL.Error *= *CL.NeuronInputs;
				}
			}
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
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
		*/
	}

	void CAlgorithmBase::PropagateForward()
	{
		try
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
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CAlgorithmBase::PropagateForward(CNeuralNetwork &nn)
	{
		try
		{
			bool found = false;
			uint index = 1;
			while (found || !(*nn.Layers)[index].Next.has_value())
			{
				found = &((*nn.Layers)[index]) == &*CurrentLayer.value();
				if (!found) index++; else break;
			}
			auto PL = dynamic_cast<Layer&>((*nn.Layers)[index - 1]);
			auto CL = dynamic_cast<Layer&>((*nn.Layers)[index]);
			auto NL = dynamic_cast<Layer&>((*nn.Layers)[index + 1]);

			//for (uint layer = 1; layer < nn.LayerCount; layer++)
			{
				*CL.NeuronInputs = *CL.Weight * *PL.NeuronOutputs;
				*CL.NeuronInputs += *CL.Bias;
				*CL.NeuronOutputs = ActivateForward(*CL.NeuronInputs, *CL.Activation.value());
				if (CL.NeuronOutputs->GetColumns() == PL.NeuronOutputs->GetColumns() &&
					CL.NeuronOutputs->GetRows() == PL.NeuronOutputs->GetRows())
				{
					*CL.NeuronOutputs += *PL.NeuronOutputs;
				}
			}
			if (!NextLayer.has_value())
			{
				*NN.Output = *CL.NeuronOutputs;
			}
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
	CMatrix CAlgorithmBase::ActivateForward(const IMatrix& In, IActivation& activation)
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
	void CAlgorithmBase::ActivateBack(IMatrix& Inputs, const IMatrix& Outputs, IActivation& activation)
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

	void CAlgorithmBase::PropagateBack(CNeuralNetwork &nn)
	{
		try
		{
//			for (uint layer = nn.LayerCount - 1; layer >= 1; layer--)
			{
				bool found = false;
				uint index = 1;
				while (found || !(*nn.Layers)[index].Next.has_value())
				{
					found = &((*nn.Layers)[index]) == &*CurrentLayer.value();
					if (!found) index++; else break;
				}
				auto PL = dynamic_cast<Layer&>((*nn.Layers)[index - 1]);
				auto CL = dynamic_cast<Layer&>((*nn.Layers)[index]);
				auto NL = dynamic_cast<Layer&>((*nn.Layers)[index + 1]);

				//if (layer == nn.LayerCount - 1)
				if (!NextLayer.has_value())
				{
					ActivateBack(*CL.NeuronInputs, *CL.NeuronOutputs, *CL.Activation.value());
					*CL.Error = (*nn.Target - *nn.Output);
					*CL.Error *= *CL.NeuronInputs;
					MatrixType TempError = CL.Error->Average();
					TempMeanSquareError += TempError;
				}
				else
				{
					ActivateBack(*CL.NeuronInputs, *CL.NeuronOutputs, *CL.Activation.value());
					*CL.Error = (NL.Error->Transpose() * *NL.Weight).Transpose();
					NL.Error->Transpose(); // switch back to normal
					CL.Error->Transpose();
					*CL.Error *= *CL.NeuronInputs;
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