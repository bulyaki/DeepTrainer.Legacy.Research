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
	NNTRAINERLIB_API CNeuralNetworkParameters();
	NNTRAINERLIB_API CNeuralNetworkParameters(const string &filename, const vector<uint> &neuronCountCollection);
	NNTRAINERLIB_API CNeuralNetworkParameters(const CNeuralNetworkParameters& other);
	NNTRAINERLIB_API CNeuralNetworkParameters(CNeuralNetworkParameters&& other);
	NNTRAINERLIB_API CNeuralNetworkParameters& operator=(const CNeuralNetworkParameters& other);
	NNTRAINERLIB_API CNeuralNetworkParameters& operator=(CNeuralNetworkParameters&& other);
	NNTRAINERLIB_API ~CNeuralNetworkParameters();
	NNTRAINERLIB_API CMatrix LoadDatafile(const string &filename);
	NNTRAINERLIB_API void UnLoadDatafile();
	NNTRAINERLIB_API void InitNetwork();
	NNTRAINERLIB_API void SetLayers(const vector<uint> &hiddenLayers);
	NNTRAINERLIB_API void SetInputCount(const uint);
	NNTRAINERLIB_API void SetOutputCount(const uint);
	NNTRAINERLIB_API uint GetInputCount();
	NNTRAINERLIB_API uint GetOutputCount();
	static NNTRAINERLIB_API uint GetCSVColumns(const string &);
public:
	char CSVSeparator;
	char CSVFloatPoint;
	string CSVFileName;
	shared_ptr<vector<uint>> NeuronCountCollection;
private:
	static void GetCSVSeparator(const string& filename, char& separator, char& floatPoint);
	static uint GetCSVRows(const string &);
	static long GetFileSize(const string &filename);
};
//---------------------------------------------------------------------------

