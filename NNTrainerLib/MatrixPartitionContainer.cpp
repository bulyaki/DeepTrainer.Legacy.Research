//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <time.h>
#include <math.h>
#include <vector>
#include <memory>
#include <iterator>
#include <exception>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <numeric>
#include <functional>
#include <random>
#include <ppl.h>
#include <future>
#include "Matrix.h"
#include "MatrixPartitionContainer.h"

using namespace std;
using namespace Threading;

MatrixPartitionContainer::MatrixPartitionContainer(
	function<weak_ptr<vector<MatrixType>>()> inMatrixProvider,
	function<uint()> inColumnCountProvider,
	function<uint()> inRowCountProvider,
	function<uint()> inOriginalColumnCountProvider,
	function<bool()> inIsTransposedProvider)
	: MatrixProvider(inMatrixProvider)
	, RowCountProvider(inRowCountProvider)
	, ColumnCountProvider(inColumnCountProvider)
	, OriginalColumnCountProvider(inOriginalColumnCountProvider)
	, IsTransposedProvider(inIsTransposedProvider)
{
}

void MatrixPartitionContainer::UpdatePartitions()
{
	auto rows = RowCountProvider();
	auto columns = ColumnCountProvider();
	auto originalColumnCount = OriginalColumnCountProvider();
	PartitionedRows = rows / PartitionBlockSize + 1;
	PartitionedColumns = columns / PartitionBlockSize + 1;

	uint colFrom, colTo, rowFrom, rowTo, colIndex, rowIndex, column_product, i, j, ii, jj;

	if (!doPartitionsExist)
	{
		if (IsTransposedProvider())
		{
			if (auto matrix = MatrixProvider().lock())
			{
				for (i = 0; i < PartitionedRows; ++i)
				{
					rowFrom = i * PartitionBlockSize;
					rowTo = min(rowFrom + PartitionBlockSize, rows);
					vector<BlockMatrix> tempRow;
					vector<BlockMatrix> *ptrTempRow;
					if (Partitions.size() > i)
					{
						ptrTempRow = &Partitions[i];
					}
					else
					{
						ptrTempRow = &tempRow;
					}
					for (j = 0; j < PartitionedColumns; ++j)
					{
						BlockMatrix tempMat(IsTransposedProvider);
						BlockMatrix* ptrTempMat;
						if (ptrTempRow->size() > j)
						{
							ptrTempMat = &Partitions[i][j];
						}
						else
						{
							ptrTempMat = &tempMat;
						}

						colFrom = j * PartitionBlockSize;
						colTo = min(colFrom + PartitionBlockSize, columns);
						colIndex = 0;
						for (jj = colFrom; jj < colTo; ++jj)
						{
							rowIndex = 0;
							column_product = jj * originalColumnCount;
							for (ii = rowFrom; ii < rowTo; ++ii)
							{
								ptrTempMat->value[rowIndex][colIndex] = (*matrix)[column_product + ii];
								rowIndex++;
							}
							colIndex++;
						}
						if (ptrTempRow->size() <= j)
						{
							ptrTempRow->push_back(*ptrTempMat);
						}
					}
					if (Partitions.size() <= i)
					{
						Partitions.push_back(*ptrTempRow);
					}
				}
			}
		}
		else
		{
			if (auto matrix = MatrixProvider().lock())
			{
				for (i = 0; i < PartitionedRows; ++i)
				{
					rowFrom = i * PartitionBlockSize;
					rowTo = min(rowFrom + PartitionBlockSize, rows);
					vector<BlockMatrix> tempRow;
					vector<BlockMatrix> *ptrTempRow;
					if (Partitions.size() > i)
					{
						ptrTempRow = &Partitions[i];
					}
					else
					{
						ptrTempRow = &tempRow;
					}
					for (j = 0; j < PartitionedColumns; ++j)
					{
						BlockMatrix tempMat(IsTransposedProvider);
						BlockMatrix* ptrTempMat;
						if (ptrTempRow->size() > j)
						{
							ptrTempMat = &Partitions[i][j];
						}
						else
						{
							ptrTempMat = &tempMat;
						}

						colFrom = j * PartitionBlockSize;
						colTo = min(colFrom + PartitionBlockSize, columns);
						rowIndex = 0;
						for (ii = rowFrom; ii < rowTo; ++ii)
						{
							colIndex = 0;
							column_product = ii * OriginalColumnCountProvider();
							for (jj = colFrom; jj < colTo; ++jj)
							{
								ptrTempMat->value[rowIndex][colIndex] = (*matrix)[column_product + jj];
								colIndex++;
							}
							rowIndex++;
						}
						if (ptrTempRow->size() <= j)
						{
							ptrTempRow->push_back(*ptrTempMat);
						}
					}
					if (Partitions.size() <= i)
					{
						Partitions.push_back(*ptrTempRow);
					}
				}
			}
		}

		doPartitionsExist = true;
	}
	else
	{
		if (IsTransposedProvider())
		{
			if (auto matrix = MatrixProvider().lock())
			{
				for (i = 0; i < PartitionedRows; ++i)
				{
					rowFrom = i * PartitionBlockSize;
					rowTo = min(rowFrom + PartitionBlockSize, rows);
					for (j = 0; j < PartitionedColumns; ++j)
					{
						colFrom = j * PartitionBlockSize;
						colTo = min(colFrom + PartitionBlockSize, columns);
						colIndex = 0;
						for (jj = colFrom; jj < colTo; ++jj)
						{
							rowIndex = 0;
							column_product = jj * OriginalColumnCountProvider();
							for (ii = rowFrom; ii < rowTo; ++ii)
							{
								Partitions[i][j].value[rowIndex][colIndex] = (*matrix)[column_product + ii];
								rowIndex++;
							}
							colIndex++;
						}
					}
				}
			}
		}
		else
		{
			if (auto matrix = MatrixProvider().lock())
			{
				for (i = 0; i < PartitionedRows; ++i)
				{
					rowFrom = i * PartitionBlockSize;
					rowTo = min(rowFrom + PartitionBlockSize, rows);
					for (j = 0; j < PartitionedColumns; ++j)
					{
						colFrom = j * PartitionBlockSize;
						colTo = min(colFrom + PartitionBlockSize, columns);
						rowIndex = 0;
						for (ii = rowFrom; ii < rowTo; ++ii)
						{
							colIndex = 0;
							column_product = ii * OriginalColumnCountProvider();
							for (jj = colFrom; jj < colTo; ++jj)
							{
								Partitions[i][j].value[rowIndex][colIndex] = (*matrix)[column_product + jj];
								colIndex++;
							}
							rowIndex++;
						}
					}
				}
			}
		}
	}
}

void MatrixPartitionContainer::MultiplyAndAdd(CMatrix& outMatrix, IMatrix& inRightMatrix)
{
	auto lrows = RowCountProvider();
	auto lcolumns = ColumnCountProvider();
	auto rrows = inRightMatrix.GetRows();
	auto rcolumns = inRightMatrix.GetColumns();
	auto BlockMultiplyAndAdd = BlockMatrix::GetBlockMultiplyAndAddFunction();


	if (auto outPartitionContainer = outMatrix.GetPartitionContainer().lock())
	{
		if (auto inPartitionContainer = inRightMatrix.GetPartitionContainer().lock())
		{

			UpdatePartitions();
			inPartitionContainer->UpdatePartitions();

			uint column_product, i, j, t, r, c, ii, jj;

			if (auto resultMatrix = outPartitionContainer->MatrixProvider().lock())
			{
				for (j = 0; j < inPartitionContainer->PartitionedColumns; j++)
				{
					for (i = 0; i < PartitionedRows; i++)
					{
						BlockMatrix sum(IsTransposedProvider);

						for (t = 0; t < PartitionedColumns; t++)
						{
							(sum.*BlockMultiplyAndAdd)(sum, Partitions[i][t], inPartitionContainer->Partitions[t][j]);
						}
						for (ii = 0, r = i * PartitionBlockSize; ii < PartitionBlockSize && r < lrows; ++ii, r = i * PartitionBlockSize + ii)
						{
							column_product = r * rcolumns;
							for (jj = 0, c = j * PartitionBlockSize; jj < PartitionBlockSize && c < rcolumns; ++jj, c = j * PartitionBlockSize + jj)
							{
								(*resultMatrix)[column_product + c] = sum.value[ii][jj];
							}
						}
					}
				}
			}
		}
	}
}
