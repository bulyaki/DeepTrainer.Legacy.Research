//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include <vector>
#include <functional>
#include <algorithm>
#include <immintrin.h>
#include "mtype.h"
#include "IMatrix.h"
#include "BlockMatrix.h"

namespace DeepTrainer
{
	using namespace std;

	struct CudaBlockMatrix
	{
		union
		{
			MatrixType value[MatrixPartitionSize][MatrixPartitionSize];
			MatrixType all[MatrixPartitionSize*MatrixPartitionSize];
		};
	};

	struct BlockMatrix
	{
	private:
		union
		{
			MatrixType* valuePtr[MatrixPartitionSize][MatrixPartitionSize];
			MatrixType* allPtr[MatrixPartitionSize*MatrixPartitionSize];
		};
		const uint vectorSize = MatrixPartitionSize * MatrixPartitionSize;
	public:
		BlockMatrix(
			function<bool()> inIsTransposedProvider
		)
			: IsTransposed(inIsTransposedProvider)
		{
			fill_n(all, vectorSize, 0.0);
			//for (int i = 0; i < vectorSize; i++) allPtr[i] = &all[i];
			//transform(cbegin(all), cend(all), begin(allPtr), [&](MatrixType value) { return &value; });
		}

		union
		{
			MatrixType value[MatrixPartitionSize][MatrixPartitionSize];
			MatrixType all[MatrixPartitionSize*MatrixPartitionSize];
		};

		typedef void(BlockMatrix::*BlockMultiplyAndAddFunction)(BlockMatrix &, const BlockMatrix &, const BlockMatrix &);

		static BlockMultiplyAndAddFunction GetBlockMultiplyAndAddFunction()
		{
			if (MatrixPartitionSize == 4)
			{
				if (typeid(MatrixType) == typeid(float))
				{
					return &BlockMatrix::MultiplyAndAddMM4x4F;
				}
				else if (typeid(MatrixType) == typeid(double))
				{
					return &BlockMatrix::MultiplyAndAddMM4x4D;
				}
			}
			else if (MatrixPartitionSize == 8)
			{
				if (typeid(MatrixType) == typeid(float))
				{
					return &BlockMatrix::MultiplyAndAddMM8x8F;
				}
				else if (typeid(MatrixType) == typeid(double))
				{
					return &BlockMatrix::MultiplyAndAddMM8x8D;
				}
			}
		}

		function<bool()> IsTransposed;

		void MultiplyAndAddMM4x4F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB);
		void MultiplyAndAddMM4x4D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB);
		void MultiplyAndAddMM8x8F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB);
		void MultiplyAndAddMM8x8D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB);

		__m512d _mm512_gatheru_pd(void const * column, size_t offset);
		__m256 _mm256_gatheru_ps(void const * column, size_t offset);
		__m256d _mm256_gatheru_pd(void const * column, size_t offset);
		__m128 _mm_gatheru_ps(void const * column, size_t offset);

		void _mm512_scatteru_pd(double * column, __m512d inVector, size_t offset);
		void _mm256_scatteru_ps(float * column, __m256 inVector, size_t offset);
		void _mm256_scatteru_pd(double * column, __m256d inVector, size_t offset);
		void _mm_scatteru_ps(float * column, __m128 inVector, size_t offset);
	};
}
