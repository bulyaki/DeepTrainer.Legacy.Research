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
#include "../Interfaces/IMatrix.h"
#include "../mtype.h"
#include "BlockMatrix.h"

namespace DeepTrainer::DynamicGraph::Matrix
{
	using namespace std;

#if defined(DT_X86_INTRINSICS)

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
        rightRow[i] = _mm512_loadu_pd((const double *)MatrixB.value8[i]);
        resultRow[i] = _mm512_loadu_pd((const double *)result.value8[i]);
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

#elif defined(DT_ARM64_NEON)

inline void BlockMatrix::MultiplyAndAddMM8x8F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
    float32x4_t rightRowLo[8];
    float32x4_t rightRowHi[8];
    float32x4_t resultRowLo[8];
    float32x4_t resultRowHi[8];
    for (int r = 0; r < 8; ++r)
    {
        rightRowLo[r] = vld1q_f32((const float*)MatrixB.value8[r]);
        rightRowHi[r] = vld1q_f32(((const float*)MatrixB.value8[r]) + 4);
        resultRowLo[r] = vld1q_f32((const float*)result.value8[r]);
        resultRowHi[r] = vld1q_f32(((const float*)result.value8[r]) + 4);
    }
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            float32x4_t aij = vdupq_n_f32(MatrixA.value8[i][j]);
            resultRowLo[i] = vmlaq_f32(resultRowLo[i], rightRowLo[j], aij);
            resultRowHi[i] = vmlaq_f32(resultRowHi[i], rightRowHi[j], aij);
        }
        vst1q_f32((float*)result.value8[i], resultRowLo[i]);
        vst1q_f32(((float*)result.value8[i]) + 4, resultRowHi[i]);
    }
}

inline void BlockMatrix::MultiplyAndAddMM4x4F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
    float32x4_t rightRow[4];
    float32x4_t resultRow[4];
    for (int r = 0; r < 4; ++r)
    {
        rightRow[r] = vld1q_f32((const float*)MatrixB.value4[r]);
        resultRow[r] = vld1q_f32((const float*)result.value4[r]);
    }
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            float32x4_t aij = vdupq_n_f32(MatrixA.value4[i][j]);
            resultRow[i] = vmlaq_f32(resultRow[i], rightRow[j], aij);
        }
        vst1q_f32((float*)result.value4[i], resultRow[i]);
    }
}

inline void BlockMatrix::MultiplyAndAddMM8x8D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
    float64x2_t rightRow0[8], rightRow1[8], rightRow2[8], rightRow3[8];
    float64x2_t resultRow0[8], resultRow1[8], resultRow2[8], resultRow3[8];
    for (int r = 0; r < 8; ++r)
    {
        rightRow0[r] = vld1q_f64((const double*)MatrixB.value8[r] + 0);
        rightRow1[r] = vld1q_f64((const double*)MatrixB.value8[r] + 2);
        rightRow2[r] = vld1q_f64((const double*)MatrixB.value8[r] + 4);
        rightRow3[r] = vld1q_f64((const double*)MatrixB.value8[r] + 6);
        resultRow0[r] = vld1q_f64((const double*)result.value8[r] + 0);
        resultRow1[r] = vld1q_f64((const double*)result.value8[r] + 2);
        resultRow2[r] = vld1q_f64((const double*)result.value8[r] + 4);
        resultRow3[r] = vld1q_f64((const double*)result.value8[r] + 6);
    }
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            float64x2_t aij = vdupq_n_f64(MatrixA.value8[i][j]);
            resultRow0[i] = vmlaq_f64(resultRow0[i], rightRow0[j], aij);
            resultRow1[i] = vmlaq_f64(resultRow1[i], rightRow1[j], aij);
            resultRow2[i] = vmlaq_f64(resultRow2[i], rightRow2[j], aij);
            resultRow3[i] = vmlaq_f64(resultRow3[i], rightRow3[j], aij);
        }
        vst1q_f64((double*)result.value8[i] + 0, resultRow0[i]);
        vst1q_f64((double*)result.value8[i] + 2, resultRow1[i]);
        vst1q_f64((double*)result.value8[i] + 4, resultRow2[i]);
        vst1q_f64((double*)result.value8[i] + 6, resultRow3[i]);
    }
}

inline void BlockMatrix::MultiplyAndAddMM4x4D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
    float64x2_t rightRow0[4], rightRow1[4];
    float64x2_t resultRow0[4], resultRow1[4];
    for (int r = 0; r < 4; ++r)
    {
        rightRow0[r] = vld1q_f64((const double*)MatrixB.value4[r] + 0);
        rightRow1[r] = vld1q_f64((const double*)MatrixB.value4[r] + 2);
        resultRow0[r] = vld1q_f64((const double*)result.value4[r] + 0);
        resultRow1[r] = vld1q_f64((const double*)result.value4[r] + 2);
    }
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            float64x2_t aij = vdupq_n_f64(MatrixA.value4[i][j]);
            resultRow0[i] = vmlaq_f64(resultRow0[i], rightRow0[j], aij);
            resultRow1[i] = vmlaq_f64(resultRow1[i], rightRow1[j], aij);
        }
        vst1q_f64((double*)result.value4[i] + 0, resultRow0[i]);
        vst1q_f64((double*)result.value4[i] + 2, resultRow1[i]);
    }
}

#else

inline void BlockMatrix::MultiplyAndAddMM8x8F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
    for (int i = 0; i < 8; ++i)
    {
        for (int k = 0; k < 8; ++k)
        {
            float a = MatrixA.value8[i][k];
            for (int j = 0; j < 8; ++j)
            {
                result.value8[i][j] += a * MatrixB.value8[k][j];
            }
        }
    }
}

inline void BlockMatrix::MultiplyAndAddMM4x4F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
    for (int i = 0; i < 4; ++i)
    {
        for (int k = 0; k < 4; ++k)
        {
            float a = MatrixA.value4[i][k];
            for (int j = 0; j < 4; ++j)
            {
                result.value4[i][j] += a * MatrixB.value4[k][j];
            }
        }
    }
}

inline void BlockMatrix::MultiplyAndAddMM8x8D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
    for (int i = 0; i < 8; ++i)
    {
        for (int k = 0; k < 8; ++k)
        {
            double a = ((const double*)MatrixA.value8[i])[k];
            for (int j = 0; j < 8; ++j)
            {
                ((double*)result.value8[i])[j] += a * ((const double*)MatrixB.value8[k])[j];
            }
        }
    }
}

inline void BlockMatrix::MultiplyAndAddMM4x4D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
    for (int i = 0; i < 4; ++i)
    {
        for (int k = 0; k < 4; ++k)
        {
            double a = ((const double*)MatrixA.value4[i])[k];
            for (int j = 0; j < 4; ++j)
            {
                ((double*)result.value4[i])[j] += a * ((const double*)MatrixB.value4[k])[j];
            }
        }
    }
}

#endif
}


