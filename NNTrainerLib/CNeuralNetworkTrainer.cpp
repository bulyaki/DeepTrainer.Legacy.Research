//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <fstream>
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <time.h>
#include <iterator>
#include "CNeuralNetworkTrainer.h"

#pragma hdrstop


CNeuralNetworkTrainer::CNeuralNetworkTrainer(const CNeuralNetwork& neuralNetwork) : 
	CSVSeparator(','), 
	CSVFloatPoint('.'),
	NeuronCounts(make_shared<vector<unsigned int>>(neuralNetwork.NeuronCounts)),
	NeuralNetwork(make_shared<CNeuralNetwork>(neuralNetwork))
{
}

CNeuralNetworkTrainer::~CNeuralNetworkTrainer()
{
}

void CNeuralNetworkTrainer::SetInputs(const unsigned int inputs)
{
	InputCount = inputs;
}

void CNeuralNetworkTrainer::SetOutputs(const unsigned int outputs)
{
	OutputCount = outputs;
}

//---------------------------------------------------------------------------
void  CNeuralNetworkTrainer::CreateNetwork(const vector<unsigned int> &layers)
{
	try
	{
		NeuronCounts = make_shared<vector<unsigned int>>(layers);
		NeuralNetwork = make_shared<::CNeuralNetwork>(layers);
	}
	catch (const int e)
	{
		exit(e);
	}
}

long CNeuralNetworkTrainer::GetFileSize(const string &filename) const
{
	ifstream file(filename, ios::binary | ios::ate);
	return (long)file.tellg();
}
//---------------------------------------------------------------------------
unsigned int CNeuralNetworkTrainer::GetCSVColumns(const string &filename)
{
	try
	{
		unsigned int fileColumns = 0;
		auto fileSize = GetFileSize(filename);
		ifstream inputStream(filename);
		if (inputStream.is_open())
		{
			char tempchar = 'A', lastchar;
			inputStream.clear();
			inputStream.seekg(0, ios::beg);
			unsigned int i = 0;
			do
			{
				lastchar = tempchar;
				inputStream.read(&tempchar, 1);
				if (tempchar == CSVSeparator)
				{
					if (lastchar == CSVSeparator)
					{
						i--;
					}
					else i++;
				}
			}
			while ((inputStream.tellg() < fileSize) && (tempchar != '\n') && !((lastchar == CSVSeparator) && (tempchar == CSVSeparator)));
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
//---------------------------------------------------------------------------
unsigned int CNeuralNetworkTrainer::GetCSVRows(const string & filename)
{
	try
	{
		unsigned int fileRows = 0;
		ifstream inputStream(filename);
		if (inputStream.is_open())
		{
			auto tempchar = 'A';
			auto lastchar = char(0);
			const auto filesize = GetFileSize(filename);
			inputStream.clear();
			inputStream.seekg(0, ios::beg);
			unsigned int i = 0;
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
void CNeuralNetworkTrainer::GetCSVSeparator(const string &filename)
{
	try
	{
		ifstream inputStream(filename);
		if (inputStream.is_open())
		{
			unsigned int i = 0;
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
					*((char *)&CSVSeparator) = ',';
					*((char *)&CSVFloatPoint) = '.';
					separator_found = 1;
				}
				if (temp == ';')
				{
					*((char *)&CSVSeparator) = ';';
					*((char *)&CSVFloatPoint) = ',';
					separator_found = 1;
				}
				if (temp == ',')
				{
					i++;
					if (i == 2)
					{
						*((char *)&CSVSeparator) = ',';
						*((char *)&CSVFloatPoint) = '.';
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
void CNeuralNetworkTrainer::UnLoadDatafile(void)
{
}

///////////////////////////////////////////////////////////////////////////////
// Reads CSV input file
//
CMatrix CNeuralNetworkTrainer::LoadDatafile(const string &filename)
{
	try
	{
		int i, j, k, l;

		char line[1024];
		char bindata[100];
		GetCSVSeparator(filename);
		unsigned int fileColumns = GetCSVColumns(filename);
		unsigned int fileRows = GetCSVRows(filename);
		const auto filesize = GetFileSize(filename);
		CMatrix fileData(fileRows, fileColumns);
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
					//NPos = (int)(strchr(line, '\n') - line);
					//inputStream.seekg(CPos + NPos + 2, ios::beg);
				}
				CPos = inputStream.tellg();
			}
			CSVFileName = filename;
		}
		return fileData;
	}
	catch (const int e)
	{
		exit(e);
	}
}


