//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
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
#include <future>
#include "Matrix.h"
#include "MatrixPartitionContainer.h"

#if defined(_MSC_VER) || defined(__i386__) || defined(__x86_64__)
#include <ppl.h>
#endif

#ifdef __DEEPTRAINERCUDA__
#include "cuda_runtime.h"
#include "../DeepTrainerLibCUDA/cudaMatrixMultiplierKernel.cuh"
#endif

namespace DeepTrainer::StaticGraph
{
	using namespace std;
	using namespace Threading;

	MatrixPartitionContainer::MatrixPartitionContainer(
		function<weak_ptr<Vector<MatrixType>>()> inMatrixProvider,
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

	void MatrixPartitionContainer::CreatePartitions()
	{
		uint colFrom, colTo, rowFrom, rowTo, colIndex, rowIndex, column_product, i, j, ii, jj;

		if (doPartitionsExist) return;

		auto rows = RowCountProvider();
		auto columns = ColumnCountProvider();
		auto originalColumnCount = OriginalColumnCountProvider();
		PartitionedRows = rows / PartitionBlockSize + 1;
		PartitionedColumns = columns / PartitionBlockSize + 1;

		if (auto matrix = MatrixProvider().lock())
		{
			for (i = 0; i < PartitionedRows; ++i)
			{
				rowFrom = i * PartitionBlockSize;
				rowTo = std::min(rowFrom + PartitionBlockSize, rows);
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
					colTo = std::min(colFrom + PartitionBlockSize, columns);
					rowIndex = 0;
					for (ii = rowFrom; ii < rowTo; ++ii)
					{
						colIndex = 0;
						column_product = ii * originalColumnCount;
						for (jj = colFrom; jj < colTo; ++jj)
						{
							(*ptrTempMat).At(rowIndex, colIndex) = (*matrix)[column_product + jj];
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
		doPartitionsExist = true;
	}

	void MatrixPartitionContainer::UpdatePartitions()
	{
		uint colFrom, colTo, rowFrom, rowTo, colIndex, rowIndex, column_product, i, j, ii, jj;

		auto rows = RowCountProvider();
		auto columns = ColumnCountProvider();
		auto originalColumnCount = OriginalColumnCountProvider();
		PartitionedRows = rows / PartitionBlockSize + 1;
		PartitionedColumns = columns / PartitionBlockSize + 1;

		CreatePartitions();

		if (auto matrix = MatrixProvider().lock())
		{
			for (i = 0; i < PartitionedRows; ++i)
			{
				rowFrom = i * PartitionBlockSize;
				rowTo = std::min(rowFrom + PartitionBlockSize, rows);
				for (j = 0; j < PartitionedColumns; ++j)
				{
					colFrom = j * PartitionBlockSize;
					colTo = std::min(colFrom + PartitionBlockSize, columns);
					rowIndex = 0;
					for (ii = rowFrom; ii < rowTo; ++ii)
					{
						colIndex = 0;
						column_product = ii * originalColumnCount;
						for (jj = colFrom; jj < colTo; ++jj)
						{
							Partitions[i][j].At(rowIndex, colIndex) = (*matrix)[column_product + jj];
							colIndex++;
						}
						rowIndex++;
					}
				}
			}
		}
	}

#ifdef __DEEPTRAINERCUDA__
	void MatrixPartitionContainer::CUDAMultiply(CMatrix& inLeftMatrix, CMatrix& inRightMatrix, CMatrix& outMatrix)
	{
		auto lrows = RowCountProvider();
		auto lcolumns = ColumnCountProvider();
		auto rrows = inRightMatrix.GetRows();
		auto rcolumns = inRightMatrix.GetColumns();
		KernelCudaMatrix cmA, cmB, cmC;
		cmA.height = inLeftMatrix.GetRows();
		cmA.width = inLeftMatrix.GetColumns();
		cmA.values = inLeftMatrix.GetVector()->data();
		cmB.height = inRightMatrix.GetRows();
		cmB.width = inRightMatrix.GetColumns();
		cmB.values = inRightMatrix.GetVector()->data();
		cmC.height = outMatrix.GetRows();
		cmC.width = outMatrix.GetColumns();
		cmC.values = outMatrix.GetVector()->data();
		
		MatMul(cmA, cmB, cmC);

		for (int i = 0; i < outMatrix.GetVector()->size(); ++i)
		{
			outMatrix.GetVector()->data()[i] = cmC.values[i];
		}
	}
#endif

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
							for (ii = 0, r = i * (uint)PartitionBlockSize; ii < (uint)PartitionBlockSize && r < lrows; ++ii, r = i * (uint)PartitionBlockSize + ii)
							{
								column_product = r * rcolumns;
								for (jj = 0, c = j * (uint)PartitionBlockSize; jj < (uint)PartitionBlockSize && c < rcolumns; ++jj, c = j * (uint)PartitionBlockSize + jj)
								{
									(*resultMatrix)[column_product + c] = sum.At(ii, jj);
								}
							}
						}
					}
				}
			}
		}
	}
}