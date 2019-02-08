//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include <vector>
#include <functional>
#include <immintrin.h>
#include "../Interfaces/IMatrix.h"
#include "../mtype.h"
#include "BlockMatrix.h"

namespace DeepTrainer::DynamicGraph::Matrix
{
	using namespace std;

	__m512d BlockMatrix::_mm512_gatheru_pd(void const * column, size_t offset = 8)
	{
		double tempColumn[8];
		for (int i = 0; i < 8; ++i)
		{
			tempColumn[i] = *((const double *)column + i * offset * sizeof(double));
		}
		return _mm512_loadu_pd((const double *)tempColumn);
	}

	__m256 BlockMatrix::_mm256_gatheru_ps(void const * column, size_t offset = 8)
	{
		float tempColumn[8];
		for (int i = 0; i < 7; ++i)
		{
			tempColumn[i] = *((const float *)column + i * offset * sizeof(float));
		}
		return _mm256_loadu_ps((const float *)tempColumn);
	}

	__m256d BlockMatrix::_mm256_gatheru_pd(void const * column, size_t offset = 4)
	{
		double tempColumn[4];
		for (int i = 0; i < 4; ++i)
		{
			tempColumn[i] = *((const double *)column + i * offset * sizeof(double));
		}
		return _mm256_loadu_pd((const double *)tempColumn);
	}

	__m128 BlockMatrix::_mm_gatheru_ps(void const * column, size_t offset = 4)
	{
		float tempColumn[4];
		for (int i = 0; i < 4; ++i)
		{
			tempColumn[i] = *((const float *)column + i * offset * sizeof(float));
		}
		return _mm_loadu_ps((const float *)tempColumn);
	}

	void BlockMatrix::_mm512_scatteru_pd(double * column, __m512d inVector, size_t offset = 8)
	{
		double tempColumn[8];
		_mm512_storeu_pd(tempColumn, inVector);
		for (int i = 0; i < 8; ++i)
		{
			column[i] = *((const double *)tempColumn + i * offset * sizeof(double));
		}
	}

	void BlockMatrix::_mm256_scatteru_ps(float * column, __m256 inVector, size_t offset = 8)
	{
		float tempColumn[8];
		_mm256_storeu_ps(tempColumn, inVector);
		for (int i = 0; i < 8; ++i)
		{
			column[i] = *((const float *)tempColumn + i * offset * sizeof(float));
		}
	}

	void BlockMatrix::_mm256_scatteru_pd(double * column, __m256d inVector, size_t offset = 4)
	{
		double tempColumn[4];
		_mm256_storeu_pd(tempColumn, inVector);
		for (int i = 0; i < 4; ++i)
		{
			column[i] = *((const double *)tempColumn + i * offset * sizeof(double));
		}
	}

	void BlockMatrix::_mm_scatteru_ps(float * column, __m128 inVector, size_t offset = 4)
	{
		float tempColumn[4];
		_mm_storeu_ps(tempColumn, inVector);
		for (int i = 0; i < 4; ++i)
		{
			column[i] = *((const float *)tempColumn + i * offset * sizeof(float));
		}
	}

	inline void BlockMatrix::MultiplyAndAddMM8x8D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
	{
		__m512d rightRow[8];
		__m512d resultRow[8];

		for (int i = 0; i < 8; ++i)
		{
			rightRow[i] = _mm512_loadu_pd((const float *)MatrixB.value8[i]);
			resultRow[i] = _mm512_loadu_pd((const float *)result.value8[i]);
		}
		for (int i = 0; i < 8; ++i)
		{
			for (int j = 0; j < 8; ++j)
			{
				resultRow[i] = _mm512_add_pd(resultRow[i], _mm512_mul_pd(rightRow[j], _mm512_set1_pd(MatrixA.value8[i][j])));
			}
			_mm512_storeu_pd((double *)result.value8[i], resultRow[i]);
		}
	}

	inline void BlockMatrix::MultiplyAndAddMM8x8F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
	{
		__m256 rightRow[8];
		__m256 resultRow[8];
		for (int i = 0; i < 8; ++i)
		{
			rightRow[i] = _mm256_loadu_ps((const float *)MatrixB.value8[i]);
			resultRow[i] = _mm256_loadu_ps((const float *)result.value8[i]);
		}
		for (int i = 0; i < 8; ++i)
		{
			for (int j = 0; j < 8; ++j)
			{
				resultRow[i] = _mm256_add_ps(resultRow[i], _mm256_mul_ps(rightRow[j], _mm256_set1_ps(MatrixA.value8[i][j])));
			}
			_mm256_storeu_ps((float *)result.value8[i], resultRow[i]);
		}
	}

	inline void BlockMatrix::MultiplyAndAddMM4x4D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
	{
		__m256d rightRow[4];
		__m256d resultRow[4];
		for (int i = 0; i < 4; ++i)
		{
			rightRow[i] = _mm256_loadu_pd((const double *)MatrixB.value4[i]);
			resultRow[i] = _mm256_loadu_pd((const double *)result.value4[i]);
		}
		for (int i = 0; i < 4; ++i)
		{
			for (int j = 0; j < 4; ++j)
			{
				resultRow[i] = _mm256_add_pd(resultRow[i], _mm256_mul_pd(rightRow[j], _mm256_set1_pd(MatrixA.value4[i][j])));
			}
			_mm256_storeu_pd((double *)result.value4[i], resultRow[i]);
		}
	}


	inline void BlockMatrix::MultiplyAndAddMM4x4F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
	{
		__m128 rightRow[4];
		__m128 resultRow[4];
		for (int i = 0; i < 4; ++i)
		{
			rightRow[i] = _mm_loadu_ps((const float *)MatrixB.value4[i]);
			resultRow[i] = _mm_loadu_ps((const float *)result.value4[i]);
		}
		for (int i = 0; i < 4; ++i)
		{
			for (int j = 0; j < 4; ++j)
			{
				resultRow[i] = _mm_add_ps(resultRow[i], _mm_mul_ps(rightRow[j], _mm_set1_ps(MatrixA.value4[i][j])));
			}
			_mm_storeu_ps((float *)result.value4[i], resultRow[i]);
		}
	}
}


