//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#ifndef NeuralNetworkH
#define NeuralNetworkH

#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include "CMatrix.h"
#include "LayerParameterCollection.h"
#define MAX_LAYERS 102
using namespace std;

//---------------------------------------------------------------------------
class CNeuralNetwork
{
public:
	unsigned int LayerCount;
	unsigned long LearnIterations;
	unsigned long Connections;
	unsigned long Iteration;
	long double RPropUpdateIncrement;
	long double RPropUpdateDecrement;
	long double RPropMinUpdate;
	long double RPropMaxUpdate;
	long double MeanSquareError;
	long double TestMeanSquareError;
	double TestSetRatio;
	unsigned long TestingFrequency;
	unsigned int InputCount;
	unsigned int OutputCount;
	unsigned int TrainingDataRowCount;
	unsigned int TrainingDataColumnCount;
	vector<unsigned int> TestIndex;
	vector<unsigned int> TrainIndex;

	vector<unsigned int> NeuronCounts;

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
	shared_ptr<IMatrix> Output;
	shared_ptr<IMatrix> Target;
	shared_ptr<IMatrix> NetworkTestInput;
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

	NNTRAINERLIB_API CNeuralNetwork(const vector<unsigned int> &layers);
	NNTRAINERLIB_API CNeuralNetwork(const CNeuralNetwork &other);
	NNTRAINERLIB_API CNeuralNetwork(CNeuralNetwork &&other);
	NNTRAINERLIB_API CNeuralNetwork& operator=(const CNeuralNetwork& other);
	NNTRAINERLIB_API CNeuralNetwork& operator=(CNeuralNetwork&& other);
	NNTRAINERLIB_API ~CNeuralNetwork();
	NNTRAINERLIB_API void Initialize(const IMatrix& loadedData);
	NNTRAINERLIB_API void Learn();
	NNTRAINERLIB_API void Test();
	NNTRAINERLIB_API void PropagateForward();
	NNTRAINERLIB_API void Save(const string &filename);
	NNTRAINERLIB_API void Load(const string &filename);

private:
	long double TempMeanSquareError;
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

	CMatrix ActivateForward(const IMatrix &);
	CMatrix ActivateBack(const IMatrix &);
	void PropagateBack();
	void GetSummedGradient();
	void InitializeLayers(unsigned int inputCount, unsigned int outputCount);
};
//---------------------------------------------------------------------------
#endif

