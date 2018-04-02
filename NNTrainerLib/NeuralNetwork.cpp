//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "NeuralNetwork.h"
#include <exception>
#include <stdexcept>

#pragma hdrstop

//---------------------------------------------------------------------------
NeuralNetwork::NeuralNetwork(const Matrix &params)
{
	try
	{
		Weight = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		WeightGradient = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		WeightUpdate = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		Bias = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		BiasGradient = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		BiasUpdate = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		PreviousWeightGradient = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		PreviousWeightUpdate = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		MetaWeightGradient = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		PreviousBiasGradient = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		PreviousBiasUpdate = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		MetaBiasGradient = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		InputNeurons = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		OutputNeurons = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		Error = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));

		WeightDecision = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		WeightUpdatePositive = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		WeightUpdateZero = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		WeightUpdateNegative = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		MetaWeightGradientPositive = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		MetaWeightGradientZero = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		MetaWeightGradientNegative = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		BiasDecision = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		BiasUpdatePositive = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		BiasUpdateZero = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		BiasUpdateNegative = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		MetaBiasGradientPositive = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		MetaBiasGradientZero = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));
		MetaBiasGradientNegative = make_shared<vector<shared_ptr<Matrix>>>(vector<shared_ptr<Matrix>>((size_t)MAX_LAYERS));

		Layers = params.Columns;
		for (unsigned int layer = 1; layer < Layers; layer++)
		{
			(*InputNeurons)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1) );
			(*OutputNeurons)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1) );
			(*Bias)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*BiasGradient)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*BiasUpdate)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*PreviousBiasGradient)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*PreviousBiasUpdate)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*MetaBiasGradient)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));

			(*BiasDecision)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*BiasUpdatePositive)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*BiasUpdateZero)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*BiasUpdateNegative)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*MetaBiasGradientPositive)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*MetaBiasGradientZero)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));
			(*MetaBiasGradientNegative)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));

			(*Weight)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*WeightGradient)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*WeightUpdate)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*PreviousWeightGradient)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*PreviousWeightUpdate)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*MetaWeightGradient)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));

			(*WeightDecision)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*WeightUpdatePositive)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*WeightUpdateZero)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*WeightUpdateNegative)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*MetaWeightGradientPositive)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*MetaWeightGradientZero)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));
			(*MetaWeightGradientNegative)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), params.Get(1, layer)));

			(*Error)[layer] = make_shared<Matrix>(Matrix(params.Get(1, layer + 1), 1));

			*(*InputNeurons)[layer] = 0.0;
			*(*OutputNeurons)[layer] = 0.0;
			(*Bias)[layer]->Rand(-0.5, 0.5);
			*(*BiasGradient)[layer] = 0.0;
			*(*BiasUpdate)[layer] = 0.0;
			*(*PreviousBiasGradient)[layer] = 0.0;
			*(*PreviousBiasUpdate)[layer] = 0.0;
			*(*MetaBiasGradient)[layer] = 0.1;

			*(*BiasDecision)[layer] = 0.0;
			*(*BiasUpdatePositive)[layer] = 0.0;
			*(*BiasUpdateZero)[layer] = 0.0;
			*(*BiasUpdateNegative)[layer] = 0.0;
			*(*MetaBiasGradientPositive)[layer] = 0.0;
			*(*MetaBiasGradientZero)[layer] = 0.0;
			*(*MetaBiasGradientNegative)[layer] = 0.0;

			(*Weight)[layer]->Rand(-0.5, 0.5);
			*(*WeightGradient)[layer] = 0.0;
			*(*WeightUpdate)[layer] = 0.0;
			*(*PreviousWeightGradient)[layer] = 0.0;
			*(*PreviousWeightUpdate)[layer] = 0.0;
			*(*MetaWeightGradient)[layer] = 0.1;

			*(*WeightDecision)[layer] = 0.0;
			*(*WeightUpdatePositive)[layer] = 0.0;
			*(*WeightUpdateZero)[layer] = 0.0;
			*(*WeightUpdateNegative)[layer] = 0.0;
			*(*MetaWeightGradientPositive)[layer] = 0.0;
			*(*MetaWeightGradientZero)[layer] = 0.0;
			*(*MetaWeightGradientNegative)[layer] = 0.0;

			*(*Error)[layer] = 0.0;
		}
		InBounds = make_shared<Matrix>(Matrix(params.Get(1, 1), 2));
		OutBounds = make_shared<Matrix>(Matrix(params.Get(1, Layers), 2));
		(*OutputNeurons)[0] = make_shared<Matrix>(Matrix(params.Get(1, 1), 1));
		*(*OutputNeurons)[0] = 0.0;
		Input = (*OutputNeurons)[0];
		TestInput = (*OutputNeurons)[0];
		Output = make_shared<Matrix>(Matrix(params.Get(1, Layers), 1));
		Target = make_shared<Matrix>(Matrix(params.Get(1, Layers), 1));
		TestOutput = make_shared<Matrix>(Matrix(params.Get(1, Layers), 1));
		TestTarget = make_shared<Matrix>(Matrix(params.Get(1, Layers), 1));
		*Output = 0.0;
		*Target = 0.0;
		*TestOutput = 0.0;
		*TestTarget = 0.0;
		RPropUpdateIncrement = 1.2;
		RPropUpdateDecrement = 0.5;
		RPropMaxUpdate = 50;
		RPropMinUpdate = 0.000001;
		MeanSquareError = 0.0;
		TestMeanSquareError = 0.0;
		TempMeanSquareError = 0.0;
		Iteration = 0.0;
		TestSetRatio = 0;
		TestingFrequency = 0;
		Connections = 0;
	}
	catch (const int e)
	{
		exit(e);
	}
}

NeuralNetwork::~NeuralNetwork()
{
	try
	{
	}
	catch (const int e)
	{
		exit(e);
	}
}
///////////////////////////////////////////////////////////////////////////////
// Activation Function
//
Matrix NeuralNetwork::ActivateForward(Matrix In)
{
	Matrix Out(In.Rows, In.Columns);
	try
	{
		for (unsigned int index = 1; index <= In.Rows; index++)
			Out.Set(index, 1, tanh(0.5 * In.Get(index, 1)));
	}
	catch (const int e)
	{
		exit(e);
	}
	return Out;
}
///////////////////////////////////////////////////////////////////////////////
// Derivative of Activation Function
//
Matrix NeuralNetwork::ActivateBack(Matrix Out)
{
	Matrix In(Out.Rows, Out.Columns);
	try
	{
		long double temp_neuron;
		for (unsigned int index = 1; index <= Out.Rows; index++)
		{
			temp_neuron = Out.Get(index, 1);
			In.Set(index, 1, 0.5 * (1.0 - temp_neuron*temp_neuron));
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return In;
}
///////////////////////////////////////////////////////////////////////////////
// Forward Propagation
//
void NeuralNetwork::PropagateForward(void)
{
	try
	{
		for (unsigned int layer = 1; layer < Layers; layer++)
		{
			*(*InputNeurons)[layer] = (*((*Weight)[layer]) * *(*OutputNeurons)[layer - 1] + *(*Bias)[layer]);
			*(*OutputNeurons)[layer] = (ActivateForward(*(*InputNeurons)[layer]));
		}
		*Output = *(*OutputNeurons)[Layers - 1];
	}
	catch (const int e)
	{
		exit(e);
	}
}
///////////////////////////////////////////////////////////////////////////////
// Backpropagation
//
void NeuralNetwork::PropagateBack(void)
{
	try
	{
		for (unsigned int layer = Layers - 1; layer >= 1; layer--)
		{
			if (layer == Layers - 1)
			{
				//      *Output = Neuron_out[layer];
				*(*InputNeurons)[layer] = ActivateBack(*(*OutputNeurons)[layer]);
				*(*Error)[layer] = *Target - *Output;
				*(*Error)[layer] *= *(*InputNeurons)[layer];
				MatrixType TempError = (*Error)[layer]->Average();
				TempMeanSquareError += TempError;
			}
			else
			{
				*(*InputNeurons)[layer] = (ActivateBack(*(*OutputNeurons)[layer]));
				*(*Error)[layer] = ((*Error)[layer + 1]->Transpose() * *(*Weight)[layer + 1]).Transpose();
				*(*Error)[layer] *= *(*InputNeurons)[layer];
			}
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
///////////////////////////////////////////////////////////////////////////////
// Get the testing error
//
void NeuralNetwork::Test(void)
{
	try
	{
		for (unsigned int VectorIndex = 1; VectorIndex <= TestInputData->Columns; VectorIndex++)
		{
			*TestInput = TestInputData->GetColumn(VectorIndex);
			*TestTarget = TestTargetData->GetColumn(VectorIndex);
			*(*OutputNeurons)[0] = *TestInput;
			for (unsigned int layer = 1; layer < Layers; layer++)
			{
				*(*InputNeurons)[layer] = (*(*Weight)[layer] * *(*OutputNeurons)[layer - 1] + *(*Bias)[layer]);
				*(*OutputNeurons)[layer] = (ActivateForward(*(*InputNeurons)[layer]));
				Connections += ((*Weight)[layer]->Rows * (*Weight)[layer]->Columns);
			}
			*(*InputNeurons)[Layers - 1] = ActivateBack(*(*OutputNeurons)[Layers - 1]);
			*TestOutput = *(*OutputNeurons)[Layers - 1];
			*(*Error)[Layers - 1] = (*TestTarget - *TestOutput);
			*(*Error)[Layers - 1] *= *(*InputNeurons)[Layers - 1];
			MatrixType TempError = (*Error)[Layers - 1]->Average();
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
void NeuralNetwork::GetSummedGradient(void)
{
	try
	{
		for (unsigned int VectorIndex = 1; VectorIndex <= InputData->Columns; VectorIndex++)
		{
			*Input = InputData->GetColumn(VectorIndex);
			*Target = TargetData->GetColumn(VectorIndex);
			PropagateForward();
			OutputData->SetColumn(*Output, VectorIndex);
			PropagateBack();
			for (unsigned int layer = 1; layer < Layers; layer++)
			{
				*(*WeightGradient)[layer] += (*(*Error)[layer] * ((*OutputNeurons)[layer - 1]->Transpose()));
				*(*BiasGradient)[layer] += *(*Error)[layer];
				Connections += ((*WeightGradient)[layer]->Rows * (*WeightGradient)[layer]->Columns);
			}
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
///////////////////////////////////////////////////////////////////////////////
// The RProp algorithm for all weights and biases
//
void NeuralNetwork::Learn(void)
{
	try
	{
		Matrix *Temp;
		if (TestSetRatio != 0)
		{
			if ((Iteration % TestingFrequency) == 0)
			{
				TempMeanSquareError = 0;
				Test();
				TestMeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)TestInputData->Columns);
			}
		}
		TempMeanSquareError = 0;
		GetSummedGradient();
		MeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)InputData->Columns);
		Iteration++;

		for (unsigned int layer = 1; layer < Layers; layer++)
		{
			//	WEIGHTS
			//	Product of current and previous gradients. Only their sign matters.
			*(*WeightDecision)[layer] = (*WeightGradient)[layer]->Signum();
			*(*WeightDecision)[layer] *= (*PreviousWeightGradient)[layer]->Signum();
			//	Separate the decision matrix by the sign of its content.
			//	This step is instead of the three "if" conditions.
			(*WeightDecision)[layer]->SeparateBySign(*(*WeightUpdateNegative)[layer], *(*WeightUpdateZero)[layer], *(*WeightUpdatePositive)[layer]);
			(*WeightDecision)[layer]->SeparateBySign(*(*MetaWeightGradientNegative)[layer], *(*MetaWeightGradientZero)[layer], *(*MetaWeightGradientPositive)[layer]);
			//	Determine the MetaGradient in the case of positive decision values.
			//	This happens if the current step didn't change the sign of the gradient.
			*(*MetaWeightGradientPositive)[layer] *= *(*MetaWeightGradient)[layer] * RPropUpdateIncrement;
			*(*MetaWeightGradientPositive)[layer] = (*MetaWeightGradientPositive)[layer]->MinimumWhereNotZero(*(*MetaWeightGradientPositive)[layer], RPropMaxUpdate);
			//	Determine the MetaGradient in the case of zero decision values.
			//	This happens if the previous step changed the sign of the gradient.
			*(*MetaWeightGradientZero)[layer] *= *(*MetaWeightGradient)[layer];
			//	Determine the MetaGradient in the case of negative decision values.
			//	This happens if the current step changed the sign of the gradient.
			*(*MetaWeightGradientNegative)[layer] *= (*(*MetaWeightGradient)[layer] * RPropUpdateDecrement);
			*(*MetaWeightGradientNegative)[layer] = ((*MetaWeightGradientNegative)[layer]->MaximumWhereNotZero(*(*MetaWeightGradientNegative)[layer], RPropMinUpdate));
			//	Determine the WeightUpdate in the case of positive decision values.
			//	This happens if the current step didn't change the sign of the gradient.
			*(*WeightUpdatePositive)[layer] *= ((*WeightGradient)[layer]->Signum());
			*(*WeightUpdatePositive)[layer] *= *(*MetaWeightGradientPositive)[layer];
			//	Determine the WeightUpdate in the case of zero decision values.
			//	This happens if the previous step changed the sign of the gradient.
			*(*WeightUpdateZero)[layer] *= ((*WeightGradient)[layer]->Signum());
			*(*WeightUpdateZero)[layer] *= *(*MetaWeightGradientZero)[layer];
			//	Determine the WeightUpdate in the case of negative decision values.
			//	This happens if the current step changed the sign of the gradient.
			*(*WeightUpdateNegative)[layer] *= -*(*PreviousWeightUpdate)[layer];
			//	Change the negative gradient values  to zero.
			(*WeightGradient)[layer]->Mask(*(*WeightDecision)[layer]);
			//	Conjoin the three matrices to one. This is the same step as adding them
			//	together, but this function uses four copy constructors less.
			(*MetaWeightGradient)[layer]->ConjoinBySign(*(*MetaWeightGradientPositive)[layer], *(*MetaWeightGradientZero)[layer], *(*MetaWeightGradientNegative)[layer]);
			(*WeightUpdate)[layer]->ConjoinBySign(*(*WeightUpdatePositive)[layer], *(*WeightUpdateZero)[layer], *(*WeightUpdateNegative)[layer]);
			//	Update the actual weights by the weight update.
			*(*Weight)[layer] += *(*WeightUpdate)[layer];
			//	Set Previous Update and the Previous Gradient matrices.
			*(*PreviousWeightUpdate)[layer] = *(*WeightUpdate)[layer];
			*(*PreviousWeightGradient)[layer] = *(*WeightGradient)[layer];
			//	Set the gradient matrix to zero.
			*(*WeightGradient)[layer] = 0.0;

			//	BIASES
			//	The method of deterrmining biases is completely the same as in the
			//  case of weights.
			*(*BiasDecision)[layer] = (*BiasGradient)[layer]->Signum();
			*(*BiasDecision)[layer] *= (*PreviousBiasGradient)[layer]->Signum();

			(*BiasDecision)[layer]->SeparateBySign(*(*BiasUpdateNegative)[layer], *(*BiasUpdateZero)[layer], *(*BiasUpdatePositive)[layer]);
			(*BiasDecision)[layer]->SeparateBySign(*(*MetaBiasGradientNegative)[layer], *(*MetaBiasGradientZero)[layer], *(*MetaBiasGradientPositive)[layer]);

			*(*MetaBiasGradientPositive)[layer] *= (*(*MetaBiasGradient)[layer] * RPropUpdateIncrement);
			*(*MetaBiasGradientPositive)[layer] = ((*MetaBiasGradientPositive)[layer]->MinimumWhereNotZero(*(*MetaBiasGradientPositive)[layer], RPropMaxUpdate));

			*(*MetaBiasGradientZero)[layer] *= *(*MetaBiasGradient)[layer];

			*(*MetaBiasGradientNegative)[layer] *= (*(*MetaBiasGradient)[layer] * RPropUpdateDecrement);
			*(*MetaBiasGradientNegative)[layer] = ((*MetaBiasGradientNegative)[layer]->MaximumWhereNotZero(*(*MetaBiasGradientNegative)[layer], RPropMinUpdate));

			*(*BiasUpdatePositive)[layer] *= ((*BiasGradient)[layer]->Signum());
			*(*BiasUpdatePositive)[layer] *= *(*MetaBiasGradientPositive)[layer];

			*(*BiasUpdateZero)[layer] *= ((*BiasGradient)[layer]->Signum());
			*(*BiasUpdateZero)[layer] *= *(*MetaBiasGradientZero)[layer];

			*(*BiasUpdateNegative)[layer] *= -*(*PreviousBiasUpdate)[layer];

			(*BiasGradient)[layer]->Mask(*(*BiasDecision)[layer]);

			(*MetaBiasGradient)[layer]->ConjoinBySign(*(*MetaBiasGradientPositive)[layer], *(*MetaBiasGradientZero)[layer], *(*MetaBiasGradientNegative)[layer]);
			(*BiasUpdate)[layer]->ConjoinBySign(*(*BiasUpdatePositive)[layer], *(*BiasUpdateZero)[layer], *(*BiasUpdateNegative)[layer]);

			*(*Bias)[layer] += *(*BiasUpdate)[layer];

			*(*PreviousBiasUpdate)[layer] = *(*BiasUpdate)[layer];
			*(*PreviousBiasGradient)[layer] = *(*BiasGradient)[layer];
			*(*BiasGradient)[layer] = 0.0;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}

