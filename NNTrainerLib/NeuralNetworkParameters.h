//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#ifdef NNTRAINERLIB_EXPORTS
#define NNTRAINERLIB_API __declspec(dllexport)
#else
#define NNTRAINERLIB_API __declspec(dllimport)
#endif

#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <fstream>
#include <vector>
#include "Matrix.h"

using namespace std;

class CNeuralNetworkParameters
{
public:
	NNTRAINERLIB_API CNeuralNetworkParameters(const string &filename, const vector<unsigned int> &neuronCountCollection);
	NNTRAINERLIB_API ~CNeuralNetworkParameters();
	NNTRAINERLIB_API CMatrix LoadDatafile(const string &filename);
	NNTRAINERLIB_API void UnLoadDatafile();
	NNTRAINERLIB_API void InitNetwork();
	NNTRAINERLIB_API void SetLayers(const vector<unsigned int> &hiddenLayers);
	NNTRAINERLIB_API void SetInputs(const unsigned int);
	NNTRAINERLIB_API void SetOutputs(const unsigned int);
public:
	const char CSVSeparator;
	const char CSVFloatPoint;
	string CSVFileName;
	unsigned int InputCount, OutputCount;
	shared_ptr<vector<unsigned int>> NeuronCountCollection;
private:
	void GetCSVSeparator(const string &);
	unsigned int GetCSVColumns(const string &);
	unsigned int GetCSVRows(const string &);
	long GetFileSize(const string &filename) const;
};
//---------------------------------------------------------------------------

