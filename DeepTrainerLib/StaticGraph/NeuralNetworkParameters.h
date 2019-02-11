//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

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
	namespace StaticGraph
	{
		using namespace std;

		class CNeuralNetworkParameters
		{
		public:
			DEEPTRAINER_API CNeuralNetworkParameters();
			DEEPTRAINER_API CNeuralNetworkParameters(const string& filename, const vector<uint> &neuronCountCollection, const vector<EActivation> &activationFunctions);
			DEEPTRAINER_API CNeuralNetworkParameters(const CMatrix& inputData, const vector<uint> &neuronCountCollection, const vector<EActivation> &activationFunctions);
			DEEPTRAINER_API CNeuralNetworkParameters(const CNeuralNetworkParameters& other);
			DEEPTRAINER_API CNeuralNetworkParameters(CNeuralNetworkParameters&& other);
			DEEPTRAINER_API CNeuralNetworkParameters& operator=(const CNeuralNetworkParameters& other);
			DEEPTRAINER_API CNeuralNetworkParameters& operator=(CNeuralNetworkParameters&& other);
			DEEPTRAINER_API virtual ~CNeuralNetworkParameters();
			DEEPTRAINER_API bool StoreDatafile(const string &filename);
			DEEPTRAINER_API shared_ptr<CMatrix> GetInputData();
			DEEPTRAINER_API void SetInputData(const CMatrix& data);
			DEEPTRAINER_API void SetLayers(const vector<uint> &hiddenLayers);
			DEEPTRAINER_API void SetActivation(const vector<EActivation>&);
			DEEPTRAINER_API void SetInputCount(const uint);
			DEEPTRAINER_API void SetOutputCount(const uint);
			DEEPTRAINER_API uint GetInputCount();
			DEEPTRAINER_API uint GetOutputCount();
			DEEPTRAINER_API MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
			DEEPTRAINER_API void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			DEEPTRAINER_API MatrixType GetNormalizationLowerBound()  const { return NormalizationLowerBound; };
			DEEPTRAINER_API void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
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
}
