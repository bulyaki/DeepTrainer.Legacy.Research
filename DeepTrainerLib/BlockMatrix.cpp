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
#include <immintrin.h>
#include "IMatrix.h"
#include "mtype.h"
#include "BlockMatrix.h"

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

void BlockMatrix::MultiplyAndAddMM8x8D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	__m512d rightRow[MatrixPartitionSize];
	__m512d resultRow[MatrixPartitionSize];

	for (int i = 0; i < MatrixPartitionSize; ++i)
	{
		rightRow[i] = _mm512_loadu_pd((const float *)MatrixB.value[i]);
		resultRow[i] = _mm512_loadu_pd((const float *)result.value[i]);
	}
	for (int i = 0; i < MatrixPartitionSize; ++i)
	{
		for (int j = 0; j < MatrixPartitionSize; ++j)
		{
			resultRow[i] = _mm512_add_pd(resultRow[i], _mm512_mul_pd(rightRow[j], _mm512_set1_pd(MatrixA.value[i][j])));
		}
		_mm512_storeu_pd((double *)result.value[i], resultRow[i]);
	}
}

/*
void BlockMatrix::MultiplyAndAddMM8x8F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	union _m256floats
	{
		__m256 all;
		__m128 split[2];
	};
	_m256floats rightRow[MatrixPartitionSize];
	_m256floats resultRow[MatrixPartitionSize];
	static const __m256i gather_offsets = _mm256_setr_epi32(0, 7, 15, 23, 31, 39, 47, 55);
	static const __m128i scatter_offsets = _mm_setr_epi32(0, 7, 15, 23);
	if (MatrixB.IsTransposed() && false)
	{
		for (int i = 0; i < MatrixPartitionSize; ++i)
		{
			rightRow[i].all = _mm256_i32gather_ps((const float *)&(MatrixB.value[0][i]), gather_offsets, sizeof(float));
			resultRow[i].all = _mm256_loadu_ps((const float *)result.value[i]);
			//resultRow[i].all = _mm256_i32gather_ps((const float *)&(result.value[0][i]), gather_offsets, sizeof(float));
		}
		for (int i = 0; i < MatrixPartitionSize; ++i)
		{
			for (int j = 0; j < MatrixPartitionSize; ++j)
			{
				resultRow[i].all = _mm256_add_ps(resultRow[i].all, _mm256_mul_ps(rightRow[j].all, _mm256_set1_ps(MatrixA.value[i][j])));
			}
			_mm256_storeu_ps((float *)result.value[i], resultRow[i].all);

#if defined(__AVX512VL__)
			_mm_i32scatter_ps((float *)&(result.value[0][i]), scatter_offsets, resultRow[i].split[0], sizeof(float));
			_mm_i32scatter_ps((float *)&(result.value[4][i]), scatter_offsets, resultRow[i].split[1], sizeof(float));
#else
			*(float*)(((char*)&(result.value[0][i])) + sizeof(float) * scatter_offsets.m128i_i32[0]) = resultRow[i].split[0].m128_i32[0];
			*(float*)(((char*)&(result.value[0][i])) + sizeof(float) * scatter_offsets.m128i_i32[1]) = resultRow[i].split[0].m128_i32[1];
			*(float*)(((char*)&(result.value[0][i])) + sizeof(float) * scatter_offsets.m128i_i32[2]) = resultRow[i].split[0].m128_i32[2];
			*(float*)(((char*)&(result.value[0][i])) + sizeof(float) * scatter_offsets.m128i_i32[3]) = resultRow[i].split[0].m128_i32[3];

			*(float*)(((char*)&(result.value[4][i])) + sizeof(float) * scatter_offsets.m128i_i32[0]) = resultRow[i].split[1].m128_i32[0];
			*(float*)(((char*)&(result.value[4][i])) + sizeof(float) * scatter_offsets.m128i_i32[1]) = resultRow[i].split[1].m128_i32[1];
			*(float*)(((char*)&(result.value[4][i])) + sizeof(float) * scatter_offsets.m128i_i32[2]) = resultRow[i].split[1].m128_i32[2];
			*(float*)(((char*)&(result.value[4][i])) + sizeof(float) * scatter_offsets.m128i_i32[3]) = resultRow[i].split[1].m128_i32[3];
#endif

		}
	}
	else 
	{
		for (int i = 0; i < MatrixPartitionSize; ++i)
		{
			rightRow[i].all = _mm256_loadu_ps((const float *)MatrixB.value[i]);
			resultRow[i].all = _mm256_loadu_ps((const float *)result.value[i]);
		}
		for (int i = 0; i < MatrixPartitionSize; ++i)
		{
			for (int j = 0; j < MatrixPartitionSize; ++j)
			{
				resultRow[i].all = _mm256_add_ps(resultRow[i].all, _mm256_mul_ps(rightRow[j].all, _mm256_set1_ps(MatrixA.value[i][j])));
			}
			_mm256_storeu_ps((float *)result.value[i], resultRow[i].all);
		}
	}
}
*/

void BlockMatrix::MultiplyAndAddMM8x8F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	__m256 rightRow[MatrixPartitionSize];
	__m256 resultRow[MatrixPartitionSize];
	for (int i = 0; i < MatrixPartitionSize; ++i)
	{
		rightRow[i] = _mm256_loadu_ps((const float *)MatrixB.value[i]);
		resultRow[i] = _mm256_loadu_ps((const float *)result.value[i]);
	}
	for (int i = 0; i < MatrixPartitionSize; ++i)
	{
		for (int j = 0; j < MatrixPartitionSize; ++j)
		{
			resultRow[i] = _mm256_add_ps(resultRow[i], _mm256_mul_ps(rightRow[j], _mm256_set1_ps(MatrixA.value[i][j])));
		}
		_mm256_storeu_ps((float *)result.value[i], resultRow[i]);
	}
}

void BlockMatrix::MultiplyAndAddMM4x4D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	__m256d rightRow[MatrixPartitionSize];
	__m256d resultRow[MatrixPartitionSize];
	for (int i = 0; i < MatrixPartitionSize; ++i)
	{
		rightRow[i] = _mm256_loadu_pd((const double *)MatrixB.value[i]);
		resultRow[i] = _mm256_loadu_pd((const double *)result.value[i]);
	}
	for (int i = 0; i < MatrixPartitionSize; ++i)
	{
		for (int j = 0; j < MatrixPartitionSize; ++j)
		{
			resultRow[i] = _mm256_add_pd(resultRow[i], _mm256_mul_pd(rightRow[j], _mm256_set1_pd(MatrixA.value[i][j])));
		}
		_mm256_storeu_pd((double *)result.value[i], resultRow[i]);
	}
}


void BlockMatrix::MultiplyAndAddMM4x4F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	__m128 rightRow[MatrixPartitionSize];
	__m128 resultRow[MatrixPartitionSize];
	for (int i = 0; i < MatrixPartitionSize; ++i)
	{
		rightRow[i] = _mm_loadu_ps((const float *)MatrixB.value[i]);
		resultRow[i] = _mm_loadu_ps((const float *)result.value[i]);
	}
	for (int i = 0; i < MatrixPartitionSize; ++i)
	{
		for (int j = 0; j < MatrixPartitionSize; ++j)
		{
			resultRow[i] = _mm_add_ps(resultRow[i], _mm_mul_ps(rightRow[j], _mm_set1_ps(MatrixA.value[i][j])));
		}
		_mm_storeu_ps((float *)result.value[i], resultRow[i]);
	}
}


/*
void GPU_Multi(vector<MatrixType> &M, vector<MatrixType> &N, vector<MatrixType> &P, size_t num_mat, mytype alpha, mytype beta)
{
	size_t pr, pc, mc = MatrixPartitionSize;
	cudaMalloc(&d_A, nr_rows_A * nr_cols_A * sizeof(float));
	cudaMalloc(&d_B, nr_rows_B * nr_cols_B * sizeof(float));
	cudaMalloc(&d_C, nr_rows_C * nr_cols_C * sizeof(float));
	cudaMemcpy(d_A, h_A, nr_rows_A * nr_cols_A * sizeof(float), cudaMemcpyHostToDevice);
	cudaMemcpy(d_B, h_B, nr_rows_B * nr_cols_B * sizeof(float), cudaMemcpyHostToDevice);

	mytype *devM[num_mat];
	mytype *devN[num_mat];
	mytype *devP[num_mat];
	size_t p_size = sizeof(mytype) *pr*pc;
	size_t m_size = sizeof(mytype) *pr*mc;
	size_t n_size = sizeof(mytype) *mc*pc;
	const mytype **d_Marray, **d_Narray;
	mytype **d_Parray;
	cublasHandle_t myhandle;
	cublasStatus_t cublas_result;

	for (int i = 0; i < num_mat; i++)
	{
		cudaMalloc((void**)&devM[i], m_size);
		cudaMalloc((void**)&devN[i], n_size);
		cudaMalloc((void**)&devP[i], p_size);
	}
	cudaMalloc((void**)&d_Marray, num_mat * sizeof(mytype *));
	cudaMalloc((void**)&d_Narray, num_mat * sizeof(mytype *));
	cudaMalloc((void**)&d_Parray, num_mat * sizeof(mytype *));
	cudaCheckErrors("cudaMalloc fail");
	for (int i = 0; i < num_mat; i++)
	{
		cudaMemcpy(devM[i], M[i], m_size, cudaMemcpyHostToDevice);
		cudaMemcpy(devN[i], N[i], n_size, cudaMemcpyHostToDevice);
		cudaMemcpy(devP[i], P[i], p_size, cudaMemcpyHostToDevice);
	}
	cudaMemcpy(d_Marray, devM, num_mat * sizeof(mytype *), cudaMemcpyHostToDevice);
	cudaMemcpy(d_Narray, devN, num_mat * sizeof(mytype *), cudaMemcpyHostToDevice);
	cudaMemcpy(d_Parray, devP, num_mat * sizeof(mytype *), cudaMemcpyHostToDevice);
	cudaCheckErrors("cudaMemcpy H2D fail");
	cublas_result = cublasCreate(&myhandle);
	assert(cublas_result == CUBLAS_STATUS_SUCCESS);
	// change to    cublasDgemmBatched for double
	cublas_result = cublasSgemmBatched(myhandle, CUBLAS_OP_N, CUBLAS_OP_N, pr, pc, mc, &alpha, d_Marray, pr, d_Narray, mc, &beta, d_Parray, pr, num_mat);
	assert(cublas_result == CUBLAS_STATUS_SUCCESS);

	for (int i = 0; i < num_mat; i++)
	{
		cudaMemcpy(P[i], devP[i], p_size, cudaMemcpyDeviceToHost);
		cudaFree(devM[i]);
		cudaFree(devN[i]);
		cudaFree(devP[i]);
	}
	cudaFree(d_Marray);
	cudaFree(d_Narray);
	cudaFree(d_Parray);
	cudaCheckErrors("cudaMemcpy D2H fail");
}


void GPU_fill_rand(float *A, int nr_rows_A, int nr_cols_A)
{
	// Create a pseudo-random number generator
	curandGenerator_t prng;
	curandCreateGenerator(&prng, CURAND_RNG_PSEUDO_DEFAULT);

	// Set the seed for the random number generator using the system clock
	curandSetPseudoRandomGeneratorSeed(prng, (unsigned long long) clock());

	// Fill the array with random numbers on the device
	curandGenerateUniform(prng, A, nr_rows_A * nr_cols_A);

}
*/
