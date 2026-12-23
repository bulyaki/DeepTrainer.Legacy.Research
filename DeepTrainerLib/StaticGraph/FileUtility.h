//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#ifndef DEEPTRAINER_API
#if defined(_WIN32) || defined(_MSC_VER)
#ifdef NNTRAINERLIB_EXPORTS
#define DEEPTRAINER_API __declspec(dllexport)
#else
#define DEEPTRAINER_API __declspec(dllimport)
#endif
#else
#define DEEPTRAINER_API __attribute__((visibility("default")))
#endif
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
	namespace StaticGraph
	{
		using namespace std;

		class FileUtility
		{
		public:
			static uint GetCSVRows(const string& filename)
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
						} while (inputStream.tellg() < filesize);
						i++;
						fileRows = i - 1;
					}
					return fileRows;
				}
				catch (const int e)
				{
					exit(e);
				}
			};

			static uint GetCSVColumns(const string& filename)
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
						} while ((inputStream.tellg() < fileSize) && (tempchar != '\n') && !((lastchar == separator) && (tempchar == separator)));
						i++;
						fileColumns = i;
					}
					return fileColumns;
				}
				catch (const int e)
				{
					exit(e);
				}
			};

			///////////////////////////////////////////////////////////////////////////////
			// Determines separators of a CSV file
			//
			static void GetCSVSeparator(const string& filename, char& separator, char& floatPoint)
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
						} while (inputStream.tellg() < filesize && separator_found == 0);
					}
				}
				catch (const int e)
				{
					exit(e);
				}
			};

			static long GetFileSize(const string &filename)
			{
				ifstream file(filename, ios::binary | ios::ate);
				return (long)file.tellg();
			};

			///////////////////////////////////////////////////////////////////////////////
			// Reads CSV input file
			//
			static CMatrix LoadDatafile(const string &filename)
			{
				char CSVSeparator;
				char CSVFloatPoint;
				string CSVFileName;

				try
				{
					int i, j, k, l;

					char line[1024];
					char bindata[100];
					GetCSVSeparator(filename, CSVSeparator, CSVFloatPoint);
					uint fileColumns = GetCSVColumns(filename);
					uint fileRows = GetCSVRows(filename);
					const auto filesize = GetFileSize(filename);
					CMatrix fileData(fileRows, fileColumns);
					ifstream inputStream(filename);
					if (inputStream.is_open())
					{
						streamoff CPos = inputStream.tellg();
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
								fileData.Set(l - 1, j, (MatrixType)atof(bindata));
								j++;
							}
							CPos = inputStream.tellg();
						}
						CSVFileName = filename;
					}
					return fileData;
				}
				catch (const std::exception&)
				{
					throw;
				}
				return CMatrix(0);
			};
		};
	}
}
