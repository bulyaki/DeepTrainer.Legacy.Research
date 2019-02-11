//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <time.h>
#include <exception>
#include <stdexcept>
#include <iterator>
#include <iostream>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include "NeuralNetwork.h"
#include "IActivation.h"
#include "ActivationFactory.h"
#include "Locker.h"

namespace DeepTrainer::StaticGraph
{
	using namespace Threading;

	CNeuralNetwork::CNeuralNetwork(const CNeuralNetworkParameters &parameters)
		: Parameters(make_shared<CNeuralNetworkParameters>(parameters))
		, locker(make_unique<Threading::Locker>())
	{
		try
		{
#pragma warning (suppress:4101)
			Lock(*locker);

			auto layers = Parameters->NeuronCountCollection;
			LayerCount = (uint)layers.size();
			if (LayerCount < 3)
			{
				throw invalid_argument("Minimum number of hidden layers is 1, vector must have a minimal size of 3");
			}

			InputCount = layers[0];
			OutputCount = layers[layers.size() - 1];

			InitializeLayers(InputCount, OutputCount);
			NeuronOutputs.AddLayerParameterVector(InputCount);
			NeuronOutputs.AddActivation(EActivation::Input);
			for (uint layer = 1; layer < LayerCount; layer++)
			{
				NeuronInputs.AddLayerParameterVector(layers[layer]);
				NeuronInputs.AddActivation(Parameters->ActivationFunctions[layer]);
				NeuronOutputs.AddLayerParameterVector(layers[layer]);
				NeuronOutputs.AddActivation(Parameters->ActivationFunctions[layer]);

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

				auto activationFunction = ActivationFactory::CreateOrRetrieve(Parameters->ActivationFunctions[layer]);

				NeuronInputs[layer].Zero();
				NeuronOutputs[layer].Zero();
				Bias[layer].Rand(0.0f, 1.0f);
				BiasGradient[layer].Zero();
				BiasUpdate[layer].Zero();
				PreviousBiasGradient[layer].Rand(-0.5f, 0.5f);
				PreviousBiasUpdate[layer].Zero();
				MetaBiasGradient[layer] = 0.1f;

				BiasDecision[layer].Zero();
				BiasUpdatePositive[layer].Zero();
				BiasUpdateZero[layer].Zero();
				BiasUpdateNegative[layer].Zero();
				MetaBiasGradientPositive[layer].Zero();
				MetaBiasGradientZero[layer].Zero();
				MetaBiasGradientNegative[layer].Zero();

				Weight[layer].Rand(activationFunction->GetNormalizationLowerBound(), activationFunction->GetNormalizationUpperBound());
				WeightGradient[layer].Zero();
				WeightUpdate[layer].Zero();

				PreviousWeightGradient[layer].Zero();
				PreviousWeightUpdate[layer].Zero();
				MetaWeightGradient[layer] = 0.1f;

				WeightDecision[layer].Zero();
				WeightUpdatePositive[layer].Zero();
				WeightUpdateZero[layer].Zero();
				WeightUpdateNegative[layer].Zero();
				MetaWeightGradientPositive[layer].Zero();
				MetaWeightGradientZero[layer].Zero();
				MetaWeightGradientNegative[layer].Zero();

				Error[layer].Zero();
			}

			InBounds = make_shared<CMatrix>(CMatrix(InputCount, 2));
			OutBounds = make_shared<CMatrix>(CMatrix(OutputCount, 2));

			NeuronOutputs[0].Zero();
			NetworkInput = NeuronOutputs.Share(0);
			NetworkTestInput = NeuronOutputs.Share(0);
			Output = make_shared<CMatrix>(CMatrix(OutputCount, 1));
			Target = make_shared<CMatrix>(CMatrix(OutputCount, 1));
			TestOutput = make_shared<CMatrix>(CMatrix(OutputCount, 1));
			TestTarget = make_shared<CMatrix>(CMatrix(OutputCount, 1));
			Output->Zero();
			Target->Zero();
			TestOutput->Zero();
			TestTarget->Zero();
			MeanSquareError = 0.0f;
			TestMeanSquareError = 0.0f;
			Iteration = 0;
			TestSetRatio = 0;
			TestingFrequency = 0;

			Data = Parameters->GetInputData();
			Initialize();
		}
		catch (const exception &e)
		{
			cout << e.what() << endl;
			exit(-1);
		}
	}

	CNeuralNetwork::CNeuralNetwork(const CNeuralNetwork &other)
		: Parameters(make_shared<CNeuralNetworkParameters>(*other.Parameters))
		, locker(make_unique<Threading::Locker>())
	{
#pragma warning (suppress:4101)
		Lock(*locker);

		auto layers = Parameters->NeuronCountCollection;
		LayerCount = other.LayerCount;

		InputCount = (Parameters->NeuronCountCollection)[0];
		OutputCount = (Parameters->NeuronCountCollection)[(Parameters->NeuronCountCollection).size() - 1];

		InitializeLayers(InputCount, OutputCount);
		NeuronOutputs.AddLayerParameterVector(InputCount);
		NeuronOutputs.AddActivation(EActivation::Input);
		for (uint layer = 1; layer < LayerCount; layer++)
		{
			NeuronInputs.AddLayerParameterVector(other.NeuronInputs[layer]);
			NeuronInputs.AddActivation(Parameters->ActivationFunctions[layer]);
			NeuronOutputs.AddLayerParameterVector(other.NeuronOutputs[layer]);
			NeuronOutputs.AddActivation(Parameters->ActivationFunctions[layer]);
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
		Data = other.Data;
		TargetData = other.TargetData;
		InputData = other.InputData;
		OutputData = other.OutputData;
		NetworkInput = NeuronOutputs.Share(0);
		NetworkTestInput = NeuronOutputs.Share(0);
		*Output = *other.Output;
		*Target = *other.Target;
		*TestOutput = *other.TestOutput;
		*TestTarget = *other.TestTarget;
		MeanSquareError = other.MeanSquareError;
		TestMeanSquareError = other.TestMeanSquareError;
		Iteration = other.Iteration;
		TestSetRatio = other.TestSetRatio;
		TestingFrequency = other.TestingFrequency;
	}

	void CNeuralNetwork::InitializeLayers(uint inputCount, uint outputCount)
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

	CNeuralNetwork::~CNeuralNetwork()
	{
	}

	CNeuralNetwork& CNeuralNetwork::operator=(const CNeuralNetwork& other)
	{
		if (this != &other)
		{
#pragma warning (suppress:4101)
			Lock(*locker);

			LayerCount = other.LayerCount;
			Parameters = other.Parameters;

			InputCount = (Parameters->NeuronCountCollection)[0];
			OutputCount = (Parameters->NeuronCountCollection)[(Parameters->NeuronCountCollection).size() - 1];

			InitializeLayers(InputCount, OutputCount);
			NeuronOutputs.AddLayerParameterVector(InputCount);
			NeuronOutputs.AddActivation(EActivation::Input);
			for (uint layer = 1; layer < LayerCount; layer++)
			{
				NeuronInputs.AddLayerParameterVector(other.NeuronInputs[layer]);
				NeuronOutputs.AddLayerParameterVector(other.NeuronOutputs[layer]);
				NeuronInputs.AddActivation(Parameters->ActivationFunctions[layer]);
				NeuronOutputs.AddActivation(Parameters->ActivationFunctions[layer]);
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
			Data = other.Data;
			TargetData = other.TargetData;
			InputData = other.InputData;
			OutputData = other.OutputData;
			NetworkInput = NeuronOutputs.Share(0);
			NetworkTestInput = NeuronOutputs.Share(0);
			*Output = *other.Output;
			*Target = *other.Target;
			*TestOutput = *other.TestOutput;
			*TestTarget = *other.TestTarget;
			MeanSquareError = other.MeanSquareError;
			TestMeanSquareError = other.TestMeanSquareError;
			Iteration = other.Iteration;
			TestSetRatio = other.TestSetRatio;
			TestingFrequency = other.TestingFrequency;
			//Initialize();
		}
		return *this;
	}

	///////////////////////////////////////////////////////////////////////////////
	// Save the current state of the Neural Network in to a binary file
	//
	void CNeuralNetwork::Save(const string &filename)
	{
		try
		{/*
#pragma warning (suppress:4101)
			Lock(*locker);

			ofstream outputStream(filename, ofstream::out);
			if (outputStream)
			{
				uint layerCount = (uint)Parameters->NeuronCountCollection.size();
				outputStream.write((const char *)&layerCount, sizeof(uint));
				std::copy(Parameters->NeuronCountCollection.begin(), Parameters->NeuronCountCollection.end(), ostream_iterator<uint>(outputStream));
				InBounds->Write(outputStream);
				OutBounds->Write(outputStream);
				for (uint layer = 0; layer < layerCount; layer++)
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
				outputStream.write((const char *)&TrainingDataRowCount, sizeof(uint));
				outputStream.write((const char *)&TrainingDataColumnCount, sizeof(uint));
			}
		*/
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
			/*
#pragma warning (suppress:4101)
			Lock(*locker);

			uint layers;
			ifstream inputStream(filename);
			inputStream.open(filename);
			if (inputStream.is_open())
			{
				inputStream.read((char *)&layers, sizeof(uint));

				Parameters->NeuronCountCollection.clear();
				Parameters->NeuronCountCollection.resize(layers);
				copy(istream_iterator<MatrixType>(inputStream), istream_iterator<MatrixType>(), back_inserter(Parameters->NeuronCountCollection));
				CNeuralNetworkParameters parameters(*Parameters);
				*this = CNeuralNetwork(parameters);

				InBounds->Read(inputStream);
				OutBounds->Read(inputStream);
				for (uint layer = 1; layer < layers; layer++)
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
			inputStream.read((char *)&TrainingDataRowCount, sizeof(uint));
			inputStream.read((char *)&TrainingDataColumnCount, sizeof(uint));
			*/

		}
		catch (const int e)
		{
			exit(e);
		}
	}

	void CNeuralNetwork::Initialize()
	{
		if (Data != nullptr)
		{
			Initialize(*Data);
		}
	}

	///////////////////////////////////////////////////////////////////////////////
	// Prepare the network for training
	//
	void CNeuralNetwork::Initialize(const IMatrix& loadedData)
	{
		try
		{
#pragma warning (suppress:4101)
			Lock(*locker);

			TrainingDataRowCount = loadedData.GetRows();
			TrainingDataColumnCount = loadedData.GetColumns();
			TestIndex.clear();
			TestIndex.resize(TrainingDataRowCount);
			TrainIndex.clear();
			TrainIndex.resize(TrainingDataRowCount);
			uint inputCount = (Parameters->NeuronCountCollection)[0];
			uint outputCount = (Parameters->NeuronCountCollection)[(Parameters->NeuronCountCollection).size() - 1];
			auto TempInputData = make_shared<CMatrix>(CMatrix(inputCount, TrainingDataRowCount));
			auto TempTargetData = make_shared<CMatrix>(CMatrix(outputCount, TrainingDataRowCount));
			for (unsigned long columns = 0; columns < TrainingDataRowCount; columns++)
			{
				for (unsigned long rows = 0; rows < inputCount; rows++)
					TempInputData->Set(rows, columns, loadedData.Get(columns, rows));
				for (unsigned long rows = 0; rows < outputCount; rows++)
					TempTargetData->Set(rows, columns, loadedData.Get(columns, inputCount + rows));
			}

			TempInputData->NormalizeRows(
				Parameters->GetNormalizationLowerBound(),
				Parameters->GetNormalizationUpperBound(),
				*(InBounds));
			TempTargetData->NormalizeRows(
				Parameters->GetNormalizationLowerBound(),
				Parameters->GetNormalizationUpperBound(),
				*(OutBounds));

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

				srand((uint)time(nullptr));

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
}



