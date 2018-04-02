//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <fstream>
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <time.h>
#include <iterator>
#include "NeuralNetworkTrainer.h"

#pragma hdrstop

//---------------------------------------------------------------------------
NeuralNetworkTrainer::NeuralNetworkTrainer()
	: CSVSeparator(','), CSVFloatPoint('.')
{

	NetworkParameters = nullptr;
	NeuralNetwork = nullptr;
	FileData = nullptr;
}
//---------------------------------------------------------------------------
NeuralNetworkTrainer::~NeuralNetworkTrainer()
{
	try
	{
		if (NetworkParameters != nullptr) delete NetworkParameters;
		if (NeuralNetwork != nullptr) delete NeuralNetwork;
		if (FileData != nullptr) delete FileData;
		if (TestIndex != nullptr) delete TestIndex;
		if (TrainIndex != nullptr) delete TrainIndex;
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::SetInputs(const unsigned int inputs)
{
	try
	{
		NetworkParameters->Set(1, 1, inputs);
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::SetOutputs(const unsigned int outputs)
{
	try
	{
		NetworkParameters->Set(1, NetworkParameters->Columns, outputs);
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::SaveNetwork(const string &filename)
{
	try
	{
		ofstream outputStream(filename, ofstream::out);
		if (outputStream)
		{
			WriteMatrix(outputStream, *NetworkParameters);
			WriteMatrix(outputStream, *(NeuralNetwork->InBounds));
			WriteMatrix(outputStream, *(NeuralNetwork->OutBounds));
			for (unsigned int layer = 1; layer < NeuralNetwork->Layers; layer++)
			{
				WriteMatrix(outputStream, *((*NeuralNetwork->Weight)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->WeightGradient)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->PreviousWeightGradient)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->WeightUpdate)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->PreviousWeightUpdate)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->MetaWeightGradient)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->Bias)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->BiasGradient)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->PreviousBiasGradient)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->BiasUpdate)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->PreviousBiasUpdate)[layer]));
				WriteMatrix(outputStream, *((*NeuralNetwork->MetaBiasGradient)[layer]));
			}
			outputStream.write((const char *)&NeuralNetwork->RPropUpdateIncrement, sizeof(MatrixType));
			outputStream.write((const char *)&NeuralNetwork->RPropUpdateDecrement, sizeof(MatrixType));
			outputStream.write((const char *)&NeuralNetwork->RPropMinUpdate, sizeof(MatrixType));
			outputStream.write((const char *)&NeuralNetwork->RPropMaxUpdate, sizeof(MatrixType));
			outputStream.write((const char *)&NeuralNetwork->TestSetRatio, sizeof(double));
			outputStream.write((const char *)&NeuralNetwork->TestingFrequency, sizeof(unsigned long));
			outputStream.write((const char *)&NeuralNetwork->LearnIterations, sizeof(unsigned long));
			outputStream.write((const char *)&NeuralNetwork->Iteration, sizeof(unsigned long));
			outputStream.write((const char *)&FileRows, sizeof(unsigned int));
			outputStream.write((const char *)&FileColumns, sizeof(unsigned int));
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::LoadNetwork(const string &filename)
{
	try
	{
		unsigned int Layers;
		ifstream inputStream(filename);
		inputStream.open(filename);
		if (inputStream.is_open())
		{
			UnLoadNetwork();
			inputStream.read((char *)&Layers, sizeof(unsigned int));
			NetworkParameters = new Matrix(1, Layers);
			*(NetworkParameters) = ReadMatrix(inputStream);
			NeuralNetwork = new ::NeuralNetwork(*(NetworkParameters));

			*(NeuralNetwork->InBounds) = ReadMatrix(inputStream);
			*(NeuralNetwork->OutBounds) = ReadMatrix(inputStream);
			for (unsigned int layer = 1; layer < Layers; layer++)
			{
				*((*NeuralNetwork->Weight)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->WeightGradient)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->PreviousWeightGradient)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->WeightUpdate)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->PreviousWeightUpdate)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->MetaWeightGradient)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->Bias)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->BiasGradient)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->PreviousBiasGradient)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->BiasUpdate)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->PreviousBiasUpdate)[layer]) = ReadMatrix(inputStream);
				*((*NeuralNetwork->MetaBiasGradient)[layer]) = ReadMatrix(inputStream);

			}
		}
		for (unsigned int layer = 1; layer < Layers; layer++)
		{
		}
		inputStream.read((char *)&NeuralNetwork->RPropUpdateIncrement, sizeof(MatrixType));
		inputStream.read((char *)&NeuralNetwork->RPropUpdateDecrement, sizeof(MatrixType));
		inputStream.read((char *)&NeuralNetwork->RPropMinUpdate, sizeof(MatrixType));
		inputStream.read((char *)&NeuralNetwork->RPropMaxUpdate, sizeof(MatrixType));
		inputStream.read((char *)&NeuralNetwork->TestSetRatio, sizeof(double));
		inputStream.read((char *)&NeuralNetwork->TestingFrequency, sizeof(unsigned long));
		inputStream.read((char *)&NeuralNetwork->LearnIterations, sizeof(unsigned long));
		inputStream.read((char *)&NeuralNetwork->Iteration, sizeof(unsigned long));
		inputStream.read((char *)&FileRows, sizeof(unsigned int));
		inputStream.read((char *)&FileColumns, sizeof(unsigned int));
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::UnLoadNetwork()
{
	if (NeuralNetwork != nullptr)
	{
		delete NeuralNetwork;
		NeuralNetwork = nullptr;
	}
	if (NetworkParameters != nullptr)
	{
		delete NetworkParameters;
		NetworkParameters = nullptr;
	}
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::WriteMatrix(ofstream &outputStream, const Matrix &Matrix)
{
	try
	{
		outputStream.write((const char *)&Matrix.Rows, sizeof(unsigned int));
		outputStream.write((const char *)&Matrix.Columns, sizeof(unsigned int));
		copy((*Matrix.matrix).begin(), (*Matrix.matrix).end(), ostream_iterator<int>(outputStream));
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
Matrix NeuralNetworkTrainer::ReadMatrix(ifstream &inputStream)
{
	try
	{
		unsigned int MaxRow, MaxColumn;
		inputStream.read((char *)&MaxRow, sizeof(unsigned int));
		inputStream.read((char *)&MaxColumn, sizeof(unsigned int));
		Matrix ret(MaxRow, MaxColumn);
		copy(istream_iterator<MatrixType>(inputStream), istream_iterator<MatrixType>(), back_inserter((*ret.matrix)));
		return ret;
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::InitNetwork()
{
	try
	{
		unsigned int Inputs = NetworkParameters->Get(1, 1);
		unsigned int Outputs = NetworkParameters->Get(1, NetworkParameters->Columns);
		Matrix *TempInputData = new Matrix(Inputs, FileRows);
		Matrix *TempTargetData = new Matrix(Outputs, FileRows);
		for (unsigned long columns = 1; columns <= FileRows; columns++)
		{
			for (unsigned long rows = 1; rows <= Inputs; rows++)
				TempInputData->Set(rows, columns, FileData->Get(columns, rows));
			for (unsigned long rows = 1; rows <= Outputs; rows++)
				TempTargetData->Set(rows, columns, FileData->Get(columns, Inputs + rows));
		}
		TempInputData->NormalizeRows(-0.9, 0.9, *(NeuralNetwork->InBounds));
		TempTargetData->NormalizeRows(-0.9, 0.9, *(NeuralNetwork->OutBounds));

		if (NeuralNetwork->TestSetRatio != 0)
		{
			double Step = 100.0 / NeuralNetwork->TestSetRatio;
			unsigned long MinStep = floor(Step);
			unsigned long MaxStep = ceil(Step);
			double Chance = Step - MinStep;
			double RandomNumber;
			unsigned long NextTestIndex = MaxStep;
			unsigned long TestCount = 0;
			unsigned long TrainCount = 0;

			srand(time(nullptr));

			for (unsigned long index = 1; index <= FileRows; index++)
			{
				if (index == NextTestIndex)
				{
					TestIndex[TestCount] = NextTestIndex;
					RandomNumber = (((double)rand() / ((double)RAND_MAX)));
					if (RandomNumber > Chance)
					{
						NextTestIndex += MaxStep;
					}
					else
					{
						NextTestIndex += MinStep;
					}
					TestCount++;
				}
				else
				{
					TrainIndex[TrainCount] = index;
					TrainCount++;
				}
			}
			NeuralNetwork->TestInputData = make_shared<Matrix>(Matrix(Inputs, TestCount));
			NeuralNetwork->TestTargetData = make_shared<Matrix>(Matrix(Outputs, TestCount));
			NeuralNetwork->TestOutputData = make_shared<Matrix>(Matrix(Outputs, TestCount));
			NeuralNetwork->InputData = make_shared<Matrix>(Matrix(Inputs, TrainCount));
			NeuralNetwork->TargetData = make_shared<Matrix>(Matrix(Outputs, TrainCount));
			NeuralNetwork->OutputData = make_shared<Matrix>(Matrix(Outputs, TrainCount));
			for (unsigned long columns = 1; columns <= TestCount; columns++)
			{
				for (unsigned long rows = 1; rows <= Inputs; rows++)
					NeuralNetwork->TestInputData->Set(rows, columns, TempInputData->Get(rows, TestIndex[columns - 1]));
				for (unsigned long rows = 1; rows <= Outputs; rows++)
					NeuralNetwork->TestTargetData->Set(rows, columns, TempTargetData->Get(rows, TestIndex[columns - 1]));
			}
			for (unsigned long columns = 1; columns <= TrainCount; columns++)
			{
				for (unsigned long rows = 1; rows <= Inputs; rows++)
				{
					NeuralNetwork->InputData->Set(rows, columns, TempInputData->Get(rows, TrainIndex[columns - 1]));
				}
				for (unsigned long rows = 1; rows <= Outputs; rows++)
				{
					NeuralNetwork->TargetData->Set(rows, columns, TempTargetData->Get(rows, TrainIndex[columns - 1]));
				}
			}
		}
		else
		{
			NeuralNetwork->InputData = make_shared<Matrix>(Matrix(Inputs, FileRows));
			NeuralNetwork->TargetData = make_shared<Matrix>(Matrix(Outputs, FileRows));
			NeuralNetwork->OutputData = make_shared<Matrix>(Matrix(Outputs, FileRows));
			for (unsigned long columns = 1; columns <= FileRows; columns++)
			{
				for (unsigned long rows = 1; rows <= Inputs; rows++)
				{
					NeuralNetwork->InputData->Set(rows, columns, TempInputData->Get(rows, columns));
				}
				for (unsigned long rows = 1; rows <= Outputs; rows++)
				{
					NeuralNetwork->TargetData->Set(rows, columns, TempTargetData->Get(rows, columns));
				}
			}
		}
		delete TempInputData;
		delete TempTargetData;
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void  NeuralNetworkTrainer::CreateNetwork(Matrix Parameters)
{
	try
	{
		NetworkParameters = new Matrix(Parameters);
		NetworkParameters->Set(1, 1, Parameters.Get(1, 1));
		NetworkParameters->Set(1, NetworkParameters->Columns, Parameters.Get(1, Parameters.Columns));
		NeuralNetwork = new ::NeuralNetwork(*NetworkParameters);
	}
	catch (const int e)
	{
		exit(e);
	}
}

long NeuralNetworkTrainer::GetFileSize(const string &filename) const
{
	ifstream file(filename, ios::binary | ios::ate);
	return file.tellg();
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::GetCSVColumns(const string &filename)
{
	try
	{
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
			FileColumns = i;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void NeuralNetworkTrainer::GetCSVRows(const string & filename)
{
	try
	{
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
			FileRows = i - 1;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Determines separators of a CSV file
//
void NeuralNetworkTrainer::GetCSVSeparator(const string &filename)
{
	try
	{
		char *fname;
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
void NeuralNetworkTrainer::UnLoadDatafile(void)
{
	try
	{
		delete FileData;
	}
	catch (const int e)
	{
		exit(e);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Reads CSV input file
//
void NeuralNetworkTrainer::LoadDatafile(const string &filename)
{
	try
	{
		double temp;
		int i, j, k, l;

		char line[1024];
		char bindata[100];
		GetCSVSeparator(filename);
		GetCSVColumns(filename);
		GetCSVRows(filename);
		const auto filesize = GetFileSize(filename);

		ifstream inputStream(filename);
		if (inputStream.is_open())
		{
			FileData = new Matrix(FileRows, FileColumns);
			TestIndex = new unsigned long[FileRows];
			TrainIndex = new unsigned long[FileRows];

			unsigned int CPos, NPos;
			l = 0;
			while (inputStream.tellg() < filesize)
			{
				memset(line, 0, 1024);
				CPos = inputStream.tellg();
				inputStream.read(line, 1024);
				l++;
				j = 0;
				i = 0;
				while ((line[i] != '\n'))
				{
					k = 0;

					memset(bindata, 0, 100);
					while ((line[i] != CSVSeparator) && (line[i] != '\n'))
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
					if (line[i] != '\n')
					{
						if (line[i + 1] == CSVSeparator) line[i + 1] = '\n';
						i++;
					}
					FileData->Set(l, j + 1, (MatrixType)atof(bindata));
					j++;
					NPos = (int)(strchr(line, 13) - line);
					inputStream.seekg(CPos + NPos + 2, ios::beg);
				}
			}
			CSVFileName = filename;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}


