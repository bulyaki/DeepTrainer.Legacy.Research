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
#include "Matrix.h"
#define MAX_LAYERS 102
using namespace std;

//---------------------------------------------------------------------------
class NeuralNetwork
{
public:
	unsigned int Layers;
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
	shared_ptr<Matrix> InBounds;
	shared_ptr<Matrix> OutBounds;

	shared_ptr<Matrix> Data;
	shared_ptr<Matrix> InputData;
	shared_ptr<Matrix> OutputData;
	shared_ptr<Matrix> TargetData;
	shared_ptr<Matrix> TestInputData;
	shared_ptr<Matrix> TestOutputData;
	shared_ptr<Matrix> TestTargetData;
	shared_ptr<Matrix> Input;
	shared_ptr<Matrix> Output;
	shared_ptr<Matrix> Target;
	shared_ptr<Matrix> TestInput;
	shared_ptr<Matrix> TestOutput;
	shared_ptr<Matrix> TestTarget;

	shared_ptr<vector<shared_ptr<Matrix>>> Weight;
	shared_ptr<vector<shared_ptr<Matrix>>> WeightGradient;
	shared_ptr<vector<shared_ptr<Matrix>>> WeightUpdate;

	shared_ptr<vector<shared_ptr<Matrix>>> Bias;
	shared_ptr<vector<shared_ptr<Matrix>>> BiasGradient;
	shared_ptr<vector<shared_ptr<Matrix>>> BiasUpdate;

	shared_ptr<vector<shared_ptr<Matrix>>> PreviousWeightGradient;
	shared_ptr<vector<shared_ptr<Matrix>>> PreviousWeightUpdate;
	shared_ptr<vector<shared_ptr<Matrix>>> MetaWeightGradient;

	shared_ptr<vector<shared_ptr<Matrix>>> PreviousBiasGradient;
	shared_ptr<vector<shared_ptr<Matrix>>> PreviousBiasUpdate;
	shared_ptr<vector<shared_ptr<Matrix>>> MetaBiasGradient;

	shared_ptr<vector<shared_ptr<Matrix>>> InputNeurons;
	shared_ptr<vector<shared_ptr<Matrix>>> OutputNeurons;
	shared_ptr<vector<shared_ptr<Matrix>>> Error;
	NNTRAINERLIB_API NeuralNetwork(const Matrix &params);
	NNTRAINERLIB_API ~NeuralNetwork();
	NNTRAINERLIB_API void Learn(void);
	NNTRAINERLIB_API void Test(void);
	NNTRAINERLIB_API void PropagateForward(void);
private:
	long double TempMeanSquareError;
	shared_ptr<vector<shared_ptr<Matrix>>> WeightDecision;
	shared_ptr<vector<shared_ptr<Matrix>>> WeightUpdatePositive;
	shared_ptr<vector<shared_ptr<Matrix>>> WeightUpdateZero;
	shared_ptr<vector<shared_ptr<Matrix>>> WeightUpdateNegative;
	shared_ptr<vector<shared_ptr<Matrix>>> MetaWeightGradientPositive;
	shared_ptr<vector<shared_ptr<Matrix>>> MetaWeightGradientZero;
	shared_ptr<vector<shared_ptr<Matrix>>> MetaWeightGradientNegative;

	shared_ptr<vector<shared_ptr<Matrix>>> BiasDecision;
	shared_ptr<vector<shared_ptr<Matrix>>> BiasUpdatePositive;
	shared_ptr<vector<shared_ptr<Matrix>>> BiasUpdateZero;
	shared_ptr<vector<shared_ptr<Matrix>>> BiasUpdateNegative;
	shared_ptr<vector<shared_ptr<Matrix>>> MetaBiasGradientPositive;
	shared_ptr<vector<shared_ptr<Matrix>>> MetaBiasGradientZero;
	shared_ptr<vector<shared_ptr<Matrix>>> MetaBiasGradientNegative;

	Matrix ActivateForward(Matrix);
	Matrix ActivateBack(Matrix);
	void PropagateBack(void);
	void GetSummedGradient(void);
};
//---------------------------------------------------------------------------
#endif

