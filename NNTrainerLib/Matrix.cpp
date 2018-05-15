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
#include <immintrin.h>
#include "Matrix.h"
#include "Locker.h"



using namespace std;
using namespace Threading;

CMatrix CMatrix::Create(uint rows, uint columns)
{
	return CMatrix(rows, columns);
}

CMatrix CMatrix::Create(uint size)
{
	return CMatrix(size);
}

CMatrix::CMatrix(uint rows, uint columns) :
	Transposed(false),
	Rows(rows),
	Columns(columns),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>())),
	locker(make_unique<Threading::Locker>())
{
	matrix->resize(Rows*Columns);
}

CMatrix::CMatrix(uint size) :
	Transposed(false),
	Rows(size),
	Columns(size),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>())),
	locker(make_unique<Threading::Locker>())
{
	matrix->resize(Rows*Columns);
}

CMatrix::CMatrix(const IMatrix &other) :
	Transposed(other.IsTransposed()),
	Rows(other.GetRows()),
	Columns(other.GetColumns()),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>())),
	locker(make_unique<Threading::Locker>())
{
	matrix->resize(Rows*Columns);
	copy(other.OriginalCBegin(), other.OriginalCEnd(), matrix->begin());
}

CMatrix::CMatrix(const CMatrix &other) :
	Transposed(other.IsTransposed()),
	Rows(other.GetRows()),
	Columns(other.GetColumns()),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>())),
	locker(make_unique<Threading::Locker>())
{
	matrix->resize(Rows*Columns);
	copy(other.OriginalCBegin(), other.OriginalCEnd(), matrix->begin());
}

CMatrix::CMatrix(CMatrix &&other) :
	Transposed(other.IsTransposed()),
	Rows(other.GetRows()),
	Columns(other.GetColumns()),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>())),
	locker(make_unique<Threading::Locker>())
{
	matrix->resize(Rows*Columns);
	matrix = move(other.matrix);
	other.Destroy();
}

CMatrix::CMatrix(IMatrix &&other) :
	Transposed(other.IsTransposed()),
	Rows(other.GetRows()),
	Columns(other.GetColumns()),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>())),
	locker(make_unique<Threading::Locker>())
{
	matrix->resize(Rows*Columns);
	CMatrix &&tempRvalue = (CMatrix &&)other;
	matrix = move(tempRvalue.matrix);
	other.Destroy();
}

CMatrix::~CMatrix()
{
	Destroy();
}

void CMatrix::Destroy()
{
	Rows = 0;
	Columns = 0;
	matrix = nullptr;
}

IMatrix& CMatrix::operator=(const IMatrix &other)
{
	if (this != &other)
	{
		if ((Rows != other.GetRows()) || (Columns != other.GetColumns()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}
		locker = make_unique<Threading::Locker>();
		matrix->resize(Rows*Columns);
		Transposed = other.IsTransposed();
		copy(other.OriginalCBegin(), other.OriginalCEnd(), matrix->begin());
	}
	return *this;
}

IMatrix& CMatrix::operator=(const CMatrix &other)
{
	if (this != &other)
	{
		if ((Rows != other.GetRows()) || (Columns != other.GetColumns()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}
		locker = make_unique<Threading::Locker>();
		matrix->resize(Rows*Columns);
		Transposed = other.IsTransposed();
		copy(other.OriginalCBegin(), other.OriginalCEnd(), matrix->begin());
	}
	return *this;
}


IMatrix& CMatrix::operator=(IMatrix &&other)
{
	return operator=((CMatrix &&)other);
}

IMatrix& CMatrix::operator=(CMatrix &&other)
{
	if (this != &other)
	{
		if ((Rows != other.GetRows()) || (Columns != other.GetColumns()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}
		locker = make_unique<Threading::Locker>();
		matrix->resize(Rows*Columns);
		Transposed = other.IsTransposed();
		matrix = move(other.matrix);
		other.Destroy();
	}
	return *this;
}

IMatrix& CMatrix::operator=(MatrixType scalar)
{
	Lock lock(*locker);
	fill(Begin(), End(), scalar);
	return *this;
}

CMatrix CMatrix::operator-()
{
	CMatrix ret(GetRows(), GetColumns());
	transform(CBegin(), CEnd(), ret.Begin(), [](MatrixType i) { return -i;});
	return ret;
}

CMatrix CMatrix::operator-(MatrixType scalar)
{
	CMatrix ret(GetRows(), GetColumns());
	transform(CBegin(), CEnd(), ret.Begin(), [scalar](MatrixType i) { return i - scalar;});
	return ret;
}

/*
void GPU_Multi(vector<MatrixType> &M, vector<MatrixType> &N, vector<MatrixType> &P, size_t pr, size_t pc, size_t mc, size_t num_mat, mytype alpha, mytype beta)
{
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

CMatrix::BlockMultiplyAndAddFunction CMatrix::GetBlockMultiplyAndAddFunction()
{
	if (MatrixPartitionSize == 4)
	{
		if (typeid(MatrixType) == typeid(float))
		{
			return &CMatrix::MultiplyAndAddMM4x4F;
		}
		else if (typeid(MatrixType) == typeid(double))
		{
			return &CMatrix::MultiplyAndAddMM4x4D;
		}
	}
	else if (MatrixPartitionSize == 8)
	{
		if (typeid(MatrixType) == typeid(float))
		{
			return &CMatrix::MultiplyAndAddMM8x8F;
		}
		else if (typeid(MatrixType) == typeid(double))
		{
			return &CMatrix::MultiplyAndAddMM8x8D;
		}
	}
}

void CMatrix::MultiplyAndAddMM8x8D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	__m512d rightRow0 = _mm512_loadu_pd((const double *)MatrixB.value[0]);
	__m512d rightRow1 = _mm512_loadu_pd((const double *)MatrixB.value[1]);
	__m512d rightRow2 = _mm512_loadu_pd((const double *)MatrixB.value[2]);
	__m512d rightRow3 = _mm512_loadu_pd((const double *)MatrixB.value[3]);
	__m512d rightRow4 = _mm512_loadu_pd((const double *)MatrixB.value[4]);
	__m512d rightRow5 = _mm512_loadu_pd((const double *)MatrixB.value[5]);
	__m512d rightRow6 = _mm512_loadu_pd((const double *)MatrixB.value[6]);
	__m512d rightRow7 = _mm512_loadu_pd((const double *)MatrixB.value[7]);

	__m512d resultRow0 = _mm512_mul_pd(rightRow0, _mm512_set1_pd(MatrixA.value[0][0]));
	resultRow0 = _mm512_add_pd(resultRow0, _mm512_mul_pd(rightRow1, _mm512_set1_pd(MatrixA.value[0][1])));
	resultRow0 = _mm512_add_pd(resultRow0, _mm512_mul_pd(rightRow2, _mm512_set1_pd(MatrixA.value[0][2])));
	resultRow0 = _mm512_add_pd(resultRow0, _mm512_mul_pd(rightRow3, _mm512_set1_pd(MatrixA.value[0][3])));
	resultRow0 = _mm512_add_pd(resultRow0, _mm512_mul_pd(rightRow4, _mm512_set1_pd(MatrixA.value[0][4])));
	resultRow0 = _mm512_add_pd(resultRow0, _mm512_mul_pd(rightRow5, _mm512_set1_pd(MatrixA.value[0][5])));
	resultRow0 = _mm512_add_pd(resultRow0, _mm512_mul_pd(rightRow6, _mm512_set1_pd(MatrixA.value[0][6])));
	resultRow0 = _mm512_add_pd(resultRow0, _mm512_mul_pd(rightRow7, _mm512_set1_pd(MatrixA.value[0][7])));

	__m512d resultRow1 = _mm512_mul_pd(rightRow0, _mm512_set1_pd(MatrixA.value[1][0]));
	resultRow1 = _mm512_add_pd(resultRow1, _mm512_mul_pd(rightRow1, _mm512_set1_pd(MatrixA.value[1][1])));
	resultRow1 = _mm512_add_pd(resultRow1, _mm512_mul_pd(rightRow2, _mm512_set1_pd(MatrixA.value[1][2])));
	resultRow1 = _mm512_add_pd(resultRow1, _mm512_mul_pd(rightRow3, _mm512_set1_pd(MatrixA.value[1][3])));
	resultRow1 = _mm512_add_pd(resultRow1, _mm512_mul_pd(rightRow4, _mm512_set1_pd(MatrixA.value[1][4])));
	resultRow1 = _mm512_add_pd(resultRow1, _mm512_mul_pd(rightRow5, _mm512_set1_pd(MatrixA.value[1][5])));
	resultRow1 = _mm512_add_pd(resultRow1, _mm512_mul_pd(rightRow6, _mm512_set1_pd(MatrixA.value[1][6])));
	resultRow1 = _mm512_add_pd(resultRow1, _mm512_mul_pd(rightRow7, _mm512_set1_pd(MatrixA.value[1][7])));

	__m512d resultRow2 = _mm512_mul_pd(rightRow0, _mm512_set1_pd(MatrixA.value[2][0]));
	resultRow2 = _mm512_add_pd(resultRow2, _mm512_mul_pd(rightRow1, _mm512_set1_pd(MatrixA.value[2][1])));
	resultRow2 = _mm512_add_pd(resultRow2, _mm512_mul_pd(rightRow2, _mm512_set1_pd(MatrixA.value[2][2])));
	resultRow2 = _mm512_add_pd(resultRow2, _mm512_mul_pd(rightRow3, _mm512_set1_pd(MatrixA.value[2][3])));
	resultRow2 = _mm512_add_pd(resultRow2, _mm512_mul_pd(rightRow4, _mm512_set1_pd(MatrixA.value[2][4])));
	resultRow2 = _mm512_add_pd(resultRow2, _mm512_mul_pd(rightRow5, _mm512_set1_pd(MatrixA.value[2][5])));
	resultRow2 = _mm512_add_pd(resultRow2, _mm512_mul_pd(rightRow6, _mm512_set1_pd(MatrixA.value[2][6])));
	resultRow2 = _mm512_add_pd(resultRow2, _mm512_mul_pd(rightRow7, _mm512_set1_pd(MatrixA.value[2][7])));

	__m512d resultRow3 = _mm512_mul_pd(rightRow0, _mm512_set1_pd(MatrixA.value[3][0]));
	resultRow3 = _mm512_add_pd(resultRow3, _mm512_mul_pd(rightRow1, _mm512_set1_pd(MatrixA.value[3][1])));
	resultRow3 = _mm512_add_pd(resultRow3, _mm512_mul_pd(rightRow2, _mm512_set1_pd(MatrixA.value[3][2])));
	resultRow3 = _mm512_add_pd(resultRow3, _mm512_mul_pd(rightRow3, _mm512_set1_pd(MatrixA.value[3][3])));
	resultRow3 = _mm512_add_pd(resultRow3, _mm512_mul_pd(rightRow4, _mm512_set1_pd(MatrixA.value[3][4])));
	resultRow3 = _mm512_add_pd(resultRow3, _mm512_mul_pd(rightRow5, _mm512_set1_pd(MatrixA.value[3][5])));
	resultRow3 = _mm512_add_pd(resultRow3, _mm512_mul_pd(rightRow6, _mm512_set1_pd(MatrixA.value[3][6])));
	resultRow3 = _mm512_add_pd(resultRow3, _mm512_mul_pd(rightRow7, _mm512_set1_pd(MatrixA.value[3][7])));

	__m512d resultRow4 = _mm512_mul_pd(rightRow0, _mm512_set1_pd(MatrixA.value[4][0]));
	resultRow4 = _mm512_add_pd(resultRow4, _mm512_mul_pd(rightRow1, _mm512_set1_pd(MatrixA.value[4][1])));
	resultRow4 = _mm512_add_pd(resultRow4, _mm512_mul_pd(rightRow2, _mm512_set1_pd(MatrixA.value[4][2])));
	resultRow4 = _mm512_add_pd(resultRow4, _mm512_mul_pd(rightRow3, _mm512_set1_pd(MatrixA.value[4][3])));
	resultRow4 = _mm512_add_pd(resultRow4, _mm512_mul_pd(rightRow4, _mm512_set1_pd(MatrixA.value[4][4])));
	resultRow4 = _mm512_add_pd(resultRow4, _mm512_mul_pd(rightRow5, _mm512_set1_pd(MatrixA.value[4][5])));
	resultRow4 = _mm512_add_pd(resultRow4, _mm512_mul_pd(rightRow6, _mm512_set1_pd(MatrixA.value[4][6])));
	resultRow4 = _mm512_add_pd(resultRow4, _mm512_mul_pd(rightRow7, _mm512_set1_pd(MatrixA.value[4][7])));

	__m512d resultRow5 = _mm512_mul_pd(rightRow0, _mm512_set1_pd(MatrixA.value[5][0]));
	resultRow5 = _mm512_add_pd(resultRow5, _mm512_mul_pd(rightRow1, _mm512_set1_pd(MatrixA.value[5][1])));
	resultRow5 = _mm512_add_pd(resultRow5, _mm512_mul_pd(rightRow2, _mm512_set1_pd(MatrixA.value[5][2])));
	resultRow5 = _mm512_add_pd(resultRow5, _mm512_mul_pd(rightRow3, _mm512_set1_pd(MatrixA.value[5][3])));
	resultRow5 = _mm512_add_pd(resultRow5, _mm512_mul_pd(rightRow4, _mm512_set1_pd(MatrixA.value[5][4])));
	resultRow5 = _mm512_add_pd(resultRow5, _mm512_mul_pd(rightRow5, _mm512_set1_pd(MatrixA.value[5][5])));
	resultRow5 = _mm512_add_pd(resultRow5, _mm512_mul_pd(rightRow6, _mm512_set1_pd(MatrixA.value[5][6])));
	resultRow5 = _mm512_add_pd(resultRow5, _mm512_mul_pd(rightRow7, _mm512_set1_pd(MatrixA.value[5][7])));

	__m512d resultRow6 = _mm512_mul_pd(rightRow0, _mm512_set1_pd(MatrixA.value[6][0]));
	resultRow6 = _mm512_add_pd(resultRow6, _mm512_mul_pd(rightRow1, _mm512_set1_pd(MatrixA.value[6][1])));
	resultRow6 = _mm512_add_pd(resultRow6, _mm512_mul_pd(rightRow2, _mm512_set1_pd(MatrixA.value[6][2])));
	resultRow6 = _mm512_add_pd(resultRow6, _mm512_mul_pd(rightRow3, _mm512_set1_pd(MatrixA.value[6][3])));
	resultRow6 = _mm512_add_pd(resultRow6, _mm512_mul_pd(rightRow4, _mm512_set1_pd(MatrixA.value[6][4])));
	resultRow6 = _mm512_add_pd(resultRow6, _mm512_mul_pd(rightRow5, _mm512_set1_pd(MatrixA.value[6][5])));
	resultRow6 = _mm512_add_pd(resultRow6, _mm512_mul_pd(rightRow6, _mm512_set1_pd(MatrixA.value[6][6])));
	resultRow6 = _mm512_add_pd(resultRow6, _mm512_mul_pd(rightRow7, _mm512_set1_pd(MatrixA.value[6][7])));

	__m512d resultRow7 = _mm512_mul_pd(rightRow0, _mm512_set1_pd(MatrixA.value[7][0]));
	resultRow7 = _mm512_add_pd(resultRow7, _mm512_mul_pd(rightRow1, _mm512_set1_pd(MatrixA.value[7][1])));
	resultRow7 = _mm512_add_pd(resultRow7, _mm512_mul_pd(rightRow2, _mm512_set1_pd(MatrixA.value[7][2])));
	resultRow7 = _mm512_add_pd(resultRow7, _mm512_mul_pd(rightRow3, _mm512_set1_pd(MatrixA.value[7][3])));
	resultRow7 = _mm512_add_pd(resultRow7, _mm512_mul_pd(rightRow4, _mm512_set1_pd(MatrixA.value[7][4])));
	resultRow7 = _mm512_add_pd(resultRow7, _mm512_mul_pd(rightRow5, _mm512_set1_pd(MatrixA.value[7][5])));
	resultRow7 = _mm512_add_pd(resultRow7, _mm512_mul_pd(rightRow6, _mm512_set1_pd(MatrixA.value[7][6])));
	resultRow7 = _mm512_add_pd(resultRow7, _mm512_mul_pd(rightRow7, _mm512_set1_pd(MatrixA.value[7][7])));

	__m512d outRow0 = _mm512_add_pd(_mm512_loadu_pd((const double *) result.value[0]), resultRow0);
	__m512d outRow1 = _mm512_add_pd(_mm512_loadu_pd((const double *) result.value[1]), resultRow1);
	__m512d outRow2 = _mm512_add_pd(_mm512_loadu_pd((const double *) result.value[2]), resultRow2);
	__m512d outRow3 = _mm512_add_pd(_mm512_loadu_pd((const double *) result.value[3]), resultRow3);
	__m512d outRow4 = _mm512_add_pd(_mm512_loadu_pd((const double *) result.value[4]), resultRow4);
	__m512d outRow5 = _mm512_add_pd(_mm512_loadu_pd((const double *) result.value[5]), resultRow5);
	__m512d outRow6 = _mm512_add_pd(_mm512_loadu_pd((const double *) result.value[6]), resultRow6);
	__m512d outRow7 = _mm512_add_pd(_mm512_loadu_pd((const double *) result.value[7]), resultRow7);

	_mm512_storeu_pd((double *) result.value[0], outRow0);
	_mm512_storeu_pd((double *) result.value[1], outRow1);
	_mm512_storeu_pd((double *) result.value[2], outRow2);
	_mm512_storeu_pd((double *) result.value[3], outRow3);
	_mm512_storeu_pd((double *) result.value[4], outRow4);
	_mm512_storeu_pd((double *) result.value[5], outRow5);
	_mm512_storeu_pd((double *) result.value[6], outRow6);
	_mm512_storeu_pd((double *) result.value[7], outRow7);
}

void CMatrix::MultiplyAndAddMM8x8F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	__m256 rightRow0 = _mm256_loadu_ps((const float *)MatrixB.value[0]);
	__m256 rightRow1 = _mm256_loadu_ps((const float *)MatrixB.value[1]);
	__m256 rightRow2 = _mm256_loadu_ps((const float *)MatrixB.value[2]);
	__m256 rightRow3 = _mm256_loadu_ps((const float *)MatrixB.value[3]);
	__m256 rightRow4 = _mm256_loadu_ps((const float *)MatrixB.value[4]);
	__m256 rightRow5 = _mm256_loadu_ps((const float *)MatrixB.value[5]);
	__m256 rightRow6 = _mm256_loadu_ps((const float *)MatrixB.value[6]);
	__m256 rightRow7 = _mm256_loadu_ps((const float *)MatrixB.value[7]);

	__m256 resultRow0 = _mm256_mul_ps(rightRow0, _mm256_set1_ps(MatrixA.value[0][0]));
	resultRow0 = _mm256_add_ps(resultRow0, _mm256_mul_ps(rightRow1, _mm256_set1_ps(MatrixA.value[0][1])));
	resultRow0 = _mm256_add_ps(resultRow0, _mm256_mul_ps(rightRow2, _mm256_set1_ps(MatrixA.value[0][2])));
	resultRow0 = _mm256_add_ps(resultRow0, _mm256_mul_ps(rightRow3, _mm256_set1_ps(MatrixA.value[0][3])));
	resultRow0 = _mm256_add_ps(resultRow0, _mm256_mul_ps(rightRow4, _mm256_set1_ps(MatrixA.value[0][4])));
	resultRow0 = _mm256_add_ps(resultRow0, _mm256_mul_ps(rightRow5, _mm256_set1_ps(MatrixA.value[0][5])));
	resultRow0 = _mm256_add_ps(resultRow0, _mm256_mul_ps(rightRow6, _mm256_set1_ps(MatrixA.value[0][6])));
	resultRow0 = _mm256_add_ps(resultRow0, _mm256_mul_ps(rightRow7, _mm256_set1_ps(MatrixA.value[0][7])));

	__m256 resultRow1 = _mm256_mul_ps(rightRow0, _mm256_set1_ps(MatrixA.value[1][0]));
	resultRow1 = _mm256_add_ps(resultRow1, _mm256_mul_ps(rightRow1, _mm256_set1_ps(MatrixA.value[1][1])));
	resultRow1 = _mm256_add_ps(resultRow1, _mm256_mul_ps(rightRow2, _mm256_set1_ps(MatrixA.value[1][2])));
	resultRow1 = _mm256_add_ps(resultRow1, _mm256_mul_ps(rightRow3, _mm256_set1_ps(MatrixA.value[1][3])));
	resultRow1 = _mm256_add_ps(resultRow1, _mm256_mul_ps(rightRow4, _mm256_set1_ps(MatrixA.value[1][4])));
	resultRow1 = _mm256_add_ps(resultRow1, _mm256_mul_ps(rightRow5, _mm256_set1_ps(MatrixA.value[1][5])));
	resultRow1 = _mm256_add_ps(resultRow1, _mm256_mul_ps(rightRow6, _mm256_set1_ps(MatrixA.value[1][6])));
	resultRow1 = _mm256_add_ps(resultRow1, _mm256_mul_ps(rightRow7, _mm256_set1_ps(MatrixA.value[1][7])));

	__m256 resultRow2 = _mm256_mul_ps(rightRow0, _mm256_set1_ps(MatrixA.value[2][0]));
	resultRow2 = _mm256_add_ps(resultRow2, _mm256_mul_ps(rightRow1, _mm256_set1_ps(MatrixA.value[2][1])));
	resultRow2 = _mm256_add_ps(resultRow2, _mm256_mul_ps(rightRow2, _mm256_set1_ps(MatrixA.value[2][2])));
	resultRow2 = _mm256_add_ps(resultRow2, _mm256_mul_ps(rightRow3, _mm256_set1_ps(MatrixA.value[2][3])));
	resultRow2 = _mm256_add_ps(resultRow2, _mm256_mul_ps(rightRow4, _mm256_set1_ps(MatrixA.value[2][4])));
	resultRow2 = _mm256_add_ps(resultRow2, _mm256_mul_ps(rightRow5, _mm256_set1_ps(MatrixA.value[2][5])));
	resultRow2 = _mm256_add_ps(resultRow2, _mm256_mul_ps(rightRow6, _mm256_set1_ps(MatrixA.value[2][6])));
	resultRow2 = _mm256_add_ps(resultRow2, _mm256_mul_ps(rightRow7, _mm256_set1_ps(MatrixA.value[2][7])));

	__m256 resultRow3 = _mm256_mul_ps(rightRow0, _mm256_set1_ps(MatrixA.value[3][0]));
	resultRow3 = _mm256_add_ps(resultRow3, _mm256_mul_ps(rightRow1, _mm256_set1_ps(MatrixA.value[3][1])));
	resultRow3 = _mm256_add_ps(resultRow3, _mm256_mul_ps(rightRow2, _mm256_set1_ps(MatrixA.value[3][2])));
	resultRow3 = _mm256_add_ps(resultRow3, _mm256_mul_ps(rightRow3, _mm256_set1_ps(MatrixA.value[3][3])));
	resultRow3 = _mm256_add_ps(resultRow3, _mm256_mul_ps(rightRow4, _mm256_set1_ps(MatrixA.value[3][4])));
	resultRow3 = _mm256_add_ps(resultRow3, _mm256_mul_ps(rightRow5, _mm256_set1_ps(MatrixA.value[3][5])));
	resultRow3 = _mm256_add_ps(resultRow3, _mm256_mul_ps(rightRow6, _mm256_set1_ps(MatrixA.value[3][6])));
	resultRow3 = _mm256_add_ps(resultRow3, _mm256_mul_ps(rightRow7, _mm256_set1_ps(MatrixA.value[3][7])));

	__m256 resultRow4 = _mm256_mul_ps(rightRow0, _mm256_set1_ps(MatrixA.value[4][0]));
	resultRow4 = _mm256_add_ps(resultRow4, _mm256_mul_ps(rightRow1, _mm256_set1_ps(MatrixA.value[4][1])));
	resultRow4 = _mm256_add_ps(resultRow4, _mm256_mul_ps(rightRow2, _mm256_set1_ps(MatrixA.value[4][2])));
	resultRow4 = _mm256_add_ps(resultRow4, _mm256_mul_ps(rightRow3, _mm256_set1_ps(MatrixA.value[4][3])));
	resultRow4 = _mm256_add_ps(resultRow4, _mm256_mul_ps(rightRow4, _mm256_set1_ps(MatrixA.value[4][4])));
	resultRow4 = _mm256_add_ps(resultRow4, _mm256_mul_ps(rightRow5, _mm256_set1_ps(MatrixA.value[4][5])));
	resultRow4 = _mm256_add_ps(resultRow4, _mm256_mul_ps(rightRow6, _mm256_set1_ps(MatrixA.value[4][6])));
	resultRow4 = _mm256_add_ps(resultRow4, _mm256_mul_ps(rightRow7, _mm256_set1_ps(MatrixA.value[4][7])));

	__m256 resultRow5 = _mm256_mul_ps(rightRow0, _mm256_set1_ps(MatrixA.value[5][0]));
	resultRow5 = _mm256_add_ps(resultRow5, _mm256_mul_ps(rightRow1, _mm256_set1_ps(MatrixA.value[5][1])));
	resultRow5 = _mm256_add_ps(resultRow5, _mm256_mul_ps(rightRow2, _mm256_set1_ps(MatrixA.value[5][2])));
	resultRow5 = _mm256_add_ps(resultRow5, _mm256_mul_ps(rightRow3, _mm256_set1_ps(MatrixA.value[5][3])));
	resultRow5 = _mm256_add_ps(resultRow5, _mm256_mul_ps(rightRow4, _mm256_set1_ps(MatrixA.value[5][4])));
	resultRow5 = _mm256_add_ps(resultRow5, _mm256_mul_ps(rightRow5, _mm256_set1_ps(MatrixA.value[5][5])));
	resultRow5 = _mm256_add_ps(resultRow5, _mm256_mul_ps(rightRow6, _mm256_set1_ps(MatrixA.value[5][6])));
	resultRow5 = _mm256_add_ps(resultRow5, _mm256_mul_ps(rightRow7, _mm256_set1_ps(MatrixA.value[5][7])));

	__m256 resultRow6 = _mm256_mul_ps(rightRow0, _mm256_set1_ps(MatrixA.value[6][0]));
	resultRow6 = _mm256_add_ps(resultRow6, _mm256_mul_ps(rightRow1, _mm256_set1_ps(MatrixA.value[6][1])));
	resultRow6 = _mm256_add_ps(resultRow6, _mm256_mul_ps(rightRow2, _mm256_set1_ps(MatrixA.value[6][2])));
	resultRow6 = _mm256_add_ps(resultRow6, _mm256_mul_ps(rightRow3, _mm256_set1_ps(MatrixA.value[6][3])));
	resultRow6 = _mm256_add_ps(resultRow6, _mm256_mul_ps(rightRow4, _mm256_set1_ps(MatrixA.value[6][4])));
	resultRow6 = _mm256_add_ps(resultRow6, _mm256_mul_ps(rightRow5, _mm256_set1_ps(MatrixA.value[6][5])));
	resultRow6 = _mm256_add_ps(resultRow6, _mm256_mul_ps(rightRow6, _mm256_set1_ps(MatrixA.value[6][6])));
	resultRow6 = _mm256_add_ps(resultRow6, _mm256_mul_ps(rightRow7, _mm256_set1_ps(MatrixA.value[6][7])));

	__m256 resultRow7 = _mm256_mul_ps(rightRow0, _mm256_set1_ps(MatrixA.value[7][0]));
	resultRow7 = _mm256_add_ps(resultRow7, _mm256_mul_ps(rightRow1, _mm256_set1_ps(MatrixA.value[7][1])));
	resultRow7 = _mm256_add_ps(resultRow7, _mm256_mul_ps(rightRow2, _mm256_set1_ps(MatrixA.value[7][2])));
	resultRow7 = _mm256_add_ps(resultRow7, _mm256_mul_ps(rightRow3, _mm256_set1_ps(MatrixA.value[7][3])));
	resultRow7 = _mm256_add_ps(resultRow7, _mm256_mul_ps(rightRow4, _mm256_set1_ps(MatrixA.value[7][4])));
	resultRow7 = _mm256_add_ps(resultRow7, _mm256_mul_ps(rightRow5, _mm256_set1_ps(MatrixA.value[7][5])));
	resultRow7 = _mm256_add_ps(resultRow7, _mm256_mul_ps(rightRow6, _mm256_set1_ps(MatrixA.value[7][6])));
	resultRow7 = _mm256_add_ps(resultRow7, _mm256_mul_ps(rightRow7, _mm256_set1_ps(MatrixA.value[7][7])));

	__m256 outRow0 = _mm256_add_ps(_mm256_loadu_ps((const float *)result.value[0]), resultRow0);
	__m256 outRow1 = _mm256_add_ps(_mm256_loadu_ps((const float *)result.value[1]), resultRow1);
	__m256 outRow2 = _mm256_add_ps(_mm256_loadu_ps((const float *)result.value[2]), resultRow2);
	__m256 outRow3 = _mm256_add_ps(_mm256_loadu_ps((const float *)result.value[3]), resultRow3);
	__m256 outRow4 = _mm256_add_ps(_mm256_loadu_ps((const float *)result.value[4]), resultRow4);
	__m256 outRow5 = _mm256_add_ps(_mm256_loadu_ps((const float *)result.value[5]), resultRow5);
	__m256 outRow6 = _mm256_add_ps(_mm256_loadu_ps((const float *)result.value[6]), resultRow6);
	__m256 outRow7 = _mm256_add_ps(_mm256_loadu_ps((const float *)result.value[7]), resultRow7);

	_mm256_storeu_ps((float *)result.value[0], outRow0);
	_mm256_storeu_ps((float *)result.value[1], outRow1);
	_mm256_storeu_ps((float *)result.value[2], outRow2);
	_mm256_storeu_ps((float *)result.value[3], outRow3);
	_mm256_storeu_ps((float *)result.value[4], outRow4);
	_mm256_storeu_ps((float *)result.value[5], outRow5);
	_mm256_storeu_ps((float *)result.value[6], outRow6);
	_mm256_storeu_ps((float *)result.value[7], outRow7);
}

void CMatrix::MultiplyAndAddMM4x4D(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	__m256d rightRow0 = _mm256_loadu_pd((const double *)MatrixB.value[0]);
	__m256d rightRow1 = _mm256_loadu_pd((const double *)MatrixB.value[1]);
	__m256d rightRow2 = _mm256_loadu_pd((const double *)MatrixB.value[2]);
	__m256d rightRow3 = _mm256_loadu_pd((const double *)MatrixB.value[3]);

	__m256d resultRow0 = _mm256_mul_pd(rightRow0, _mm256_set1_pd(MatrixA.value[0][0]));
	__m256d resultRow1 = _mm256_mul_pd(rightRow0, _mm256_set1_pd(MatrixA.value[1][0]));
	__m256d resultRow2 = _mm256_mul_pd(rightRow0, _mm256_set1_pd(MatrixA.value[2][0]));
	__m256d resultRow3 = _mm256_mul_pd(rightRow0, _mm256_set1_pd(MatrixA.value[3][0]));

	resultRow0 = _mm256_add_pd(resultRow0, _mm256_mul_pd(rightRow1, _mm256_set1_pd(MatrixA.value[0][1])));
	resultRow0 = _mm256_add_pd(resultRow0, _mm256_mul_pd(rightRow2, _mm256_set1_pd(MatrixA.value[0][2])));
	resultRow0 = _mm256_add_pd(resultRow0, _mm256_mul_pd(rightRow3, _mm256_set1_pd(MatrixA.value[0][3])));
	resultRow1 = _mm256_add_pd(resultRow1, _mm256_mul_pd(rightRow1, _mm256_set1_pd(MatrixA.value[1][1])));
	resultRow1 = _mm256_add_pd(resultRow1, _mm256_mul_pd(rightRow2, _mm256_set1_pd(MatrixA.value[1][2])));
	resultRow1 = _mm256_add_pd(resultRow1, _mm256_mul_pd(rightRow3, _mm256_set1_pd(MatrixA.value[1][3])));
	resultRow2 = _mm256_add_pd(resultRow2, _mm256_mul_pd(rightRow1, _mm256_set1_pd(MatrixA.value[2][1])));
	resultRow2 = _mm256_add_pd(resultRow2, _mm256_mul_pd(rightRow2, _mm256_set1_pd(MatrixA.value[2][2])));
	resultRow2 = _mm256_add_pd(resultRow2, _mm256_mul_pd(rightRow3, _mm256_set1_pd(MatrixA.value[2][3])));
	resultRow3 = _mm256_add_pd(resultRow3, _mm256_mul_pd(rightRow1, _mm256_set1_pd(MatrixA.value[3][1])));
	resultRow3 = _mm256_add_pd(resultRow3, _mm256_mul_pd(rightRow2, _mm256_set1_pd(MatrixA.value[3][2])));
	resultRow3 = _mm256_add_pd(resultRow3, _mm256_mul_pd(rightRow3, _mm256_set1_pd(MatrixA.value[3][3])));

	__m256d outRow0 = _mm256_add_pd(_mm256_loadu_pd((const double *)result.value[0]), resultRow0);
	__m256d outRow1 = _mm256_add_pd(_mm256_loadu_pd((const double *)result.value[1]), resultRow1);
	__m256d outRow2 = _mm256_add_pd(_mm256_loadu_pd((const double *)result.value[2]), resultRow2);
	__m256d outRow3 = _mm256_add_pd(_mm256_loadu_pd((const double *)result.value[3]), resultRow3);

	_mm256_storeu_pd((double *)result.value[0], outRow0);
	_mm256_storeu_pd((double *)result.value[1], outRow1);
	_mm256_storeu_pd((double *)result.value[2], outRow2);
	_mm256_storeu_pd((double *)result.value[3], outRow3);
}

void CMatrix::MultiplyAndAddMM4x4F(BlockMatrix &result, const BlockMatrix &MatrixA, const BlockMatrix &MatrixB)
{
	__m128 rightRow0 = _mm_loadu_ps((const float *)MatrixB.value[0]);
	__m128 rightRow1 = _mm_loadu_ps((const float *)MatrixB.value[1]);
	__m128 rightRow2 = _mm_loadu_ps((const float *)MatrixB.value[2]);
	__m128 rightRow3 = _mm_loadu_ps((const float *)MatrixB.value[3]);

	__m128 resultRow0 = _mm_mul_ps(rightRow0, _mm_set1_ps(MatrixA.value[0][0]));
	__m128 resultRow1 = _mm_mul_ps(rightRow0, _mm_set1_ps(MatrixA.value[1][0]));
	__m128 resultRow2 = _mm_mul_ps(rightRow0, _mm_set1_ps(MatrixA.value[2][0]));
	__m128 resultRow3 = _mm_mul_ps(rightRow0, _mm_set1_ps(MatrixA.value[3][0]));

	resultRow0 = _mm_add_ps(resultRow0, _mm_mul_ps(rightRow1, _mm_set1_ps(MatrixA.value[0][1])));
	resultRow0 = _mm_add_ps(resultRow0, _mm_mul_ps(rightRow2, _mm_set1_ps(MatrixA.value[0][2])));
	resultRow0 = _mm_add_ps(resultRow0, _mm_mul_ps(rightRow3, _mm_set1_ps(MatrixA.value[0][3])));
	resultRow1 = _mm_add_ps(resultRow1, _mm_mul_ps(rightRow1, _mm_set1_ps(MatrixA.value[1][1])));
	resultRow1 = _mm_add_ps(resultRow1, _mm_mul_ps(rightRow2, _mm_set1_ps(MatrixA.value[1][2])));
	resultRow1 = _mm_add_ps(resultRow1, _mm_mul_ps(rightRow3, _mm_set1_ps(MatrixA.value[1][3])));
	resultRow2 = _mm_add_ps(resultRow2, _mm_mul_ps(rightRow1, _mm_set1_ps(MatrixA.value[2][1])));
	resultRow2 = _mm_add_ps(resultRow2, _mm_mul_ps(rightRow2, _mm_set1_ps(MatrixA.value[2][2])));
	resultRow2 = _mm_add_ps(resultRow2, _mm_mul_ps(rightRow3, _mm_set1_ps(MatrixA.value[2][3])));
	resultRow3 = _mm_add_ps(resultRow3, _mm_mul_ps(rightRow1, _mm_set1_ps(MatrixA.value[3][1])));
	resultRow3 = _mm_add_ps(resultRow3, _mm_mul_ps(rightRow2, _mm_set1_ps(MatrixA.value[3][2])));
	resultRow3 = _mm_add_ps(resultRow3, _mm_mul_ps(rightRow3, _mm_set1_ps(MatrixA.value[3][3])));

	__m128 outRow0 = _mm_add_ps(_mm_loadu_ps((const float *)result.value[0]), resultRow0);
	__m128 outRow1 = _mm_add_ps(_mm_loadu_ps((const float *)result.value[1]), resultRow1);
	__m128 outRow2 = _mm_add_ps(_mm_loadu_ps((const float *)result.value[2]), resultRow2);
	__m128 outRow3 = _mm_add_ps(_mm_loadu_ps((const float *)result.value[3]), resultRow3);

	_mm_storeu_ps((float *)result.value[0], outRow0);
	_mm_storeu_ps((float *)result.value[1], outRow1);
	_mm_storeu_ps((float *)result.value[2], outRow2);
	_mm_storeu_ps((float *) result.value[3], outRow3);
}

void CMatrix::SSEMultiplyMV(vector<double> &result, const BlockMatrix &MatrixA, const vector<double> &VectorX)
{
	// Load matrix A into SSE registers
	__m128d A0 = _mm_loadu_pd((const double*)(MatrixA.value[0]));
	__m128d A1 = _mm_loadu_pd((const double*)(MatrixA.value[1]));
	__m128d A2 = _mm_loadu_pd((const double*)(MatrixA.value[2]));
	__m128d A3 = _mm_loadu_pd((const double*)(MatrixA.value[3]));

	for (int i = 0; i < 4; i++)
	{
		__m128d x = _mm_loadu_pd((const double*)&VectorX[i]);
		__m128d m0 = _mm_mul_pd(A0, x);
		__m128d m1 = _mm_mul_pd(A1, x);
		__m128d m2 = _mm_mul_pd(A2, x);
		__m128d m3 = _mm_mul_pd(A3, x);
		__m128d sum_01 = _mm_hadd_pd(m0, m1);
		__m128d sum_23 = _mm_hadd_pd(m2, m3);
		__m128d tempRes = _mm_hadd_pd(sum_01, sum_23);
		_mm_storeu_pd((double*)&result[i], tempRes);
	}
}

void CMatrix::UpdatePartitions()
{
	auto rows = GetRows();
	auto columns = GetColumns();
	PartitionedRows = rows / PartitionBlockSize + 1;
	PartitionedColumns = columns / PartitionBlockSize + 1;

	uint colFrom, colTo, rowFrom, rowTo, colIndex, rowIndex, column_product, i, j, ii, jj;

	if (!doPartitionsExist)
	{
		if (Transposed)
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
					BlockMatrix tempMat;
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
						column_product = jj * Columns;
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
		else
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
					BlockMatrix tempMat;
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
						column_product = ii * Columns;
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
		
		doPartitionsExist = true;
	}
	else
	{
		if (Transposed)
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
						column_product = jj * Columns;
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
		else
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
						column_product = ii * Columns;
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
/*
vector<vector<CMatrix::Mat44>>& CMatrix::GetPartitions()
{
	if (Transposed) return TransposedPartitions;
	return Partitions;
}
*/
CMatrix CMatrix::operator*(IMatrix &RMatrix)
{
	auto BlockMultiplyAndAdd = GetBlockMultiplyAndAddFunction();
	if (GetColumns() != RMatrix.GetRows())
	{
		throw invalid_argument("matrix dimensions mismatch");
	}
	Lock lock(*locker);

	auto pRMatrix = static_cast<CMatrix*>(&RMatrix);
	auto lrows = GetRows();
	auto lcolumns = GetColumns();
	auto rrows = RMatrix.GetRows();
	auto rcolumns = RMatrix.GetColumns();

	CMatrix ret(lrows, rcolumns);

	uint column_product, i, j, t, r, c, ii, jj;

	UpdatePartitions();
	pRMatrix->UpdatePartitions();

	for (j = 0; j < pRMatrix->PartitionedColumns; j++)
	{
		for (i = 0; i < PartitionedRows; i++)
		{
			BlockMatrix sum;

			for (t = 0; t < PartitionedColumns; t++)
			{
				(this->*BlockMultiplyAndAdd)(sum, Partitions[i][t], pRMatrix->Partitions[t][j]);
			}
			for (ii = 0, r = i * PartitionBlockSize; ii < PartitionBlockSize && r < lrows; ++ii, r = i * PartitionBlockSize + ii)
			{
				column_product = r * rcolumns;
				for (jj = 0, c = j * PartitionBlockSize; jj < PartitionBlockSize && c < rcolumns; ++jj, c = j * PartitionBlockSize + jj)
				{
					(*ret.matrix)[column_product + c] = sum.value[ii][jj];
				}
			}
		}
	}
	
	/*
	// distributed Multiplication for CUDA - whenever it is implemented
	unique_ptr<vector<future<tuple<uint, uint, uint, Mat44>>>> tasks = make_unique<vector<future<tuple<uint, uint, uint, Mat44>>>>(vector<future<tuple<uint, uint, uint, Mat44>>>());

	vector<vector<Mat44>> sums;
	vector<vector<vector<Mat44>>> res;
	for (uint j = 0; j < rPartitionedColumns; j++)
	{
		sums.push_back(vector<Mat44>());
		res.push_back(vector<vector<Mat44>>());
		for (uint i = 0; i < lPartitionedRows; i++)
		{
			sums[j].push_back(Mat44());
			res[j].push_back(vector<Mat44>());
			for (uint t = 0; t < lPartitionedColumns; t++)
			{
				res[j][i].push_back(Mat44());
				future<tuple<uint, uint, uint, Mat44>> calculateSSE(
					async([this](uint ii, uint jj, uint tt, const Mat44 &lPart, const Mat44 &rPart)
				{
					Mat44 tempRes;
					CUDAMultiply(ii, jj, tt, tempRes, lPart, rPart);
					return make_tuple(ii, jj, tt, tempRes);
				},
						i, j, t, lPartitions[i][t], rPartitions[t][j]));
				tasks->push_back(move(calculateSSE));
			}
		}
	}


	for (auto &task : *tasks)
	{
		uint i, j, t;
		Mat44 result;
		tie(i, j, t, result) = task.get();
		res[j][i][t] = result;
	}

	for (uint j = 0; j < rPartitionedColumns; j++)
	{
		for (uint i = 0; i < lPartitionedRows; i++)
		{
			for (uint t = 0; t < lPartitionedColumns; t++)
			{
				for (int ii = 0; ii < 16; ++ii)
				{
					sums[j][i].all[ii] += res[j][i][t].all[ii];
				}
				for (int ii = 0; ii < 4; ++ii)
				{
					int r = i * 4 + ii;
					for (int jj = 0; jj < 4; ++jj)
					{
						int c = j * 4 + jj;
						if (r < lrows && c < rcolumns)
						{
							rset(r, c, sums[j][i].m[ii][jj]);
						}
					}
				}
			}
		}
	}
	
	*/

	/*

	//classic multiplication
	if (RMatrix.IsTransposed())
	{
		uint j_column_product = 0;
		for (uint j = 0; j < rcolumns; j++)
		{
			j_column_product = j * pRMatrix->Columns;
			for (uint i = 0; i < lrows; i++)
			{
				sum = 0;
				for (uint t = 0; t < lcolumns; t++)
				{
					sum += lget(i, t) * (*pRMatrix->matrix)[j_column_product + t];
				}
				rset(i, j, sum);
			}
		}
	}
	else
	{
		for (uint j = 0; j < rcolumns; j++)
		{
			for (uint i = 0; i < lrows; i++)
			{
				sum = 0;
				for (uint t = 0; t < lcolumns; t++)
				{
					sum += lget(i, t) * rget(t, j);
				}
				rset(i, j, sum);
			}
		}
	}
	*/
	return ret;
}

function<MatrixType(uint, uint)> CMatrix::GetGetter() const
{
	if (Transposed)
	{
		return [this](uint row, uint column) { return (*matrix)[column * Columns + row];};
	}
	else
	{
		return [this](uint row, uint column) { return (*matrix)[row * Columns + column];};
	}
}

function<void(uint, uint, MatrixType)> CMatrix::GetSetter() const
{
	if (Transposed)
	{
		return [this](uint row, uint column, MatrixType value) { (*matrix)[column * Columns + row] = value;};
	}
	else
	{
		return [this](uint row, uint column, MatrixType value) { (*matrix)[row * Columns + column] = value;};
	}
}

CMatrix CMatrix::operator*(MatrixType scalar)
{
	CMatrix ret(GetRows(), GetColumns());
	transform(CBegin(), CEnd(), ret.Begin(), [scalar](MatrixType i) { 
		return i * scalar;
	});
	return ret;
}

CMatrix CMatrix::operator/(MatrixType scalar)
{
	CMatrix ret(GetRows(), GetColumns());
	transform(CBegin(), CEnd(), ret.Begin(), [scalar](MatrixType i) { return i / scalar;});
	return ret;
}

CMatrix CMatrix::operator/(const IMatrix &RMatrix)
{
	CMatrix ret(GetRows(), GetColumns());
	transform(CBegin(), CEnd(), RMatrix.CBegin(), ret.Begin(), [](MatrixType i, MatrixType j) { return j / i;});
	return ret;
}

CMatrix CMatrix::operator+(const IMatrix &RMatrix)
{
	if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	CMatrix ret(GetRows(), GetColumns());
	transform(CBegin(), CEnd(), RMatrix.CBegin(), ret.Begin(), [](MatrixType i, MatrixType j) { return i + j;});
	return ret;
}

CMatrix CMatrix::operator+(MatrixType scalar)
{
	CMatrix ret(GetRows(), GetColumns());
	transform(CBegin(), CEnd(), ret.Begin(), [scalar](MatrixType i) { return i + scalar;});
	return ret;
}

CMatrix CMatrix::operator-(const IMatrix &RMatrix)
{
	if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	CMatrix ret(GetRows(), GetColumns());
	transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), ret.Begin(), [&](MatrixType i, MatrixType j) 
	{
		return j - i;
	});
	return ret;
}

IMatrix& CMatrix::operator+=(const IMatrix &RMatrix)
{
	Lock lock(*locker);
	if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), Begin(), [&](MatrixType i, MatrixType j) 
	{ 
		return i + j; 
	});
	return *this;
}

IMatrix& CMatrix::operator-=(const IMatrix &RMatrix)
{
	Lock lock(*locker);
	if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), Begin(), [&](MatrixType i, MatrixType j) { return j - i;});
	return *this;
}

IMatrix& CMatrix::operator*=(const IMatrix &RMatrix)
{
	Lock lock(*locker);
	if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), Begin(), [&](MatrixType i, MatrixType j) { return i * j;});
	return *this;
}

IMatrix& CMatrix::operator/=(const IMatrix &RMatrix)
{
	Lock lock(*locker);
	if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), Begin(), [&](MatrixType i, MatrixType j) { return j / i; });
	return *this;
}

IMatrix& CMatrix::operator*=(MatrixType scalar)
{
	Lock lock(*locker);
	transform(CBegin(), CEnd(), Begin(), [scalar](MatrixType i) { return i * scalar;});
	return *this;
}

IMatrix& CMatrix::operator+=(MatrixType scalar)
{
	Lock lock(*locker);
	transform(CBegin(), CEnd(), Begin(), [scalar](MatrixType i) { return i + scalar;});
	return *this;
}

IMatrix& CMatrix::operator-=(MatrixType scalar)
{
	Lock lock(*locker);
	transform(CBegin(), CEnd(), Begin(), [scalar](MatrixType i) { return i - scalar;});
	return *this;
}

IMatrix& CMatrix::operator/=(MatrixType scalar)
{
	Lock lock(*locker);
	transform(CBegin(), CEnd(), Begin(), [scalar](MatrixType i) { return i / scalar;});
	return *this;
}

void CMatrix::Set(uint row, uint column, MatrixType value)
{
	Lock lock(*locker);
	if ((row >= GetRows()) || (column >= GetColumns()))
	{
		throw invalid_argument("index out of range");
	}

	GetSetter()(row, column, value);
}

void CMatrix::NonLockingSet(uint row, uint column, MatrixType value)
{
	if ((row >= GetRows()) || (column >= GetColumns()))
	{
		throw invalid_argument("index out of range");
	}

	if (Transposed)
		(*matrix)[column * Columns + row] = value;
	else
		(*matrix)[row * Columns + column] = value;
}

MatrixType const CMatrix::Get(uint row, uint column) const
{
	if ((row >= GetRows()) || (column >= GetColumns()))
	{
		throw invalid_argument("index out of range");
	}

	return GetGetter()(row, column);
}

uint const CMatrix::GetUInt(uint row, uint column) const
{
	if ((row >= GetRows()) || (column >= GetColumns()))
	{
		throw invalid_argument("index out of range");
	}

	return (uint)Get(row, column);
}

int const CMatrix::GetInt(uint row, uint column) const
{
	if ((row >= GetRows()) || (column >= GetColumns()))
	{
		throw invalid_argument("index out of range");
	}

	return (int)Get(row, column);
}

void CMatrix::NonLockingZero()
{
	fill(Begin(), End(), 0.0);
}

void CMatrix::Zero()
{
	Lock lock(*locker);
	fill(Begin(), End(), 0.0);
}

void CMatrix::ZeroDiag(const IMatrix &vector)
{
	Lock lock(*locker);
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}
	if (vector.GetRows() == 1)
	{
		NonLockingZero();
		for (uint index = 0; index < Columns; index++)
		{
			NonLockingSet(index, index, vector.Get(0, index));
		}
	}
	else if (vector.GetColumns() == 1)
	{
		NonLockingZero();
		for (uint index = 0; index < Rows; index++)
		{
			NonLockingSet(index, index, vector.Get(index, 0));
		}
	}
}

void CMatrix::ZeroDiag(MatrixType scalar)
{
	Lock lock(*locker);
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}
	NonLockingZero();
	for (uint index = 0; index < GetColumns(); index++)
	{
		NonLockingSet(index, index, scalar);
	}
}

void CMatrix::Diag(const IMatrix &vector)
{
	Lock lock(*locker);
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}
	if (vector.GetRows() == 1)
	{
		for (uint index = 0; index < Columns; index++)
		{
			NonLockingSet(index, index, vector.Get(0, index));
		}
	}
	else if (vector.GetColumns() == 1)
	{
		for (uint index = 0; index < Rows; index++)
		{
			NonLockingSet(index, index, vector.Get(index, 0));
		}
	};
}

void CMatrix::Diag(MatrixType scalar)
{
	Lock lock(*locker);
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}
	for (uint index = 0; index < Rows; index++)
	{
		NonLockingSet(index, index, scalar);
	}
}

CMatrix CMatrix::GetRow(uint r) const
{
	CMatrix ret(1, Columns);
	for (uint column = 0; column < GetColumns(); column++)
		ret.NonLockingSet(0, column, Get(r, column));
	return ret;
}

CMatrix CMatrix::GetColumn(uint c) const
{
	CMatrix ret(Rows, 1);
	for (uint row = 0; row < GetRows(); row++)
		ret.NonLockingSet(row, 0, Get(row, c));
	return ret;
}

void CMatrix::SetRow(const IMatrix &RowVector, uint RowIndex)
{
	Lock lock(*locker);
	for (uint column = 0; column < RowVector.GetColumns(); column++)
	{
		NonLockingSet(RowIndex, column, RowVector.Get(0, column));
	}
}

void CMatrix::SetColumn(const IMatrix &ColumnVector, uint ColumnIndex)
{
	Lock lock(*locker);
	for (uint row = 0; row < ColumnVector.GetRows(); row++)
	{
		NonLockingSet(row, ColumnIndex, ColumnVector.Get(row, 0));
	}
}

void CMatrix::Mask(const IMatrix &Matrix2)
{
	Lock lock(*locker);
	if ((Rows != Matrix2.GetRows()) || (Columns != Matrix2.GetColumns()))
	{
		throw invalid_argument("dimensions not equal");
	}

	transform(Matrix2.CBegin(), Matrix2.CEnd(), CBegin(), Begin(), [](MatrixType i, MatrixType j) { return (i < 0.0) ? 0.0 : j; });
}

CMatrix CMatrix::Minimum(const IMatrix &Matrix1, const IMatrix &Matrix2)
{
	if ((Matrix1.GetRows() != Matrix2.GetRows()) || (Matrix1.GetColumns() != Matrix2.GetColumns()))
	{
		throw invalid_argument("dimensions not equal");
	}

	CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
	transform(Matrix1.CBegin(), Matrix1.CEnd(), Matrix2.CBegin(), ret.Begin(), [&](MatrixType i, MatrixType j) { return (i < j) ? i : j; });
	return ret;
}

CMatrix CMatrix::Maximum(const IMatrix &Matrix1, const IMatrix &Matrix2)
{
	if ((Matrix1.GetRows() != Matrix2.GetRows()) || (Matrix1.GetColumns() != Matrix2.GetColumns()))
	{
		throw invalid_argument("dimensions not equal");
	}

	CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
	transform(Matrix1.CBegin(), Matrix1.CEnd(), Matrix2.CBegin(), ret.Begin(), [&](MatrixType i, MatrixType j) { return (i > j) ? i : j; });
	return ret;
}

CMatrix CMatrix::Minimum(const IMatrix &Matrix1, MatrixType Value2)
{
	CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
	transform(Matrix1.CBegin(), Matrix1.CEnd(), ret.Begin(), [Value2](MatrixType i) { return (i < Value2) ? i : Value2; });
	return ret;
}

CMatrix CMatrix::Maximum(const IMatrix &Matrix1, MatrixType Value2)
{
	CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
	transform(Matrix1.CBegin(), Matrix1.CEnd(), ret.Begin(), [Value2](MatrixType i) { return (i > Value2) ? i : Value2; });
	return ret;
}

CMatrix CMatrix::MinimumWhereNotZero(const IMatrix &Matrix1, MatrixType Value2)
{
	CMatrix ret(Matrix1);
	transform(Matrix1.CBegin(), Matrix1.CEnd(), ret.Begin(), [Value2](MatrixType i) { return (i != 0.0)?((Value2 < i) ? Value2 : i) : i; });
	return ret;
}

CMatrix CMatrix::MaximumWhereNotZero(const IMatrix &Matrix1, MatrixType Value2)
{
	CMatrix ret(Matrix1);
	transform(Matrix1.CBegin(), Matrix1.CEnd(), ret.Begin(), [Value2](MatrixType i) { return (i != 0.0) ? ((Value2 > i) ? Value2 : i) : i; });
	return ret;
}

IMatrix& CMatrix::Transpose()
{
	Transposed = !Transposed;
	doPartitionsExist = false;
	return *this;
}

bool CMatrix::IsTransposed() const
{
	return Transposed;
}

CMatrix CMatrix::Signum()
{
	CMatrix ret(GetRows(), GetColumns());
	transform(CBegin(), CEnd(), ret.Begin(), [](MatrixType i) 
	{ 
		return ((i > 0.0) ? 1.0 : ((i < 0.0) ? -1.0 : 0.0)); }
	);
	return ret;
}

void CMatrix::SeparateBySign(IMatrix &MNegative, IMatrix &MZero, IMatrix &MPositive)
{
	MatrixType Value;
	MNegative.Zero();
	MZero.Zero();
	MPositive.Zero();
	for (uint index = 0; index < (Rows*Columns); index++)
	{
		Value = (*matrix)[index];
		if (Value > 0.0) MPositive[index] = 1.0;
		if (Value == 0.0) MZero[index] = 1.0;
		if (Value < 0.0) MNegative[index] = 1.0;
	}
}

void CMatrix::ConjoinBySign(const IMatrix &MNegative, const IMatrix &MZero, const IMatrix &MPositive)
{
	Lock lock(*locker);
	for (uint index = 0; index < (Rows*Columns); index++)
	{
		if (MPositive[index] != 0.0) (*matrix)[index] = MPositive[index];
		if (MZero[index] != 0.0) (*matrix)[index] = MZero[index];
		if (MNegative[index] != 0.0) (*matrix)[index] = MNegative[index];
	}
}

void CMatrix::NonLockingUpper()
{
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}

	for (uint k = 0; k < (GetRows() - 1); k++)
	{
		for (uint i = k + 1; i < GetRows(); i++)
		{
			MatrixType g = Get(i, k) / Get(k, k);
			for (uint j = k + 1;j < GetRows();j++)
				NonLockingSet(i, j, (Get(i, j) - g * Get(k, j)));
		}
	}
}

void CMatrix::Upper()
{
	Lock lock(*locker);
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}

	for (uint k = 0; k < (GetRows() - 1); k++)
	{
		for (uint i = k + 1; i < GetRows(); i++)
		{
			MatrixType g = Get(i, k) / Get(k, k);
			for (uint j = k + 1;j < GetRows();j++)
				NonLockingSet(i, j, (Get(i, j) - g * Get(k, j)));
		}
	}
}

MatrixType CMatrix::Det()
{
	Lock lock(*locker);
	MatrixType det = 0.0;
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}

	CMatrix &upper = *this;
	upper.NonLockingUpper();

	det = upper.Get(0, 0);
	for (uint i = 1; i < GetRows(); i++)
	{
		det *= upper.Get(i, i);
	}
	return det;
}

MatrixType CMatrix::Average()
{
	Lock lock(*locker);
	MatrixType sum = accumulate(CBegin(), CEnd(), 0.0, [&](MatrixType i, MatrixType j) { 
		return i + fabsl(j); 
	});
	return sum / (MatrixType)(Rows*Columns);
}

void CMatrix::Rand(MatrixType min, MatrixType max)
{
	Lock lock(*locker);
	random_device rnd_device;
	mt19937_64 mersenne_engine(rnd_device());
	uniform_real_distribution<MatrixType> dist(min, max);
	auto rand = std::bind(dist, mersenne_engine);

	generate(Begin(), End(), rand);
}

void CMatrix::Normalize(MatrixType min, MatrixType max, MatrixType &MMin, MatrixType &MMax)
{
	Lock lock(*locker);
	MatrixType Multiplier;
	MMin = (*matrix)[0];
	MMax = (*matrix)[0];
	for (auto i : (*matrix))
	{
		if (i <= MMin) MMin = i;
		if (i >= MMax) MMax = i;
	}
	Multiplier = (MMax - MMin) / (max - min);
	if ((Multiplier) == 0) Multiplier = 0.000000000001;
	transform(CBegin(), CEnd(), Begin(), [MMin, min, Multiplier](MatrixType i) { return ((i - MMin) / Multiplier) + min; });
}

void CMatrix::NormalizeRows(MatrixType min, MatrixType max, IMatrix &Bounds)
{
	Lock lock(*locker);
	CMatrix Multiplier(Rows, 1);
	MatrixType Temp;
	CMatrix MMin(GetColumn(0));
	CMatrix MMax(GetColumn(0));
	for (uint column = 0; column < GetColumns(); column++)
	{
		for (uint row = 0; row < GetRows(); row++)
		{
			if (Get(row, column) <= MMin.Get(row, 0)) MMin.NonLockingSet(row, 0, Get(row, column));
			if (Get(row, column) >= MMax.Get(row, 0)) MMax.NonLockingSet(row, 0, Get(row, column));
		}
	}
	for (uint row = 0; row < GetRows(); row++)
		Multiplier.NonLockingSet(row, 0, ((MMax.Get(row, 0) - MMin.Get(row, 0)) / (max - min)));

	for (uint column = 0; column < GetColumns(); column++)
	{
		for (uint row = 0; row < GetRows(); row++)
		{
			Temp = ((Get(row, column) - MMin.Get(row, 0)) / Multiplier.Get(row, 0)) + min;
			NonLockingSet(row, column, Temp);
		}
	}
	Bounds.SetColumn(MMin.GetColumn(0), 0);
	Bounds.SetColumn(MMax.GetColumn(0), 1);
}

void CMatrix::DeNormalizeRows(IMatrix &Bounds)
{
	Lock lock(*locker);
	CMatrix Multiplier(Rows, 1);
	CMatrix Result(Rows, 2);
	MatrixType Temp;
	MatrixType max, min;
	IMatrix& MMin = Bounds.GetColumn(0);
	IMatrix& MMax = Bounds.GetColumn(1);
	min = Get(0, 0);
	max = Get(0, 0);
	for (uint column = 0; column < GetColumns(); column++)
	{
		if (Get(0, column) <= min) min = Get(0, column);
		if (Get(0, column) >= max) max = Get(0, column);
	}
	for (uint row = 0; row < GetRows(); row++)
	{
		Multiplier.NonLockingSet(row, 0, ((MMax.Get(row, 0) - MMin.Get(row, 0)) / (max - min)));
	}
	for (uint column = 0; column < GetColumns(); column++)
	{
		for (uint row = 0; row < GetRows(); row++)
		{
			Temp = ((Get(row, column) - min)*Multiplier.Get(row, 0)) + MMin.Get(row, 0);
			NonLockingSet(row, column, Temp);
		}
	}
}

uint CMatrix::GetRows() const
{
	return Transposed ? Columns : Rows;
}

void CMatrix::SetRows(uint rows)
{
	Rows = rows;
}

uint CMatrix::GetColumns() const
{
	return Transposed ? Rows : Columns;
}

void CMatrix::SetColumns(uint columns)
{
	Columns = columns;
}

MatrixType& CMatrix::operator[](uint index)
{
	return (*matrix)[index];
}

const MatrixType& CMatrix::operator[](uint index) const
{
	return (*matrix)[index];
}

void CMatrix::Write(ofstream &outputStream) const
{
	try
	{
		outputStream.write((const char *)&Rows, sizeof(uint));
		outputStream.write((const char *)&Columns, sizeof(uint));
		copy(CBegin(), CEnd(), ostream_iterator<MatrixType>(outputStream));
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

void CMatrix::Read(ifstream &inputStream)
{
	try
	{
		inputStream.read((char *)&Rows, sizeof(uint));
		inputStream.read((char *)&Columns, sizeof(uint));
		matrix = make_shared<vector<MatrixType>>(vector<MatrixType>((size_t)Rows*Columns));
		matrix->resize(Rows*Columns);
		copy(istream_iterator<MatrixType>(inputStream), istream_iterator<MatrixType>(), back_inserter(*matrix));
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

vector<MatrixType>::iterator CMatrix::Begin() 
{
	return (Transposed ? 
		transposed_iterator(this, addressof(*matrix)) : matrix->begin());
}

vector<MatrixType>::iterator CMatrix::End()
{
	return end(*matrix);
}

vector<MatrixType>::iterator CMatrix::OriginalBegin()
{
	return begin(*matrix);
}

vector<MatrixType>::iterator CMatrix::OriginalEnd()
{
	return end(*matrix);
}

const vector<MatrixType>::const_iterator CMatrix::CBegin() const
{
	return (Transposed ? const_transposed_iterator(this, addressof(*matrix)) : matrix->cbegin());
}

const vector<MatrixType>::const_iterator CMatrix::CEnd() const
{
	return cend(*matrix);
}

const vector<MatrixType>::const_iterator CMatrix::OriginalCBegin() const
{
	return cbegin(*matrix);
}

const vector<MatrixType>::const_iterator CMatrix::OriginalCEnd() const
{
	return cend(*matrix);
}
