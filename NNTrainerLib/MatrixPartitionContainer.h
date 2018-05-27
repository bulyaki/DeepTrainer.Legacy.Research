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
#include <memory>
#include <vector>
#include <functional>
#include "IMatrix.h"
#include "BlockMatrix.h"
#include "mtype.h"

using namespace std;

namespace Threading { class Locker; }

//---------------------------------------------------------------------------

class MatrixPartitionContainer
{
public:
	MatrixPartitionContainer(
		function<weak_ptr<vector<MatrixType>>()> inMatrixProvider,
		function<uint()> inColumnCountProvider,
		function<uint()> inRowCountProvider,
		function<uint()> inOriginalColumnCountProvider,
		function<bool()> inIsTransposedProvider);

	vector<vector<BlockMatrix>> Partitions;
	uint PartitionedRows = 0;
	uint PartitionedColumns = 0;
	const int PartitionBlockSize = MatrixPartitionSize;
	void Invalidate() { doPartitionsExist = false; }
	void MultiplyAndAdd(CMatrix&, IMatrix&);

	function<uint()> RowCountProvider;
	function<uint()> ColumnCountProvider;
	function<uint()> OriginalColumnCountProvider;
	function<bool()> IsTransposedProvider;
	function<weak_ptr<vector<MatrixType>>()> MatrixProvider;

private:
	MatrixPartitionContainer() {};

	bool doPartitionsExist = false;
	typedef void(CMatrix::*BlockMultiplyAndAddFunction)(BlockMatrix &, const BlockMatrix &, const BlockMatrix &);

public:
	void UpdatePartitions();
	void CreatePartitions();
};
