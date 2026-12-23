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
#include <algorithm>

// Platform-specific SIMD includes
#if defined(_MSC_VER) || defined(__i386__) || defined(__x86_64__)
#define DT_X86_INTRINSICS 1
#include <immintrin.h>
#else
#undef DT_X86_INTRINSICS
#endif

#if defined(__APPLE__) && defined(__aarch64__)
#define DT_ARM64_NEON 1
#include <arm_neon.h>
#else
#undef DT_ARM64_NEON
#endif

#include "mtype.h"
#include "IMatrix.h"
#include "BlockMatrix.h"
#include "Globals.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		using namespace std;

		class BlockMatrix
		{
		private:
			const uint matrixPartitionSize;
			const uint vectorSize;
		public:
			BlockMatrix(function<bool()> inIsTransposedProvider, uint partitionSize = Globals::MatrixPartitionSize)
				: IsTransposed(inIsTransposedProvider)
				, matrixPartitionSize(partitionSize)
				, vectorSize(partitionSize*partitionSize)
			{
				fill_n(all, vectorSize, 0.0f);
			}

			MatrixType &At(int row, int col)
			{
				if (vectorSize == 4)
					return value4[row][col];
				else
					return value8[row][col];
			};
		public:
			union
			{
				MatrixType value4[4][4];
				MatrixType value8[8][8];
				MatrixType all[8 * 8];
			};

			typedef void(BlockMatrix::*BlockMultiplyAndAddFunction)(BlockMatrix &, const BlockMatrix &, const BlockMatrix &);

			static BlockMultiplyAndAddFunction GetBlockMultiplyAndAddFunction()
			{
				if (Globals::MatrixPartitionSize == 4)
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
				else if (Globals::MatrixPartitionSize == 8)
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
				return &BlockMatrix::MultiplyAndAddMM4x4F;
			}

			function<bool()> IsTransposed;

			DEEPTRAINER_API void MultiplyAndAddMM4x4F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB);
			DEEPTRAINER_API void MultiplyAndAddMM4x4D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB);
			DEEPTRAINER_API void MultiplyAndAddMM8x8F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB);
			DEEPTRAINER_API void MultiplyAndAddMM8x8D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB);

#if defined(DT_X86_INTRINSICS)
			__m512d _mm512_gatheru_pd(void const * column, size_t offset);
			__m256 _mm256_gatheru_ps(void const * column, size_t offset);
			__m256d _mm256_gatheru_pd(void const * column, size_t offset);
			__m128 _mm_gatheru_ps(void const * column, size_t offset);

			void _mm512_scatteru_pd(double * column, __m512d inVector, size_t offset);
			void _mm256_scatteru_ps(float * column, __m256 inVector, size_t offset);
			void _mm256_scatteru_pd(double * column, __m256d inVector, size_t offset);
			void _mm_scatteru_ps(float * column, __m128 inVector, size_t offset);
#endif
		};
	}
}
