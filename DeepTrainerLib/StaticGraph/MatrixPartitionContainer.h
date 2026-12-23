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

namespace DeepTrainer
{
	namespace StaticGraph
	{
		using namespace std;

		namespace Threading { class Locker; }

		class MatrixPartitionContainer
		{
		public:
			MatrixPartitionContainer(
				function<weak_ptr<Vector<MatrixType>>()> inMatrixProvider,
				function<uint()> inColumnCountProvider,
				function<uint()> inRowCountProvider,
				function<uint()> inOriginalColumnCountProvider,
				function<bool()> inIsTransposedProvider);

			vector<vector<BlockMatrix>> Partitions;
			uint PartitionedRows = 0;
			uint PartitionedColumns = 0;
			const int PartitionBlockSize = Globals::MatrixPartitionSize;
			void Invalidate() { doPartitionsExist = false; }
			void MultiplyAndAdd(CMatrix&, IMatrix&);
#ifdef __DEEPTRAINERCUDA__
			void CUDAMultiply(CMatrix& inLeftMatrix, IMatrix& inRightMatrix, CMatrix& outMatrix);
#endif
			function<uint()> RowCountProvider;
			function<uint()> ColumnCountProvider;
			function<uint()> OriginalColumnCountProvider;
			function<bool()> IsTransposedProvider;
			function<weak_ptr<Vector<MatrixType>>()> MatrixProvider;

		private:
			MatrixPartitionContainer() {};

			bool doPartitionsExist = false;
			typedef void(CMatrix::*BlockMultiplyAndAddFunction)(BlockMatrix &, const BlockMatrix &, const BlockMatrix &);

		public:
			void UpdatePartitions();
			void CreatePartitions();
		};
	}
}
