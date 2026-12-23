//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Matrix.h"
#include "LayerParameterCollection.h"
#include "NeuralNetworkParameters.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		using namespace std;

		namespace Threading { class Locker; }

		class CNeuralNetwork
		{
		public:
			uint LayerCount = 0;
			unsigned long LearnIterations = 0;
			unsigned long Iteration = 0;
			long double MeanSquareError = 0;
			long double TestMeanSquareError = 0;
			double TestSetRatio = 0;
			unsigned long TestingFrequency = 0;
			uint InputCount = 0;
			uint OutputCount = 0;
			uint TrainingDataRowCount = 0;
			uint TrainingDataColumnCount = 0;

			shared_ptr<CNeuralNetworkParameters> Parameters;

			vector<uint> TestIndex;
			vector<uint> TrainIndex;

			shared_ptr<IMatrix> InBounds;
			shared_ptr<IMatrix> OutBounds;

			shared_ptr<IMatrix> Data;
			shared_ptr<IMatrix> InputData;
			shared_ptr<IMatrix> OutputData;
			shared_ptr<IMatrix> TargetData;
			shared_ptr<IMatrix> TestInputData;
			shared_ptr<IMatrix> TestOutputData;
			shared_ptr<IMatrix> TestTargetData;
			shared_ptr<IMatrix> NetworkInput;
			shared_ptr<IMatrix> NetworkTestInput;
			shared_ptr<IMatrix> Output;
			shared_ptr<IMatrix> Target;
			shared_ptr<IMatrix> TestOutput;
			shared_ptr<IMatrix> TestTarget;

			LayerParameterCollection Weight;
			LayerParameterCollection WeightGradient;
			LayerParameterCollection WeightUpdate;

			LayerParameterCollection Bias;
			LayerParameterCollection BiasGradient;
			LayerParameterCollection BiasUpdate;

			LayerParameterCollection PreviousWeightGradient;
			LayerParameterCollection PreviousWeightUpdate;
			LayerParameterCollection MetaWeightGradient;

			LayerParameterCollection PreviousBiasGradient;
			LayerParameterCollection PreviousBiasUpdate;
			LayerParameterCollection MetaBiasGradient;

			LayerParameterCollection NeuronInputs;
			LayerParameterCollection NeuronOutputs;
			LayerParameterCollection Error;

			LayerParameterCollection WeightDecision;
			LayerParameterCollection WeightUpdatePositive;
			LayerParameterCollection WeightUpdateZero;
			LayerParameterCollection WeightUpdateNegative;
			LayerParameterCollection MetaWeightGradientPositive;
			LayerParameterCollection MetaWeightGradientZero;
			LayerParameterCollection MetaWeightGradientNegative;

			LayerParameterCollection BiasDecision;
			LayerParameterCollection BiasUpdatePositive;
			LayerParameterCollection BiasUpdateZero;
			LayerParameterCollection BiasUpdateNegative;
			LayerParameterCollection MetaBiasGradientPositive;
			LayerParameterCollection MetaBiasGradientZero;
			LayerParameterCollection MetaBiasGradientNegative;

			DEEPTRAINER_API explicit CNeuralNetwork(const CNeuralNetworkParameters &parameters);
			DEEPTRAINER_API CNeuralNetwork(const CNeuralNetwork &other);
			DEEPTRAINER_API CNeuralNetwork& operator=(const CNeuralNetwork& other);
			DEEPTRAINER_API virtual ~CNeuralNetwork();
			DEEPTRAINER_API void Initialize();
			DEEPTRAINER_API void Load(const string &filename);
			DEEPTRAINER_API void Save(const string &filename);

		protected:
			void Initialize(const IMatrix& loadedData);
			void GetSummedGradient();
			void InitializeLayers(uint inputCount, uint outputCount);
			unique_ptr<Threading::Locker> locker;
		};
	}
}
