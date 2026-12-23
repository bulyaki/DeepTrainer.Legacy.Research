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
#include "../Interfaces/IActivation.h"
#include "../Algorithms/ActivationFactory.h"
#include "Layers/Layer.h"
#include "Layers/ResilientPropagationLayer.h"
#include "Layers/InputLayer.h"
#include "Layers/LayerCollection.h"
#include "../Utils/Locker.h"
#include "../Algorithms/Backpropagation.h"
#include "../Algorithms/ResilientPropagation.h"

namespace DeepTrainer::DynamicGraph::Network
{
	using namespace DeepTrainer::DynamicGraph::Utils::Threading;
	using namespace DeepTrainer::DynamicGraph::Interfaces;
	using namespace DeepTrainer::DynamicGraph::Network;
	using namespace DeepTrainer::DynamicGraph::Network::Layers;

	CNeuralNetwork::CNeuralNetwork(const CNeuralNetworkParameters &parameters)
		: Parameters(make_shared<CNeuralNetworkParameters>(parameters))
		, locker(make_unique<Locker>())
	{

		auto layers = Parameters->NeuronCountCollection;
		LayerCount = (uint)layers.size();

		InputCount = layers[0];
		OutputCount = layers[layers.size() - 1];

		Layers = LayerCollection::Create(*this, Parameters->ActivationFunctions, Parameters->NeuronCountCollection, Parameters->AlgorithmTypes);

		InitializeLayers(InputCount, OutputCount);

		auto inputLayer = dynamic_cast<InputLayer&>((*Layers)[0]);
		inputLayer.NeuronOutputs->Zero();

		for (uint layer = 1; layer < LayerCount; layer++)
		{
			if ((*Layers)[layer].Algorithm.value()->GetAlgorithmType() == EAlgorithmType::ResilientPropagation ||
				(*Layers)[layer].Algorithm.value()->GetAlgorithmType() == EAlgorithmType::DistributedResilientPropagation)
			{
				auto L = dynamic_cast<ResilientPropagationLayer&>((*Layers)[layer]);

				*L.MetaBiasGradient = 0.1f;
				L.BiasDecision->Zero();
				L.BiasUpdatePositive->Zero();
				L.BiasUpdateZero->Zero();
				L.BiasUpdateNegative->Zero();
				L.MetaBiasGradientPositive->Zero();
				L.MetaBiasGradientZero->Zero();
				L.MetaBiasGradientNegative->Zero();

				*L.MetaWeightGradient = 0.1f;
				L.WeightDecision->Zero();
				L.WeightUpdatePositive->Zero();
				L.WeightUpdateZero->Zero();
				L.WeightUpdateNegative->Zero();
				L.MetaWeightGradientPositive->Zero();
				L.MetaWeightGradientZero->Zero();
				L.MetaWeightGradientNegative->Zero();
			}
			auto L = dynamic_cast<Layer&>((*Layers)[layer]);

			L.NeuronInputs->Zero();
			L.NeuronOutputs->Zero();
			L.Bias->Rand(0.0f, 1.0f);
			L.BiasGradient->Zero();
			L.BiasUpdate->Zero();
			L.PreviousBiasGradient->Zero();
			L.PreviousBiasUpdate->Zero();

			L.Weight->Rand(L.Activation.value()->GetNormalizationLowerBound(), L.Activation.value()->GetNormalizationUpperBound());
			L.WeightGradient->Zero();
			L.WeightUpdate->Zero();
			L.PreviousWeightGradient->Zero();
			L.PreviousWeightUpdate->Zero();

			L.Error->Zero();
		}

		InBounds = make_shared<CMatrix>(CMatrix(InputCount, 2));
		OutBounds = make_shared<CMatrix>(CMatrix(OutputCount, 2));

		NetworkInput = inputLayer.NeuronOutputs;
		NetworkTestInput = inputLayer.NeuronOutputs;
		Output = make_shared<CMatrix>(CMatrix(OutputCount, 1));
		Target = make_shared<CMatrix>(CMatrix(OutputCount, 1));
		TestOutput = make_shared<CMatrix>(CMatrix(OutputCount, 1));
		TestTarget = make_shared<CMatrix>(CMatrix(OutputCount, 1));
		Output->Zero();
		Target->Zero();
		TestOutput->Zero();
		TestTarget->Zero();
		MeanSquareError = 0.0;
		TestMeanSquareError = 0.0;
		Iteration = 0;
		TestSetRatio = 0;
		TestingFrequency = 0;

		Data = Parameters->GetInputData();
		Initialize();
	}

	CNeuralNetwork::CNeuralNetwork(const CNeuralNetwork &other)
		: Parameters(other.Parameters)
		, locker(make_unique<Locker>())
		, Layers(other.Layers)
	{
		Lock guard(*other.locker);

		auto layers = Parameters->NeuronCountCollection;
		LayerCount = other.LayerCount;

		auto inputLayer = dynamic_cast<InputLayer&>((*Layers)[0]);

		InputCount = (Parameters->NeuronCountCollection)[0];
		OutputCount = (Parameters->NeuronCountCollection)[(Parameters->NeuronCountCollection).size() - 1];
		InitializeLayers(InputCount, OutputCount);

		Data = other.Data;
		TargetData = other.TargetData;
		InputData = other.InputData;
		OutputData = other.OutputData;
		TestInputData = other.TestInputData;
		TestTargetData = other.TestTargetData;
		TestOutputData = other.TestOutputData;
		NetworkInput = inputLayer.NeuronOutputs;
		NetworkTestInput = inputLayer.NeuronOutputs;
		*Output = *other.Output;
		*Target = *other.Target;
		*TestOutput = *other.TestOutput;
		*TestTarget = *other.TestTarget;
		MeanSquareError = other.MeanSquareError;
		TestMeanSquareError = other.TestMeanSquareError;
		Iteration = other.Iteration;
		LearnIterations = other.LearnIterations;
		TrainingDataRowCount = other.TrainingDataRowCount;
		TrainingDataColumnCount = other.TrainingDataColumnCount;
		TestSetRatio = other.TestSetRatio;
		TestingFrequency = other.TestingFrequency;
	}

	void CNeuralNetwork::InitializeLayers(uint inputCount, uint outputCount)
	{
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
			std::scoped_lock guard(locker->m, other.locker->m);
			Layers = other.Layers;
			LayerCount = other.LayerCount;
			Parameters = other.Parameters;

			InputCount = (Parameters->NeuronCountCollection)[0];
			OutputCount = (Parameters->NeuronCountCollection)[(Parameters->NeuronCountCollection).size() - 1];

			InitializeLayers(InputCount, OutputCount);

			auto inputLayer = dynamic_cast<InputLayer&>((*Layers)[0]);

			Data = other.Data;
			TargetData = other.TargetData;
			InputData = other.InputData;
			OutputData = other.OutputData;
			TestInputData = other.TestInputData;
			TestTargetData = other.TestTargetData;
			TestOutputData = other.TestOutputData;
			NetworkInput = inputLayer.NeuronOutputs;
			NetworkTestInput = inputLayer.NeuronOutputs;
			*Output = *other.Output;
			*Target = *other.Target;
			*TestOutput = *other.TestOutput;
			*TestTarget = *other.TestTarget;
			MeanSquareError = other.MeanSquareError;
			TestMeanSquareError = other.TestMeanSquareError;
			Iteration = other.Iteration;
			LearnIterations = other.LearnIterations;
			TrainingDataRowCount = other.TrainingDataRowCount;
			TrainingDataColumnCount = other.TrainingDataColumnCount;
			TestSetRatio = other.TestSetRatio;
			TestingFrequency = other.TestingFrequency;
			//Initialize();
		}
		return *this;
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
		Lock guard(*locker);

		if (loadedData.GetRows() == 0 || loadedData.GetColumns() != InputCount + OutputCount)
			throw invalid_argument("Dataset columns must match the network inputs and targets");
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

	MatrixType CNeuralNetwork::Learn()
	{
		auto inputDataCount = InputData->GetColumns();
		for (uint VectorIndex = 0; VectorIndex < inputDataCount; VectorIndex++)
		{
			*NetworkInput = InputData->GetColumn(VectorIndex);
			*Target = TargetData->GetColumn(VectorIndex);

			for (auto layer : *Layers)
			{
				if (layer->Algorithm.has_value())
				{
					layer->Algorithm.value()->PropagateForward();
				}
			}

			OutputData->SetColumn(*Output, VectorIndex);

			for (auto layer : MakeReverse(*Layers))
			{
				if (layer->Algorithm.has_value())
				{
					layer->Algorithm.value()->PropagateBack();
				}
			}

			for (auto layer : *Layers)
			{
				if (layer->Algorithm.has_value())
				{
					auto PL = dynamic_pointer_cast<Layer>(layer->Previous.value());

					*layer->WeightGradient += *layer->Error * PL->NeuronOutputs->Transpose();
					PL->NeuronOutputs->Transpose(); // switch back to normal
					*layer->BiasGradient += *layer->Error;
					layer->Algorithm.value()->SetConnections(layer->Algorithm.value()->GetConnections() + (unsigned long long)(layer->WeightGradient->GetRows() * layer->WeightGradient->GetColumns()));
				}
			}

			for (auto layer : *Layers)
			{
				if (layer->Algorithm.has_value())
				{
					auto backprop = dynamic_pointer_cast<CBackpropagation>(layer->Algorithm.value());
					auto rprop = dynamic_pointer_cast<CResilientPropagation>(layer->Algorithm.value());
					if (backprop != nullptr)
					{
						backprop->UpdateWeights();
					}
					else if (rprop != nullptr)
					{
						rprop->UpdateWeights();
					}
				}
			}

			MeanSquareError = (*Layers->last())->Algorithm.value()->GetTempMeanSquareError() / (2.0 * (MatrixType)inputDataCount);
		}
		return 0.0f;
	}
}

