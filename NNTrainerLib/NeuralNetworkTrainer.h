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
#include "NeuralNetwork.h"

using namespace std;

class NeuralNetworkTrainer
{
public:
	NNTRAINERLIB_API NeuralNetworkTrainer();
	NNTRAINERLIB_API ~NeuralNetworkTrainer();
	NNTRAINERLIB_API void LoadDatafile(const string &);
	NNTRAINERLIB_API void UnLoadDatafile();
	NNTRAINERLIB_API void InitNetwork();
	NNTRAINERLIB_API void CreateNetwork(Matrix);
	NNTRAINERLIB_API void SaveNetwork(const string &);
	NNTRAINERLIB_API void LoadNetwork(const string &);
	NNTRAINERLIB_API void UnLoadNetwork();
	NNTRAINERLIB_API void SetInputs(const unsigned int);
	NNTRAINERLIB_API void SetOutputs(const unsigned int);
	NNTRAINERLIB_API void GetCSVSeparator(const string &);
	NNTRAINERLIB_API void GetCSVColumns(const string &);
	NNTRAINERLIB_API void GetCSVRows(const string &);
private:
	long GetFileSize(const string &filename) const;
	void WriteMatrix(ofstream &, const Matrix &);
	Matrix ReadMatrix(ifstream &);
	const char CSVSeparator;
	const char CSVFloatPoint;

	unsigned long *TestIndex, *TrainIndex;
	string CSVFileName;
	NeuralNetwork *NeuralNetwork;
	Matrix *FileData;
	unsigned int FileRows, FileColumns;
	Matrix *NetworkParameters;
};
//---------------------------------------------------------------------------

