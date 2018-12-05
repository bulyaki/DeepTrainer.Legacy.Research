//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <fstream>
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <time.h>
#include <iterator>
#include "NeuralNetworkParameters.h"

#pragma hdrstop


CNeuralNetworkParameters::CNeuralNetworkParameters()
	: ActivationFunctions(EActivation::Sigmoid)
	, CSVSeparator(',')
	, CSVFloatPoint('.')
	, NeuronCountCollection(vector<uint>())
	, CSVFileName("")
	, InputData(nullptr)
{
}

CNeuralNetworkParameters::CNeuralNetworkParameters(const string &filename, const vector<uint> &neuronCountCollection, const vector<EActivation>& activationFunctions)
	: ActivationFunctions(activationFunctions)
	, CSVSeparator(',')
	, CSVFloatPoint('.')
	, NeuronCountCollection(neuronCountCollection)
	, CSVFileName(filename)
{
	GetCSVSeparator(filename, CSVSeparator, CSVFloatPoint);
	GetCSVColumns(CSVFileName);
	GetCSVRows(CSVFileName);
	StoreDatafile(filename);
}

CNeuralNetworkParameters::CNeuralNetworkParameters(const CMatrix& inputData, const vector<uint> &neuronCountCollection, const vector<EActivation> &activationFunctions)
	: ActivationFunctions(activationFunctions)
	, CSVSeparator(',')
	, CSVFloatPoint('.')
	, NeuronCountCollection(neuronCountCollection)
	, CSVFileName("")
	, InputData(nullptr)
{
	SetInputData(inputData);
}


CNeuralNetworkParameters::CNeuralNetworkParameters(const CNeuralNetworkParameters& other)
	: ActivationFunctions(other.ActivationFunctions)
	, CSVSeparator(other.CSVSeparator)
	, CSVFloatPoint(other.CSVFloatPoint)
	, NeuronCountCollection(vector<uint>(other.NeuronCountCollection))
	, CSVFileName(other.CSVFileName)
	, InputData(other.InputData)
{
	NeuronCountCollection.resize(other.NeuronCountCollection.size());
	copy(cbegin(other.NeuronCountCollection), cend(other.NeuronCountCollection), begin(NeuronCountCollection));
}

CNeuralNetworkParameters::CNeuralNetworkParameters(CNeuralNetworkParameters&& other)
	: ActivationFunctions(move(other.ActivationFunctions))
	, CSVSeparator(move(other.CSVSeparator))
	, CSVFloatPoint(move(other.CSVFloatPoint))
	, NeuronCountCollection(move(other.NeuronCountCollection))
	, CSVFileName(move(other.CSVFileName))
	, InputData(move(other.InputData))
{
}

CNeuralNetworkParameters& CNeuralNetworkParameters::operator=(const CNeuralNetworkParameters& other)
{
	if (this != &other)
	{
		NeuronCountCollection.resize(other.NeuronCountCollection.size());
		copy(cbegin(other.NeuronCountCollection), cend(other.NeuronCountCollection), begin(NeuronCountCollection));
		CSVFileName = other.CSVFileName;
		ActivationFunctions = other.ActivationFunctions;
		InputData = other.InputData;
	}
	return *this;
}

CNeuralNetworkParameters& CNeuralNetworkParameters::operator=(CNeuralNetworkParameters&& other)
{
	if (this != &other)
	{
		NeuronCountCollection = move(other.NeuronCountCollection);
		CSVFileName = move(other.CSVFileName);
		ActivationFunctions = move(other.ActivationFunctions);
		InputData = move(other.InputData);
	}
	return *this;
}

CNeuralNetworkParameters::~CNeuralNetworkParameters()
{
}

void CNeuralNetworkParameters::SetActivation(const vector<EActivation>& activationFunctions)
{
	ActivationFunctions = activationFunctions;
}

uint CNeuralNetworkParameters::GetInputCount()
{
	return (NeuronCountCollection)[0];
}

uint CNeuralNetworkParameters::GetOutputCount()
{
	return (NeuronCountCollection)[(NeuronCountCollection).size() - 1];
}

void CNeuralNetworkParameters::SetInputCount(const uint inputs)
{
	(NeuronCountCollection)[0] = inputs;
}

void CNeuralNetworkParameters::SetOutputCount(const uint outputs)
{
	(NeuronCountCollection)[(NeuronCountCollection).size() - 1] = outputs;
}

void  CNeuralNetworkParameters::SetLayers(const vector<uint> &layers)
{
	try
	{
		NeuronCountCollection = vector<uint>(layers);
	}
	catch (const int e)
	{
		exit(e);
	}
}

long CNeuralNetworkParameters::GetFileSize(const string &filename)
{
	ifstream file(filename, ios::binary | ios::ate);
	return (long)file.tellg();
}

uint CNeuralNetworkParameters::GetCSVColumns(const string &filename)
{
	try
	{
		uint fileColumns = 0;
		auto fileSize = GetFileSize(filename);
		char separator, floatPoint;
		GetCSVSeparator(filename, separator, floatPoint);
		ifstream inputStream(filename);
		if (inputStream.is_open())
		{
			char tempchar = 'A', lastchar;
			inputStream.clear();
			inputStream.seekg(0, ios::beg);
			uint i = 0;
			do
			{
				lastchar = tempchar;
				inputStream.read(&tempchar, 1);
				if (tempchar == separator)
				{
					if (lastchar == separator)
					{
						i--;
					}
					else i++;
				}
			}
			while ((inputStream.tellg() < fileSize) && (tempchar != '\n') && !((lastchar == separator) && (tempchar == separator)));
			i++;
			fileColumns = i;
		}
		return fileColumns;
	}
	catch (const int e)
	{
		exit(e);
	}
}

uint CNeuralNetworkParameters::GetCSVRows(const string & filename)
{
	try
	{
		uint fileRows = 0;
		ifstream inputStream(filename);
		if (inputStream.is_open())
		{
			auto tempchar = 'A';
			auto lastchar = char(0);
			const auto filesize = GetFileSize(filename);
			inputStream.clear();
			inputStream.seekg(0, ios::beg);
			uint i = 0;
			do
			{
				lastchar = tempchar;
				inputStream.read(&tempchar, 1);
				if ((tempchar == '\n') && (lastchar != '\n'))
				{
					i++;
				}
			}
			while (inputStream.tellg() < filesize);
			i++;
			fileRows = i - 1;
		}
		return fileRows;
	}
	catch (const int e)
	{
		exit(e);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Determines separators of a CSV file
//
void CNeuralNetworkParameters::GetCSVSeparator(const string &filename, char& separator, char& floatPoint)
{
	try
	{
		ifstream inputStream(filename);
		if (inputStream.is_open())
		{
			uint i = 0;
			unsigned short separator_found = 0;
			char temp;
			const auto filesize = GetFileSize(filename);
			inputStream.clear();
			inputStream.seekg(0, ios::beg);
			do
			{
				inputStream.read(&temp, 1);
				if (temp == '.')
				{
					*((char *)&separator) = ',';
					*((char *)&floatPoint) = '.';
					separator_found = 1;
				}
				if (temp == ';')
				{
					*((char *)&separator) = ';';
					*((char *)&floatPoint) = ',';
					separator_found = 1;
				}
				if (temp == ',')
				{
					i++;
					if (i == 2)
					{
						*((char *)&separator) = ',';
						*((char *)&floatPoint) = '.';
						separator_found = 1;
					}
				}
			}
			while (inputStream.tellg() < filesize && separator_found == 0);
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Unloads Datafile
//
void CNeuralNetworkParameters::UnLoadDatafile()
{
	InputData = nullptr;
}

///////////////////////////////////////////////////////////////////////////////
// Reads CSV input file
//
CMatrix CNeuralNetworkParameters::LoadDatafile(const string &filename)
{
	CMatrix fileData(0);
	try
	{
		int i, j, k, l;

		char line[1024];
		char bindata[100];
		GetCSVSeparator(filename, CSVSeparator, CSVFloatPoint);
		uint fileColumns = GetCSVColumns(filename);
		uint fileRows = GetCSVRows(filename);
		const auto filesize = GetFileSize(filename);
		fileData = CMatrix(fileRows, fileColumns);
		ifstream inputStream(filename);
		if (inputStream.is_open())
		{
			streamoff CPos, NPos;
			CPos = inputStream.tellg();
			l = 0;
			while (inputStream.tellg() < filesize)
			{
				memset(line, 0, 1024);
				CPos = inputStream.tellg();
				inputStream.clear();
				inputStream.getline(line, 1024);
				l++;
				j = 0;
				i = 0;
				while ((line[i] != '\n' && line[i] != '\r' && line[i] != '\0'))
				{
					k = 0;

					memset(bindata, 0, 100);
					while ((line[i] != CSVSeparator) && (line[i] != '\n' && line[i] != '\r' && line[i] != '\0'))
					{
						if (line[i] == CSVFloatPoint)
						{
							bindata[k] = '.';
							i++;
							k++;
						}
						else
						{
							bindata[k] = line[i];
							k++;
							i++;
						}
					}
					if (line[i] != '\n' && line[i] != '\r')
					{
						if (line[i + 1] == CSVSeparator) line[i + 1] = '\r';
						i++;
					}
					fileData.Set(l-1, j, (MatrixType)atof(bindata));
					j++;
				}
				CPos = inputStream.tellg();
			}
			CSVFileName = filename;
		}
	}
	catch (const std::exception&)
	{
		throw;
	}
	return fileData;
}

bool CNeuralNetworkParameters::StoreDatafile(const string &filename)
{
	bool ret = true;
	try
	{
		InputData = make_shared<CMatrix>(LoadDatafile(filename));
	}
	catch (const std::exception&)
	{
		ret = false;
	}
	return ret;
}

void CNeuralNetworkParameters::SetInputData(const CMatrix& data)
{
	CMatrix tempData = data;
	InputData = make_shared<CMatrix>(data);
}

shared_ptr<CMatrix> CNeuralNetworkParameters::GetInputData()
{
	return InputData;
}

