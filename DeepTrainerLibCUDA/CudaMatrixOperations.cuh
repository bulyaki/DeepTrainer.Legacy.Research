//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <thrust/host_vector.h>
#include <thrust/device_vector.h>
#include "CudaMatrix.cuh"
#include "cudaMatrixMultiplierKernel.cuh"
//#include "../DeepTrainerLib/mtype.h"

using namespace thrust;

class CudaMatrixOperations
{
	//////////////////////////////////////////////////////////////////////////
	/// dst = src
	///
	__device__ __host__ static void Copy(CudaMatrix &dst, const CudaMatrix& src)
	{
		if (dst.values.size() == src.values.size())
		{
			copy(src.values.cbegin(), src.values.cend(), dst.values.begin());
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst += src
	///
	__device__ __host__ static void Add(CudaMatrix &dst, const CudaMatrix& src)
	{
		if (dst.values.size() == src.values.size())
		{
			transform(src.values.cbegin(), src.values.cend(), src.values.cbegin(), dst.values.begin(), [](MatrixType a, MatrixType b) { return a + b; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst = A + B
	///
	__device__ __host__ static void Add(CudaMatrix &dst, const CudaMatrix& A, const CudaMatrix& B)
	{
		if (dst.values.size() == A.values.size() && dst.values.size() == B.values.size())
		{
			transform(A.values.cbegin(), A.values.cend(), B.values.cbegin(), dst.values.begin(), [](MatrixType a, MatrixType b) { return a + b; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst += scalar
	///
	__device__ __host__ static void Add(CudaMatrix &dst, const MatrixType& scalar)
	{
		transform(dst.values.cbegin(), dst.values.cend(), dst.values.begin(), [=](MatrixType a) { return a + scalar; });
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst = A + scalar
	///
	__device__ __host__ static void Add(CudaMatrix &dst, const CudaMatrix& A, const MatrixType& scalar)
	{
		if (dst.values.size() == A.values.size())
		{
			transform(A.values.cbegin(), A.values.cend(), dst.values.begin(), [=](MatrixType a) { return a + scalar; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst -= src
	///
	__device__ __host__ static void Sub(CudaMatrix &dst, const CudaMatrix& src)
	{
		if (dst.values.size() == src.values.size())
		{
			transform(src.values.cbegin(), src.values.cend(), src.values.cbegin(), dst.values.begin(), [](MatrixType a, MatrixType b) { return a - b; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst = A - B
	///
	__device__ __host__ static void Sub(CudaMatrix &dst, const CudaMatrix& A, const CudaMatrix& B)
	{
		if (dst.values.size() == A.values.size() && dst.values.size() == B.values.size())
		{
			transform(A.values.cbegin(), A.values.cend(), B.values.cbegin(), dst.values.begin(), [](MatrixType a, MatrixType b) { return a - b; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst -= scalar
	///
	__device__ __host__ static void Sub(CudaMatrix &dst, const MatrixType& scalar)
	{
		transform(dst.values.cbegin(), dst.values.cend(), dst.values.begin(), [=](MatrixType a) { return a - scalar; });
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst = A - scalar
	///
	__device__ __host__ static void Sub(CudaMatrix &dst, const CudaMatrix& A, const MatrixType& scalar)
	{
		if (dst.values.size() == A.values.size())
		{
			transform(A.values.cbegin(), A.values.cend(), dst.values.begin(), [=](MatrixType a) { return a - scalar; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst /= src
	///
	__device__ __host__ static void Div(CudaMatrix &dst, const CudaMatrix& src)
	{
		if (dst.values.size() == src.values.size())
		{
			transform(src.values.cbegin(), src.values.cend(), src.values.cbegin(), dst.values.begin(), [](MatrixType a, MatrixType b) { return b / a; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst = A / B
	///
	__device__ __host__ static void Div(CudaMatrix &dst, const CudaMatrix& A, const CudaMatrix& B)
	{
		if (dst.values.size() == A.values.size() && dst.values.size() == B.values.size())
		{
			transform(A.values.cbegin(), A.values.cend(), B.values.cbegin(), dst.values.begin(), [](MatrixType a, MatrixType b) { return a / b; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst /= scalar
	///
	__device__ __host__ static void Div(CudaMatrix &dst, const MatrixType& scalar)
	{
		transform(dst.values.cbegin(), dst.values.cend(), dst.values.begin(), [=](MatrixType a) { return a / scalar; });
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst = a / scalar
	///
	__device__ __host__ static void Div(CudaMatrix &dst, const CudaMatrix& A, const MatrixType& scalar)
	{
		if (dst.values.size() == A.values.size())
		{
			transform(A.values.cbegin(), A.values.cend(), dst.values.begin(), [=](MatrixType a) { return a / scalar; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst *= src
	///
	__device__ __host__ static void Mul(CudaMatrix &dst, const CudaMatrix& src)
	{
		Mul(dst, dst, src);
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst = A * B
	///
	__device__ __host__ static void Mul(CudaMatrix &dst, const CudaMatrix& A, const CudaMatrix& B)
	{
		if (dst.values.size() == A.values.size() && dst.values.size() == B.values.size())
		{
			transform(A.values.cbegin(), A.values.cend(), B.values.cbegin(), dst.values.begin(), [](MatrixType a, MatrixType b) { return a * b; });
		}
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst *= scalar
	///
	__device__ __host__ static void Mul(CudaMatrix &dst, const MatrixType& scalar)
	{
		transform(dst.values.cbegin(), dst.values.cend(), dst.values.begin(), [=](MatrixType a) { return a * scalar; });
	}

	//////////////////////////////////////////////////////////////////////////
	/// dst = A * scalar
	///
	__device__ __host__ static void Mul(CudaMatrix &dst, const CudaMatrix& A, const MatrixType& scalar)
	{
		if (dst.values.size() == A.values.size())
		{
			transform(A.values.cbegin(), A.values.cend(), dst.values.begin(), [=](MatrixType a) { return a * scalar; });
		}
	}
};
