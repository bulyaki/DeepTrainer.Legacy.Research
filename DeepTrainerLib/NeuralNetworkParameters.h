//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#ifdef NNTRAINERLIB_EXPORTS
#define NNTRAINERLIB_API __declspec(dllexport)
#else
#define NNTRAINERLIB_API __declspec(dllimport)
#endif

#include "Matrix.h"
#include "IActivation.h"
#include "ActivationFactory.h"
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <fstream>
#include <vector>

namespace DeepTrainer
{
	using namespace std;

	class CNeuralNetworkParameters
	{
	public:
		NNTRAINERLIB_API CNeuralNetworkParameters();
		NNTRAINERLIB_API CNeuralNetworkParameters(const string& filename, const vector<uint> &neuronCountCollection, const vector<EActivation> &activationFunctions);
		NNTRAINERLIB_API CNeuralNetworkParameters(const CMatrix& inputData, const vector<uint> &neuronCountCollection, const vector<EActivation> &activationFunctions);
		NNTRAINERLIB_API CNeuralNetworkParameters(const CNeuralNetworkParameters& other);
		NNTRAINERLIB_API CNeuralNetworkParameters(CNeuralNetworkParameters&& other);
		NNTRAINERLIB_API CNeuralNetworkParameters& operator=(const CNeuralNetworkParameters& other);
		NNTRAINERLIB_API CNeuralNetworkParameters& operator=(CNeuralNetworkParameters&& other);
		NNTRAINERLIB_API ~CNeuralNetworkParameters();
		NNTRAINERLIB_API bool StoreDatafile(const string &filename);
		NNTRAINERLIB_API shared_ptr<CMatrix> GetInputData();
		NNTRAINERLIB_API void SetInputData(const CMatrix& data);
		NNTRAINERLIB_API void InitNetwork();
		NNTRAINERLIB_API void SetLayers(const vector<uint> &hiddenLayers);
		NNTRAINERLIB_API void SetActivation(const vector<EActivation>&);
		NNTRAINERLIB_API void SetInputCount(const uint);
		NNTRAINERLIB_API void SetOutputCount(const uint);
		NNTRAINERLIB_API uint GetInputCount();
		NNTRAINERLIB_API uint GetOutputCount();
		NNTRAINERLIB_API MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
		NNTRAINERLIB_API void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
		NNTRAINERLIB_API MatrixType GetNormalizationLowerBound()  const { return NormalizationLowerBound; };
		NNTRAINERLIB_API void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	public:
		vector<uint> NeuronCountCollection;
		vector<EActivation> ActivationFunctions;
	private:
	private:
		MatrixType NormalizationUpperBound;
		MatrixType NormalizationLowerBound;
		shared_ptr<CMatrix> InputData;
	};
}