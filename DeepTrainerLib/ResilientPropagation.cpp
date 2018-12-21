//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "ResilientPropagation.h"
#include "Locker.h"
#include <iostream>
#include <thread>

namespace DeepTrainer
{
	CResilientPropagation::CResilientPropagation(const CNeuralNetwork &neuralNetwork)
		: CBackpropagationBase(neuralNetwork)
		, UpdateIncrement(1.2)
		, UpdateDecrement(0.5)
		, UpdateMaximum(50.0)
		, UpdateMinimum(0.000001)
	{
	}

	CResilientPropagation::CResilientPropagation(CResilientPropagation&& other)
		: CBackpropagationBase(other)
		, UpdateIncrement(move(other.UpdateIncrement))
		, UpdateDecrement(move(other.UpdateDecrement))
		, UpdateMaximum(move(other.UpdateMaximum))
		, UpdateMinimum(move(other.UpdateMinimum))
	{
	}

	CResilientPropagation::CResilientPropagation(const CResilientPropagation& other)
		: CBackpropagationBase(other)
		, UpdateIncrement(other.UpdateIncrement)
		, UpdateDecrement(other.UpdateDecrement)
		, UpdateMaximum(other.UpdateMaximum)
		, UpdateMinimum(other.UpdateMinimum)
	{
	}

	CResilientPropagation::~CResilientPropagation()
	{
	}

	CResilientPropagation& CResilientPropagation::operator=(const CResilientPropagation& other)
	{
		if (this != &other)
		{
			NeuralNetwork = other.NeuralNetwork;
			UpdateIncrement = other.UpdateIncrement;
			UpdateDecrement = other.UpdateDecrement;
			UpdateMaximum = other.UpdateMaximum;
			UpdateMinimum = other.UpdateMinimum;
			TempMeanSquareError = other.TempMeanSquareError;
			Connections = other.Connections;
		}
		return *this;
	}

	CResilientPropagation& CResilientPropagation::operator=(CResilientPropagation&& other)
	{
		if (this != &other)
		{
			NeuralNetwork = move(other.NeuralNetwork);
			UpdateIncrement = move(other.UpdateIncrement);
			UpdateDecrement = move(other.UpdateDecrement);
			UpdateMaximum = move(other.UpdateMaximum);
			UpdateMinimum = move(other.UpdateMinimum);
			Connections = move(other.Connections);
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Get the gradients using batch backprop
	//
	void CResilientPropagation::CalculateGradients()
	{
		try
		{
			auto inputDataCount = NN.InputData->GetColumns();
			for (uint VectorIndex = 0; VectorIndex < inputDataCount; VectorIndex++)
			{
				*NN.NetworkInput = NN.InputData->GetColumn(VectorIndex);
				*NN.Target = NN.TargetData->GetColumn(VectorIndex);

				PropagateForward();
				NN.OutputData->SetColumn(*NN.Output, VectorIndex);

				PropagateBack();
				for (uint layer = 1; layer < NN.LayerCount; layer++)
				{
					NN.WeightGradient[layer] += NN.Error[layer] * NN.NeuronOutputs[layer - 1].Transpose();
					NN.NeuronOutputs[layer - 1].Transpose(); // switch back to normal
					NN.BiasGradient[layer] += NN.Error[layer];
					Connections += (unsigned long long)(NN.WeightGradient[layer].GetRows() * NN.WeightGradient[layer].GetColumns());
				}
			}
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CResilientPropagation::UpdateWeights()
	{
		for (uint layer = 1; layer < NN.LayerCount; layer++)
		{
			//	WEIGHTS
			//	Product of current and previous gradients. Only their sign matters.
			NN.WeightDecision[layer] = NN.WeightGradient[layer].Signum();
			NN.WeightDecision[layer] *= NN.PreviousWeightGradient[layer].Signum();

			//	Separate the decision matrix by the sign of its content.
			//	This step is instead of the three "if" conditions.
			NN.WeightDecision[layer].SeparateBySign(NN.WeightUpdateNegative[layer], NN.WeightUpdateZero[layer], NN.WeightUpdatePositive[layer]);
			NN.WeightDecision[layer].SeparateBySign(NN.MetaWeightGradientNegative[layer], NN.MetaWeightGradientZero[layer], NN.MetaWeightGradientPositive[layer]);

			//	Determine the MetaGradient in the case of positive decision values.
			//	This happens if the current step didn't change the sign of the gradient.
			NN.MetaWeightGradientPositive[layer] *= (NN.MetaWeightGradient[layer] * UpdateIncrement);
			NN.MetaWeightGradientPositive[layer] = NN.MetaWeightGradientPositive[layer].MinimumWhereNotZero(NN.MetaWeightGradientPositive[layer], UpdateMaximum);

			//	Determine the MetaGradient in the case of zero decision values.
			//	This happens if the previous step changed the sign of the gradient.
			NN.MetaWeightGradientZero[layer] *= NN.MetaWeightGradient[layer];

			//	Determine the MetaGradient in the case of negative decision values.
			//	This happens if the current step changed the sign of the gradient.
			NN.MetaWeightGradientNegative[layer] *= (NN.MetaWeightGradient[layer] * UpdateDecrement);
			NN.MetaWeightGradientNegative[layer] = NN.MetaWeightGradientNegative[layer].MaximumWhereNotZero(NN.MetaWeightGradientNegative[layer], UpdateMinimum);

			//	Determine the WeightUpdate in the case of positive decision values.
			//	This happens if the current step didn't change the sign of the gradient.
			NN.WeightUpdatePositive[layer] *= NN.WeightGradient[layer].Signum();
			NN.WeightUpdatePositive[layer] *= NN.MetaWeightGradientPositive[layer];

			//	Determine the WeightUpdate in the case of zero decision values.
			//	This happens if the previous step changed the sign of the gradient.
			NN.WeightUpdateZero[layer] *= NN.WeightGradient[layer].Signum();
			NN.WeightUpdateZero[layer] *= NN.MetaWeightGradientZero[layer];

			//	Determine the WeightUpdate in the case of negative decision values.
			//	This happens if the current step changed the sign of the gradient.
			NN.WeightUpdateNegative[layer] *= -NN.PreviousWeightUpdate[layer];

			//	Change the negative gradient values  to zero.
			NN.WeightGradient[layer].Mask(NN.WeightDecision[layer]);

			//	Conjoin the three matrices to one. This is the same step as adding them
			//	together, but this function uses four copy constructors less.
			NN.MetaWeightGradient[layer].ConjoinBySign(NN.MetaWeightGradientPositive[layer], NN.MetaWeightGradientZero[layer], NN.MetaWeightGradientNegative[layer]);
			NN.WeightUpdate[layer].ConjoinBySign(NN.WeightUpdatePositive[layer], NN.WeightUpdateZero[layer], NN.WeightUpdateNegative[layer]);

			//	Update the actual weights by the weight update.
			NN.Weight[layer] += NN.WeightUpdate[layer];

			//NN.Weight[layer] += (NN.PreviousWeightUpdate[layer] * (1.0 - 0.6) + NN.WeightUpdate[layer] * 0.6 * (-0.03));

			//	Set Previous Update and the Previous Gradient matrices.
			NN.PreviousWeightUpdate[layer] = NN.WeightUpdate[layer];
			NN.PreviousWeightGradient[layer] = NN.WeightGradient[layer];

			//	Set the gradient matrix to zero.
			NN.WeightGradient[layer].Zero();

			//	BIASES
			//	The method of determining biases is completely the same as in the
			//  case of weights.
			NN.BiasDecision[layer] = NN.BiasGradient[layer].Signum();
			NN.BiasDecision[layer] *= NN.PreviousBiasGradient[layer].Signum();

			NN.BiasDecision[layer].SeparateBySign(NN.BiasUpdateNegative[layer], NN.BiasUpdateZero[layer], NN.BiasUpdatePositive[layer]);
			NN.BiasDecision[layer].SeparateBySign(NN.MetaBiasGradientNegative[layer], NN.MetaBiasGradientZero[layer], NN.MetaBiasGradientPositive[layer]);

			NN.MetaBiasGradientPositive[layer] *= NN.MetaBiasGradient[layer] * UpdateIncrement;
			NN.MetaBiasGradientPositive[layer] = NN.MetaBiasGradientPositive[layer].MinimumWhereNotZero(NN.MetaBiasGradientPositive[layer], UpdateMaximum);

			NN.MetaBiasGradientZero[layer] *= NN.MetaBiasGradient[layer];

			NN.MetaBiasGradientNegative[layer] *= NN.MetaBiasGradient[layer] * UpdateDecrement;
			NN.MetaBiasGradientNegative[layer] = NN.MetaBiasGradientNegative[layer].MaximumWhereNotZero(NN.MetaBiasGradientNegative[layer], UpdateMinimum);

			NN.BiasUpdatePositive[layer] *= NN.BiasGradient[layer].Signum();
			NN.BiasUpdatePositive[layer] *= NN.MetaBiasGradientPositive[layer];

			NN.BiasUpdateZero[layer] *= NN.BiasGradient[layer].Signum();
			NN.BiasUpdateZero[layer] *= NN.MetaBiasGradientZero[layer];

			NN.BiasUpdateNegative[layer] *= -NN.PreviousBiasUpdate[layer];

			NN.BiasGradient[layer].Mask(NN.BiasDecision[layer]);

			NN.MetaBiasGradient[layer].ConjoinBySign(NN.MetaBiasGradientPositive[layer], NN.MetaBiasGradientZero[layer], NN.MetaBiasGradientNegative[layer]);
			NN.BiasUpdate[layer].ConjoinBySign(NN.BiasUpdatePositive[layer], NN.BiasUpdateZero[layer], NN.BiasUpdateNegative[layer]);

			NN.Bias[layer] += NN.BiasUpdate[layer];

			NN.PreviousBiasUpdate[layer] = NN.BiasUpdate[layer];
			NN.PreviousBiasGradient[layer] = NN.BiasGradient[layer];
			NN.BiasGradient[layer].Zero();
		}
	}

	double CResilientPropagation::Learn()
	{
		try
		{
			auto inputDataCount = NN.InputData->GetColumns();
			if (NN.TestSetRatio != 0)
			{
				if ((NN.Iteration % NN.TestingFrequency) == 0)
				{
					TempMeanSquareError = 0;
					Test();
					NN.TestMeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)inputDataCount);
				}
			}
			TempMeanSquareError = 0;

			CalculateGradients();
			UpdateWeights();

			NN.MeanSquareError = TempMeanSquareError / (2.0 * (MatrixType)inputDataCount);
			NN.Iteration++;


			return NN.MeanSquareError;
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	void CResilientPropagation::SetUpdateIncrement(MatrixType value) { this-> UpdateIncrement = value; }
	void CResilientPropagation::SetUpdateDecrement(MatrixType value) { this-> UpdateDecrement = value; }
	void CResilientPropagation::SetUpdateMinimum(MatrixType value)   { this-> UpdateMinimum   = value; }
	void CResilientPropagation::SetUpdateMaximum(MatrixType value)   { this-> UpdateMaximum   = value; }
	MatrixType CResilientPropagation::GetUpdateIncrement() { return UpdateIncrement; }
	MatrixType CResilientPropagation::GetUpdateDecrement() { return UpdateDecrement; }
	MatrixType CResilientPropagation::GetUpdateMinimum() { return UpdateMinimum; }
	MatrixType CResilientPropagation::GetUpdateMaximum() { return UpdateMaximum; }

}