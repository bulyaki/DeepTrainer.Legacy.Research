//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "CNeuralNetwork.h"
#include <time.h>
#include <exception>
#include <stdexcept>
#include <iterator>
#include <iostream>

#pragma hdrstop

void CNeuralNetwork::InitializeLayers(unsigned int inputCount, unsigned int outputCount)
{
	// Outputs start with zero index because the input vectors are represented
	// as the outputs of the 0th layer.
	NeuronOutputs = LayerParameterCollection::Create(0);

	// All other parameters are indexed from 1
	NeuronInputs = LayerParameterCollection::Create(1);
	Weight = LayerParameterCollection::Create(1);
	WeightGradient = LayerParameterCollection::Create(1);
	WeightUpdate = LayerParameterCollection::Create(1);
	Bias = LayerParameterCollection::Create(1);
	BiasGradient = LayerParameterCollection::Create(1);
	BiasUpdate = LayerParameterCollection::Create(1);
	PreviousWeightGradient = LayerParameterCollection::Create(1);
	PreviousWeightUpdate = LayerParameterCollection::Create(1);
	MetaWeightGradient = LayerParameterCollection::Create(1);
	PreviousBiasGradient = LayerParameterCollection::Create(1);
	PreviousBiasUpdate = LayerParameterCollection::Create(1);
	MetaBiasGradient = LayerParameterCollection::Create(1);
	Error = LayerParameterCollection::Create(1);

	WeightDecision = LayerParameterCollection::Create(1);
	WeightUpdatePositive = LayerParameterCollection::Create(1);
	WeightUpdateZero = LayerParameterCollection::Create(1);
	WeightUpdateNegative = LayerParameterCollection::Create(1);
	MetaWeightGradientPositive = LayerParameterCollection::Create(1);
	MetaWeightGradientZero = LayerParameterCollection::Create(1);
	MetaWeightGradientNegative = LayerParameterCollection::Create(1);
	BiasDecision = LayerParameterCollection::Create(1);
	BiasUpdatePositive = LayerParameterCollection::Create(1);
	BiasUpdateZero = LayerParameterCollection::Create(1);
	BiasUpdateNegative = LayerParameterCollection::Create(1);
	MetaBiasGradientPositive = LayerParameterCollection::Create(1);
	MetaBiasGradientZero = LayerParameterCollection::Create(1);
	MetaBiasGradientNegative = LayerParameterCollection::Create(1);

	InBounds = make_shared<CMatrix>(CMatrix(inputCount, 2));
	OutBounds = make_shared<CMatrix>(CMatrix(outputCount, 2));
	Output = make_shared<CMatrix>(CMatrix(outputCount, 1));
	Target = make_shared<CMatrix>(CMatrix(outputCount, 1));
	TestOutput = make_shared<CMatrix>(CMatrix(outputCount, 1));
	TestTarget = make_shared<CMatrix>(CMatrix(outputCount, 1));
}

CNeuralNetwork::CNeuralNetwork(const CNeuralNetwork &other)
{
	*this = other;
}

CNeuralNetwork::CNeuralNetwork(CNeuralNetwork &&other)
{
	*this = other;
}

CNeuralNetwork& CNeuralNetwork::operator=(const CNeuralNetwork& other)
{
	if (this != &other)
	{
		LayerCount = other.LayerCount;
		NeuronCounts.clear();
		for (int i = 0; i < LayerCount; i++)
		{
			NeuronCounts.push_back(other.NeuronCounts[i]);
		}

		InputCount = NeuronCounts[0];
		OutputCount = NeuronCounts[NeuronCounts.size() - 1];

		InitializeLayers(InputCount, OutputCount);
		NeuronOutputs.AddLayerParameterVector(InputCount);

		for (unsigned int layer = 1; layer < LayerCount; layer++)
		{
			NeuronInputs.AddLayerParameterVector(other.NeuronInputs[layer]);
			NeuronOutputs.AddLayerParameterVector(other.NeuronOutputs[layer]);
			Bias.AddLayerParameterVector(other.Bias[layer]);
			BiasGradient.AddLayerParameterVector(other.BiasGradient[layer]);
			BiasUpdate.AddLayerParameterVector(other.BiasUpdate[layer]);
			PreviousBiasGradient.AddLayerParameterVector(other.PreviousBiasGradient[layer]);
			PreviousBiasUpdate.AddLayerParameterVector(other.PreviousBiasUpdate[layer]);
			MetaBiasGradient.AddLayerParameterVector(other.MetaBiasGradient[layer]);

			BiasDecision.AddLayerParameterVector(other.BiasDecision[layer]);
			BiasUpdatePositive.AddLayerParameterVector(other.BiasUpdatePositive[layer]);
			BiasUpdateZero.AddLayerParameterVector(other.BiasUpdateZero[layer]);
			BiasUpdateNegative.AddLayerParameterVector(other.BiasUpdateNegative[layer]);
			MetaBiasGradientPositive.AddLayerParameterVector(other.MetaBiasGradientPositive[layer]);
			MetaBiasGradientZero.AddLayerParameterVector(other.MetaBiasGradientZero[layer]);
			MetaBiasGradientNegative.AddLayerParameterVector(other.MetaBiasGradientNegative[layer]);
			Error.AddLayerParameterVector(other.Error[layer]);

			Weight.AddLayerParameterMatrix(other.Weight[layer]);
			WeightGradient.AddLayerParameterMatrix(other.WeightGradient[layer]);
			WeightUpdate.AddLayerParameterMatrix(other.WeightUpdate[layer]);
			PreviousWeightGradient.AddLayerParameterMatrix(other.PreviousWeightGradient[layer]);
			PreviousWeightUpdate.AddLayerParameterMatrix(other.PreviousWeightUpdate[layer]);
			MetaWeightGradient.AddLayerParameterMatrix(other.MetaWeightGradient[layer]);

			WeightDecision.AddLayerParameterMatrix(other.WeightDecision[layer]);
			WeightUpdatePositive.AddLayerParameterMatrix(other.WeightUpdatePositive[layer]);
			WeightUpdateZero.AddLayerParameterMatrix(other.WeightUpdateZero[layer]);
			WeightUpdateNegative.AddLayerParameterMatrix(other.WeightUpdateNegative[layer]);
			MetaWeightGradientPositive.AddLayerParameterMatrix(other.MetaWeightGradientPositive[layer]);
			MetaWeightGradientZero.AddLayerParameterMatrix(other.MetaWeightGradientZero[layer]);
			MetaWeightGradientNegative.AddLayerParameterMatrix(other.MetaWeightGradientNegative[layer]);
		}

		NetworkInput = NeuronOutputs.Share(0);
		NetworkTestInput = NeuronOutputs.Share(0);
		*Output = *other.Output;
		*Target = *other.Target;
		*TestOutput = *other.TestOutput;
		*TestTarget = *other.TestTarget;
		RPropUpdateIncrement = other.RPropUpdateIncrement;
		RPropUpdateDecrement = other.RPropUpdateDecrement;
		RPropMaxUpdate = other.RPropMaxUpdate;
		RPropMinUpdate = other.RPropMinUpdate;
		MeanSquareError = other.MeanSquareError;
		TestMeanSquareError = other.TestMeanSquareError;
		TempMeanSquareError = other.TempMeanSquareError;
		Iteration = other.Iteration;
		TestSetRatio = other.TestSetRatio;
		TestingFrequency = other.TestingFrequency;
		Connections = other.Connections;

	}
	return *this;
}

CNeuralNetwork& CNeuralNetwork::operator=(CNeuralNetwork&& other)
{
	if (this != &other)
	{
		LayerCount = other.LayerCount;
		NeuronCounts.clear();
		for (int i = 0; i < LayerCount; i++)
		{
			NeuronCounts.push_back(other.NeuronCounts[i]);
		}

		InputCount = NeuronCounts[0];
		OutputCount = NeuronCounts[NeuronCounts.size() - 1];

		InitializeLayers(InputCount, OutputCount);
		NeuronOutputs.AddLayerParameterVector(InputCount);

		for (unsigned int layer = 1; layer < LayerCount; layer++)
		{
			NeuronInputs.AddLayerParameterVector(other.NeuronInputs[layer]);
			NeuronOutputs.AddLayerParameterVector(other.NeuronOutputs[layer]);
			Bias.AddLayerParameterVector(other.Bias[layer]);
			BiasGradient.AddLayerParameterVector(other.BiasGradient[layer]);
			BiasUpdate.AddLayerParameterVector(other.BiasUpdate[layer]);
			PreviousBiasGradient.AddLayerParameterVector(other.PreviousBiasGradient[layer]);
			PreviousBiasUpdate.AddLayerParameterVector(other.PreviousBiasUpdate[layer]);
			MetaBiasGradient.AddLayerParameterVector(other.MetaBiasGradient[layer]);

			BiasDecision.AddLayerParameterVector(other.BiasDecision[layer]);
			BiasUpdatePositive.AddLayerParameterVector(other.BiasUpdatePositive[layer]);
			BiasUpdateZero.AddLayerParameterVector(other.BiasUpdateZero[layer]);
			BiasUpdateNegative.AddLayerParameterVector(other.BiasUpdateNegative[layer]);
			MetaBiasGradientPositive.AddLayerParameterVector(other.MetaBiasGradientPositive[layer]);
			MetaBiasGradientZero.AddLayerParameterVector(other.MetaBiasGradientZero[layer]);
			MetaBiasGradientNegative.AddLayerParameterVector(other.MetaBiasGradientNegative[layer]);
			Error.AddLayerParameterVector(other.Error[layer]);

			Weight.AddLayerParameterMatrix(other.Weight[layer]);
			WeightGradient.AddLayerParameterMatrix(other.WeightGradient[layer]);
			WeightUpdate.AddLayerParameterMatrix(other.WeightUpdate[layer]);
			PreviousWeightGradient.AddLayerParameterMatrix(other.PreviousWeightGradient[layer]);
			PreviousWeightUpdate.AddLayerParameterMatrix(other.PreviousWeightUpdate[layer]);
			MetaWeightGradient.AddLayerParameterMatrix(other.MetaWeightGradient[layer]);

			WeightDecision.AddLayerParameterMatrix(other.WeightDecision[layer]);
			WeightUpdatePositive.AddLayerParameterMatrix(other.WeightUpdatePositive[layer]);
			WeightUpdateZero.AddLayerParameterMatrix(other.WeightUpdateZero[layer]);
			WeightUpdateNegative.AddLayerParameterMatrix(other.WeightUpdateNegative[layer]);
			MetaWeightGradientPositive.AddLayerParameterMatrix(other.MetaWeightGradientPositive[layer]);
			MetaWeightGradientZero.AddLayerParameterMatrix(other.MetaWeightGradientZero[layer]);
			MetaWeightGradientNegative.AddLayerParameterMatrix(other.MetaWeightGradientNegative[layer]);
		}

		NetworkInput = NeuronOutputs.Share(0);
		NetworkTestInput = NeuronOutputs.Share(0);
		*Output = *other.Output;
		*Target = *other.Target;
		*TestOutput = *other.TestOutput;
		*TestTarget = *other.TestTarget;
		RPropUpdateIncrement = other.RPropUpdateIncrement;
		RPropUpdateDecrement = other.RPropUpdateDecrement;
		RPropMaxUpdate = other.RPropMaxUpdate;
		RPropMinUpdate = other.RPropMinUpdate;
		MeanSquareError = other.MeanSquareError;
		TestMeanSquareError = other.TestMeanSquareError;
		TempMeanSquareError = other.TempMeanSquareError;
		Iteration = other.Iteration;
		TestSetRatio = other.TestSetRatio;
		TestingFrequency = other.TestingFrequency;
		Connections = other.Connections;

		other.NeuronCounts.clear();
	}
	return *this;
}

CNeuralNetwork::CNeuralNetwork(const vector<unsigned int> &layers)
{
	try
	{
		LayerCount = layers.size();
		if (LayerCount < 3)
		{
			throw invalid_argument("Minimum number of hidden layers is 1, vector must have a minimal size of 3");
		}

		for (int i = 0; i < LayerCount; i++)
		{
			NeuronCounts.push_back(layers[i]);
		}

		InputCount = layers[0];
		OutputCount = layers[layers.size() - 1];

		InitializeLayers(InputCount, OutputCount);
		NeuronOutputs.AddLayerParameterVector(InputCount);

		for (unsigned int layer = 1; layer < LayerCount; layer++)
		{
			NeuronInputs.AddLayerParameterVector(layers[layer]);
			NeuronOutputs.AddLayerParameterVector(layers[layer]);
			Bias.AddLayerParameterVector(layers[layer]);
			BiasGradient.AddLayerParameterVector(layers[layer]);
			BiasUpdate.AddLayerParameterVector(layers[layer]);
			PreviousBiasGradient.AddLayerParameterVector(layers[layer]);
			PreviousBiasUpdate.AddLayerParameterVector(layers[layer]);
			MetaBiasGradient.AddLayerParameterVector(layers[layer]);

			BiasDecision.AddLayerParameterVector(layers[layer]);
			BiasUpdatePositive.AddLayerParameterVector(layers[layer]);
			BiasUpdateZero.AddLayerParameterVector(layers[layer]);
			BiasUpdateNegative.AddLayerParameterVector(layers[layer]);
			MetaBiasGradientPositive.AddLayerParameterVector(layers[layer]);
			MetaBiasGradientZero.AddLayerParameterVector(layers[layer]);
			MetaBiasGradientNegative.AddLayerParameterVector(layers[layer]);
			Error.AddLayerParameterVector(layers[layer]);

			if (layer == 1)
			{
				Weight.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				WeightGradient.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				WeightUpdate.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				PreviousWeightGradient.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				PreviousWeightUpdate.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				MetaWeightGradient.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);

				WeightDecision.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				WeightUpdatePositive.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				WeightUpdateZero.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				WeightUpdateNegative.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				MetaWeightGradientPositive.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				MetaWeightGradientZero.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
				MetaWeightGradientNegative.AddLayerParameterMatrix(layers[layer], layers[layer - 1]);
			}
			else
			{
				Weight.AddLayerParameterMatrix(layers[layer]);
				WeightGradient.AddLayerParameterMatrix(layers[layer]);
				WeightUpdate.AddLayerParameterMatrix(layers[layer]);
				PreviousWeightGradient.AddLayerParameterMatrix(layers[layer]);
				PreviousWeightUpdate.AddLayerParameterMatrix(layers[layer]);
				MetaWeightGradient.AddLayerParameterMatrix(layers[layer]);

				WeightDecision.AddLayerParameterMatrix(layers[layer]);
				WeightUpdatePositive.AddLayerParameterMatrix(layers[layer]);
				WeightUpdateZero.AddLayerParameterMatrix(layers[layer]);
				WeightUpdateNegative.AddLayerParameterMatrix(layers[layer]);
				MetaWeightGradientPositive.AddLayerParameterMatrix(layers[layer]);
				MetaWeightGradientZero.AddLayerParameterMatrix(layers[layer]);
				MetaWeightGradientNegative.AddLayerParameterMatrix(layers[layer]);
			}

			NeuronInputs[layer] = 0.0;
			NeuronOutputs[layer] = 0.0;
			Bias[layer].Rand(-0.5, 0.5);
			BiasGradient[layer] = 0.0;
			BiasUpdate[layer] = 0.0;
			PreviousBiasGradient[layer].Rand(-0.5, 0.5);
			PreviousBiasUpdate[layer] = 0.0;
			MetaBiasGradient[layer] = 0.1;

			BiasDecision[layer] = 0.0;
			BiasUpdatePositive[layer] = 0.0;
			BiasUpdateZero[layer] = 0.0;
			BiasUpdateNegative[layer] = 0.0;
			MetaBiasGradientPositive[layer] = 0.0;
			MetaBiasGradientZero[layer] = 0.0;
			MetaBiasGradientNegative[layer] = 0.0;

			Weight[layer].Rand(-0.5, 0.5);
			WeightGradient[layer] = 0.0;
			WeightUpdate[layer] = 0.0;
			PreviousWeightGradient[layer].Rand(-0.5, 0.5);
			PreviousWeightUpdate[layer] = 0.0;
			MetaWeightGradient[layer] = 0.1;

			WeightDecision[layer] = 0.0;
			WeightUpdatePositive[layer] = 0.0;
			WeightUpdateZero[layer] = 0.0;
			WeightUpdateNegative[layer] = 0.0;
			MetaWeightGradientPositive[layer] = 0.0;
			MetaWeightGradientZero[layer] = 0.0;
			MetaWeightGradientNegative[layer] = 0.0;

			Error[layer] = 0.0;
		}

		InBounds = make_shared<CMatrix>(CMatrix(InputCount, 2));
		OutBounds = make_shared<CMatrix>(CMatrix(OutputCount, 2));

		NeuronOutputs[0] = 0.0;
		NetworkInput = NeuronOutputs.Share(0);
		NetworkTestInput = NeuronOutputs.Share(0);
		Output = make_shared<CMatrix>(CMatrix(OutputCount, 1));
		Target = make_shared<CMatrix>(CMatrix(OutputCount, 1));
		TestOutput = make_shared<CMatrix>(CMatrix(OutputCount, 1));
		TestTarget = make_shared<CMatrix>(CMatrix(OutputCount, 1));
		*Output = 0.0;
		*Target = 0.0;
		*TestOutput = 0.0;
		*TestTarget = 0.0;
		RPropUpdateIncrement = 1.2;
		RPropUpdateDecrement = 0.5;
		RPropMaxUpdate = 50.0;
		RPropMinUpdate = 0.000001;
		MeanSquareError = 0.0;
		TestMeanSquareError = 0.0;
		TempMeanSquareError = 0.0;
		Iteration = 0;
		TestSetRatio = 0;
		TestingFrequency = 0;
		Connections = 0;
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

CNeuralNetwork::~CNeuralNetwork()
{
	try
	{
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
CMatrix CNeuralNetwork::ActivateForward(const IMatrix &In)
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
CMatrix CNeuralNetwork::ActivateBack(const IMatrix &Out)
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
// Forward Propagation
//
void CNeuralNetwork::PropagateForward(void)
{
	try
	{
		for (unsigned int layer = 1; layer < LayerCount; layer++)
		{
			NeuronInputs[layer] = Weight[layer] * NeuronOutputs[layer - 1];
			NeuronInputs[layer] += Bias[layer];
			NeuronOutputs[layer] = ActivateForward(NeuronInputs[layer]);
		}
		*Output = NeuronOutputs[LayerCount - 1];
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
void CNeuralNetwork::PropagateBack(void)
{
	try
	{
		for (unsigned int layer = LayerCount - 1; layer >= 1; layer--)
		{
			if (layer == LayerCount - 1)
			{
				NeuronInputs[layer] = ActivateBack(NeuronOutputs[layer]);
				Error[layer] = (*Target - *Output);
				Error[layer] *= NeuronInputs[layer];
				MatrixType TempError = Error[layer].Average();
				TempMeanSquareError += TempError;
			}
			else
			{
				NeuronInputs[layer] = ActivateBack(NeuronOutputs[layer]);
				Error[layer] = (Error[layer + 1].Transpose() * Weight[layer + 1]).Transpose();
				Error[layer + 1].Transpose(); // switch back to normal
				Error[layer].Transpose();
				Error[layer] *= NeuronInputs[layer];
			}
		}
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Get the testing error
//
void CNeuralNetwork::Test(void)
{
	try
	{
		for (unsigned int VectorIndex = 0; VectorIndex < TestInputData->GetColumns(); VectorIndex++)
		{
			*NetworkTestInput = TestInputData->GetColumn(VectorIndex);
			*TestTarget = TestTargetData->GetColumn(VectorIndex);

			for (unsigned int layer = 1; layer < LayerCount; layer++)
			{
				NeuronInputs[layer] = Weight[layer] * NeuronOutputs[layer - 1];
				NeuronInputs[layer] += Bias[layer];
				NeuronOutputs[layer] = ActivateForward(NeuronInputs[layer]);
				Connections += (Weight[layer].GetRows() * Weight[layer].GetColumns());
			}
			NeuronInputs[LayerCount - 1] = ActivateBack(NeuronOutputs[LayerCount - 1]);
			*TestOutput = NeuronOutputs[LayerCount - 1];
			Error[LayerCount - 1] = (*TestTarget - *TestOutput);
			Error[LayerCount - 1] *= NeuronInputs[LayerCount - 1];
			MatrixType TempError = Error[LayerCount - 1].Average();
			TempMeanSquareError += TempError;
			TestOutputData->SetColumn(*TestOutput, VectorIndex);
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Get the gradients using batch backprop
//
void CNeuralNetwork::GetSummedGradient(void)
{
	try
	{
		for (unsigned int VectorIndex = 0; VectorIndex < InputData->GetColumns(); VectorIndex++)
		{
			*NetworkInput = InputData->GetColumn(VectorIndex);
			*Target = TargetData->GetColumn(VectorIndex);
			PropagateForward();
			OutputData->SetColumn(*Output, VectorIndex);
			
			PropagateBack();
			for (unsigned int layer = 1; layer < LayerCount; layer++)
			{
				WeightGradient[layer] += Error[layer] * NeuronOutputs[layer - 1].Transpose();
				NeuronOutputs[layer - 1].Transpose(); // switch back to normal
				BiasGradient[layer] += Error[layer];
				Connections += WeightGradient[layer].GetRows() * WeightGradient[layer].GetColumns();
			}
		}
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

///////////////////////////////////////////////////////////////////////////////
// The RProp algorithm for all weights and biases
//
void CNeuralNetwork::Learn(void)
{
	try
	{
		if (TestSetRatio != 0)
		{
			if ((Iteration % TestingFrequency) == 0)
			{
				TempMeanSquareError = 0;
				Test();
				TestMeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)TestInputData->GetColumns());
			}
		}
		TempMeanSquareError = 0;
		GetSummedGradient();
		MeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)InputData->GetColumns());
		Iteration++;
		
		for (unsigned int layer = 1; layer < LayerCount; layer++)
		{
			//	WEIGHTS
			//	Product of current and previous gradients. Only their sign matters.
			WeightDecision[layer] = WeightGradient[layer].Signum();
			WeightDecision[layer] *= PreviousWeightGradient[layer].Signum();

			//	Separate the decision matrix by the sign of its content.
			//	This step is instead of the three "if" conditions.
			WeightDecision[layer].SeparateBySign(WeightUpdateNegative[layer], WeightUpdateZero[layer], WeightUpdatePositive[layer]);
			WeightDecision[layer].SeparateBySign(MetaWeightGradientNegative[layer], MetaWeightGradientZero[layer], MetaWeightGradientPositive[layer]);

			//	Determine the MetaGradient in the case of positive decision values.
			//	This happens if the current step didn't change the sign of the gradient.
			MetaWeightGradientPositive[layer] *= (MetaWeightGradient[layer] * RPropUpdateIncrement);
			MetaWeightGradientPositive[layer] = MetaWeightGradientPositive[layer].MinimumWhereNotZero(MetaWeightGradientPositive[layer], RPropMaxUpdate);

			//	Determine the MetaGradient in the case of zero decision values.
			//	This happens if the previous step changed the sign of the gradient.
			MetaWeightGradientZero[layer] *= MetaWeightGradient[layer];

			//	Determine the MetaGradient in the case of negative decision values.
			//	This happens if the current step changed the sign of the gradient.
			MetaWeightGradientNegative[layer] *= (MetaWeightGradient[layer] * RPropUpdateDecrement);
			MetaWeightGradientNegative[layer] = MetaWeightGradientNegative[layer].MaximumWhereNotZero(MetaWeightGradientNegative[layer], RPropMinUpdate);

			//	Determine the WeightUpdate in the case of positive decision values.
			//	This happens if the current step didn't change the sign of the gradient.
			WeightUpdatePositive[layer] *= WeightGradient[layer].Signum();
			WeightUpdatePositive[layer] *= MetaWeightGradientPositive[layer];

			//	Determine the WeightUpdate in the case of zero decision values.
			//	This happens if the previous step changed the sign of the gradient.
			WeightUpdateZero[layer] *= WeightGradient[layer].Signum();
			WeightUpdateZero[layer] *= MetaWeightGradientZero[layer];

			//	Determine the WeightUpdate in the case of negative decision values.
			//	This happens if the current step changed the sign of the gradient.
			WeightUpdateNegative[layer] *= -PreviousWeightUpdate[layer];

			//	Change the negative gradient values  to zero.
			WeightGradient[layer].Mask(WeightDecision[layer]);

			//	Conjoin the three matrices to one. This is the same step as adding them
			//	together, but this function uses four copy constructors less.
			MetaWeightGradient[layer].ConjoinBySign(MetaWeightGradientPositive[layer], MetaWeightGradientZero[layer], MetaWeightGradientNegative[layer]);
			WeightUpdate[layer].ConjoinBySign(WeightUpdatePositive[layer], WeightUpdateZero[layer], WeightUpdateNegative[layer]);

			//	Update the actual weights by the weight update.
			Weight[layer] += WeightUpdate[layer];

			//	Set Previous Update and the Previous Gradient matrices.
			PreviousWeightUpdate[layer] = WeightUpdate[layer];
			PreviousWeightGradient[layer] = WeightGradient[layer];

			//	Set the gradient matrix to zero.
			WeightGradient[layer] = 0.0;

			//	BIASES
			//	The method of determining biases is completely the same as in the
			//  case of weights.
			BiasDecision[layer] = BiasGradient[layer].Signum();
			BiasDecision[layer] *= PreviousBiasGradient[layer].Signum();

			BiasDecision[layer].SeparateBySign(BiasUpdateNegative[layer], BiasUpdateZero[layer], BiasUpdatePositive[layer]);
			BiasDecision[layer].SeparateBySign(MetaBiasGradientNegative[layer], MetaBiasGradientZero[layer], MetaBiasGradientPositive[layer]);

			MetaBiasGradientPositive[layer] *= MetaBiasGradient[layer] * RPropUpdateIncrement;
			MetaBiasGradientPositive[layer] = MetaBiasGradientPositive[layer].MinimumWhereNotZero(MetaBiasGradientPositive[layer], RPropMaxUpdate);

			MetaBiasGradientZero[layer] *= MetaBiasGradient[layer];

			MetaBiasGradientNegative[layer] *= MetaBiasGradient[layer] * RPropUpdateDecrement;
			MetaBiasGradientNegative[layer] = MetaBiasGradientNegative[layer].MaximumWhereNotZero(MetaBiasGradientNegative[layer], RPropMinUpdate);

			BiasUpdatePositive[layer] *= BiasGradient[layer].Signum();
			BiasUpdatePositive[layer] *= MetaBiasGradientPositive[layer];

			BiasUpdateZero[layer] *= BiasGradient[layer].Signum();
			BiasUpdateZero[layer] *= MetaBiasGradientZero[layer];

			BiasUpdateNegative[layer] *= -PreviousBiasUpdate[layer];

			BiasGradient[layer].Mask(BiasDecision[layer]);

			MetaBiasGradient[layer].ConjoinBySign(MetaBiasGradientPositive[layer], MetaBiasGradientZero[layer], MetaBiasGradientNegative[layer]);
			BiasUpdate[layer].ConjoinBySign(BiasUpdatePositive[layer], BiasUpdateZero[layer], BiasUpdateNegative[layer]);

			Bias[layer] += BiasUpdate[layer];

			PreviousBiasUpdate[layer] = BiasUpdate[layer];
			PreviousBiasGradient[layer] = BiasGradient[layer];
			BiasGradient[layer] = 0.0;
		}
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Save the current state of the Neural Network in to a binary file
//
void CNeuralNetwork::Save(const string &filename)
{
	try
	{
		ofstream outputStream(filename, ofstream::out);
		if (outputStream)
		{
			outputStream.write((const char *)&LayerCount, sizeof(unsigned int));
			std::copy(NeuronCounts.begin(), NeuronCounts.end(), ostream_iterator<unsigned int>(outputStream));
			InBounds->Write(outputStream);
			OutBounds->Write(outputStream);
			for (unsigned int layer = 0; layer < LayerCount; layer++)
			{
				Weight[layer].Write(outputStream);
				WeightGradient[layer].Write(outputStream);
				PreviousWeightGradient[layer].Write(outputStream);
				WeightUpdate[layer].Write(outputStream);
				PreviousWeightUpdate[layer].Write(outputStream);
				MetaWeightGradient[layer].Write(outputStream);
				Bias[layer].Write(outputStream);
				BiasGradient[layer].Write(outputStream);
				PreviousBiasGradient[layer].Write(outputStream);
				BiasUpdate[layer].Write(outputStream);
				PreviousBiasUpdate[layer].Write(outputStream);
				MetaBiasGradient[layer].Write(outputStream);
			}
			outputStream.write((const char *)&RPropUpdateIncrement, sizeof(MatrixType));
			outputStream.write((const char *)&RPropUpdateDecrement, sizeof(MatrixType));
			outputStream.write((const char *)&RPropMinUpdate, sizeof(MatrixType));
			outputStream.write((const char *)&RPropMaxUpdate, sizeof(MatrixType));
			outputStream.write((const char *)&TestSetRatio, sizeof(double));
			outputStream.write((const char *)&TestingFrequency, sizeof(unsigned long));
			outputStream.write((const char *)&LearnIterations, sizeof(unsigned long));
			outputStream.write((const char *)&Iteration, sizeof(unsigned long));
			outputStream.write((const char *)&TrainingDataRowCount, sizeof(unsigned int));
			outputStream.write((const char *)&TrainingDataColumnCount, sizeof(unsigned int));
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Initialize the network from a saved state
//
void CNeuralNetwork::Load(const string &filename)
{
	try
	{
		unsigned int layers;
		ifstream inputStream(filename);
		inputStream.open(filename);
		if (inputStream.is_open())
		{
			inputStream.read((char *)&layers, sizeof(unsigned int));
			NeuronCounts.clear();
			NeuronCounts.resize(layers);
			copy(istream_iterator<MatrixType>(inputStream), istream_iterator<MatrixType>(), back_inserter(NeuronCounts));
			*this = ::CNeuralNetwork(NeuronCounts);

			InBounds->Read(inputStream);
			OutBounds->Read(inputStream);
			for (unsigned int layer = 1; layer < layers; layer++)
			{
				Weight[layer].Read(inputStream);
				WeightGradient[layer].Read(inputStream);
				PreviousWeightGradient[layer].Read(inputStream);
				WeightUpdate[layer].Read(inputStream);
				PreviousWeightUpdate[layer].Read(inputStream);
				MetaWeightGradient[layer].Read(inputStream);
				Bias[layer].Read(inputStream);
				BiasGradient[layer].Read(inputStream);
				PreviousBiasGradient[layer].Read(inputStream);
				BiasUpdate[layer].Read(inputStream);
				PreviousBiasUpdate[layer].Read(inputStream);
				MetaBiasGradient[layer].Read(inputStream);

			}
		}
		inputStream.read((char *)&(RPropUpdateIncrement), sizeof(MatrixType));
		inputStream.read((char *)&(RPropUpdateDecrement), sizeof(MatrixType));
		inputStream.read((char *)&(RPropMinUpdate), sizeof(MatrixType));
		inputStream.read((char *)&(RPropMaxUpdate), sizeof(MatrixType));
		inputStream.read((char *)&(TestSetRatio), sizeof(double));
		inputStream.read((char *)&(TestingFrequency), sizeof(unsigned long));
		inputStream.read((char *)&(LearnIterations), sizeof(unsigned long));
		inputStream.read((char *)&(Iteration), sizeof(unsigned long));
		inputStream.read((char *)&TrainingDataRowCount, sizeof(unsigned int));
		inputStream.read((char *)&TrainingDataColumnCount, sizeof(unsigned int));
	}
	catch (const int e)
	{
		exit(e);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Prepare the network for training
//
void CNeuralNetwork::Initialize(const IMatrix& loadedData)
{
	try
	{
		TrainingDataRowCount = loadedData.GetRows();
		TrainingDataColumnCount = loadedData.GetColumns();
		TestIndex.clear();
		TestIndex.resize(TrainingDataRowCount);
		TrainIndex.clear();
		TrainIndex.resize(TrainingDataRowCount);
		unsigned int inputCount = NeuronCounts[0];
		unsigned int outputCount = NeuronCounts[NeuronCounts.size() - 1];
		auto TempInputData = make_shared<CMatrix>(CMatrix(inputCount, TrainingDataRowCount));
		auto TempTargetData = make_shared<CMatrix>(CMatrix(outputCount, TrainingDataRowCount));
		for (unsigned long columns = 0; columns < TrainingDataRowCount; columns++)
		{
			for (unsigned long rows = 0; rows < inputCount; rows++)
				TempInputData->Set(rows, columns, loadedData.Get(columns, rows));
			for (unsigned long rows = 0; rows < outputCount; rows++)
				TempTargetData->Set(rows, columns, loadedData.Get(columns, inputCount + rows));
		}
		TempInputData->NormalizeRows(-0.9, 0.9, *(InBounds));
		TempTargetData->NormalizeRows(-0.9, 0.9, *(OutBounds));

		if (TestSetRatio != 0)
		{
			double Step = 100.0 / TestSetRatio;
			auto MinStep = (unsigned long)floor(Step);
			auto MaxStep = (unsigned long)ceil(Step);
			double Chance = Step - MinStep;
			double RandomNumber;
			unsigned long NextTestIndex = MaxStep;
			unsigned long TestCount = 0;
			unsigned long TrainCount = 0;

			srand((unsigned int)time(nullptr));

			for (unsigned long index = 0; index < TrainingDataRowCount; index++)
			{
				if (index == NextTestIndex)
				{
					TestIndex[TestCount] = NextTestIndex;
					RandomNumber = (((double)rand() / ((double)RAND_MAX)));
					if (RandomNumber > Chance)
					{
						NextTestIndex += MaxStep;
					}
					else
					{
						NextTestIndex += MinStep;
					}
					TestCount++;
				}
				else
				{
					TrainIndex[TrainCount] = index;
					TrainCount++;
				}
			}
			TestInputData = make_shared<CMatrix>(CMatrix(inputCount, TestCount));
			TestTargetData = make_shared<CMatrix>(CMatrix(outputCount, TestCount));
			TestOutputData = make_shared<CMatrix>(CMatrix(outputCount, TestCount));
			InputData = make_shared<CMatrix>(CMatrix(inputCount, TrainCount));
			TargetData = make_shared<CMatrix>(CMatrix(outputCount, TrainCount));
			OutputData = make_shared<CMatrix>(CMatrix(outputCount, TrainCount));
			for (unsigned long columns = 0; columns < TestCount; columns++)
			{
				for (unsigned long rows = 0; rows < inputCount; rows++)
					TestInputData->Set(rows, columns, TempInputData->Get(rows, TestIndex[columns]));
				for (unsigned long rows = 0; rows < outputCount; rows++)
					TestTargetData->Set(rows, columns, TempTargetData->Get(rows, TestIndex[columns]));
			}
			for (unsigned long columns = 0; columns < TrainCount; columns++)
			{
				for (unsigned long rows = 0; rows < inputCount; rows++)
				{
					InputData->Set(rows, columns, TempInputData->Get(rows, TrainIndex[columns]));
				}
				for (unsigned long rows = 0; rows < outputCount; rows++)
				{
					TargetData->Set(rows, columns, TempTargetData->Get(rows, TrainIndex[columns]));
				}
			}
		}
		else
		{
			InputData = make_shared<CMatrix>(CMatrix(inputCount, TrainingDataRowCount));
			TargetData = make_shared<CMatrix>(CMatrix(outputCount, TrainingDataRowCount));
			OutputData = make_shared<CMatrix>(CMatrix(outputCount, TrainingDataRowCount));
			for (unsigned long columns = 0; columns < TrainingDataRowCount; columns++)
			{
				for (unsigned long rows = 0; rows < inputCount; rows++)
				{
					InputData->Set(rows, columns, TempInputData->Get(rows, columns));
				}
				for (unsigned long rows = 0; rows < outputCount; rows++)
				{
					TargetData->Set(rows, columns, TempTargetData->Get(rows, columns));
				}
			}
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}