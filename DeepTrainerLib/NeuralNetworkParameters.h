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
	NNTRAINERLIB_API CMatrix LoadDatafile(const string &filename);
	NNTRAINERLIB_API bool StoreDatafile(const string &filename);
	NNTRAINERLIB_API shared_ptr<CMatrix> GetInputData();
	NNTRAINERLIB_API void SetInputData(const CMatrix& data);
	NNTRAINERLIB_API void UnLoadDatafile();
	NNTRAINERLIB_API void InitNetwork();
	NNTRAINERLIB_API void SetLayers(const vector<uint> &hiddenLayers);
	NNTRAINERLIB_API void SetActivation(const vector<EActivation>& );
	NNTRAINERLIB_API void SetInputCount(const uint);
	NNTRAINERLIB_API void SetOutputCount(const uint);
	NNTRAINERLIB_API uint GetInputCount();
	NNTRAINERLIB_API uint GetOutputCount();
	static NNTRAINERLIB_API uint GetCSVColumns(const string &);
public:
	char CSVSeparator;
	char CSVFloatPoint;
	string CSVFileName;
	vector<uint> NeuronCountCollection;
	vector<EActivation> ActivationFunctions;
private:
	static void GetCSVSeparator(const string& filename, char& separator, char& floatPoint);
	static uint GetCSVRows(const string &);
	static long GetFileSize(const string &filename);
	shared_ptr<CMatrix> InputData;
};
//---------------------------------------------------------------------------

