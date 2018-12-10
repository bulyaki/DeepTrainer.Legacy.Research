//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include "cudaMatrixMultiplierKernel.cuh"
#include "../DeepTrainerLib/mtype.h"
//#include <helper_functions.h>
//#include <helper_cuda.h>

static const char *_cudaGetErrorEnum(cudaError_t error) {
	return cudaGetErrorName(error);
}

template <typename T>
void check(T result, char const *const func, const char *const file, int const line) 
{
	if (result) {
//		fprintf(stderr, "CUDA error at %s:%d code=%d(%s) \"%s\" \n", file, line,
//			static_cast<unsigned int>(result), _cudaGetErrorEnum(result), func);
			cudaDeviceReset();
			// Make sure we call CUDA Device Reset before exiting
			exit(EXIT_FAILURE);
	}
}

#define checkCudaErrors(val) check((val), #val, __FILE__, __LINE__)

//#include <stdio.h>

__device__ float GetElement(const KernelCudaMatrix &A, int row, int col)
{
	return A.values[row * A.stride + col];
}

__device__ void SetElement(KernelCudaMatrix &A, int row, int col, float value)
{
	A.values[row * A.stride + col] = value;
}

__device__ void AddElement(KernelCudaMatrix &A, int row, int col, float value)
{
	A.values[row * A.stride + col] += value;
}

__device__ KernelCudaMatrix GetSubMatrix(KernelCudaMatrix &A, int row, int col)
{
	KernelCudaMatrix Asub;
	Asub.width = CUDA_BLOCK_SIZE;
	Asub.height = CUDA_BLOCK_SIZE;
	Asub.stride = A.stride;
	Asub.values = &A.values[A.stride * CUDA_BLOCK_SIZE * row + CUDA_BLOCK_SIZE * col];
	return Asub;
}

__global__ void MatMul(
	float* A, float* B, float* C, 
	int ARows, int ACols, 
	int BRows, int BCols, 
	int CRows, int CCols)
{
	float CValue = 0;

	int Row = blockIdx.y*CUDA_BLOCK_SIZE + threadIdx.y;
	int Col = blockIdx.x*CUDA_BLOCK_SIZE + threadIdx.x;

	__shared__ float As[CUDA_BLOCK_SIZE][CUDA_BLOCK_SIZE];
	__shared__ float Bs[CUDA_BLOCK_SIZE][CUDA_BLOCK_SIZE];

	for (int k = 0; k < (CUDA_BLOCK_SIZE + ACols - 1) / CUDA_BLOCK_SIZE; k++) {

		if (k*CUDA_BLOCK_SIZE + threadIdx.x < ACols && Row < ARows)
			As[threadIdx.y][threadIdx.x] = A[Row*ACols + k * CUDA_BLOCK_SIZE + threadIdx.x];
		else
			As[threadIdx.y][threadIdx.x] = 0.0;

		if (k*CUDA_BLOCK_SIZE + threadIdx.y < BRows && Col < BCols)
			Bs[threadIdx.y][threadIdx.x] = B[(k*CUDA_BLOCK_SIZE + threadIdx.y)*BCols + Col];
		else
			Bs[threadIdx.y][threadIdx.x] = 0.0;

		__syncthreads();

		for (int n = 0; n < CUDA_BLOCK_SIZE; ++n)
			CValue += As[threadIdx.y][n] * Bs[n][threadIdx.x];

		__syncthreads();
	}

	if (Row < CRows && Col < CCols)
		C[((blockIdx.y * blockDim.y + threadIdx.y)*CCols) +
		(blockIdx.x * blockDim.x) + threadIdx.x] = CValue;
}


void MatMul(KernelCudaMatrix& A, KernelCudaMatrix &B, KernelCudaMatrix &C)
{
	cudaError_t err;
	KernelCudaMatrix d_A;
	d_A.width = d_A.stride = A.width; 
	d_A.height = A.height;
	size_t size = A.width * A.height * sizeof(float);
	err = cudaMalloc(&d_A.values, size);
	err = cudaMemcpy(d_A.values, A.values, size, cudaMemcpyHostToDevice);
	KernelCudaMatrix d_B;
	d_B.width = d_B.stride = B.width; d_B.height = B.height;
	size = B.width * B.height * sizeof(float);
	err = cudaMalloc(&d_B.values, size);
	err = cudaMemcpy(d_B.values, B.values, size, cudaMemcpyHostToDevice);
	KernelCudaMatrix d_C;
	d_C.width = d_C.stride = C.width; d_C.height = C.height;
	size = C.width * C.height * sizeof(float);
	err = cudaMalloc(&d_C.values, size);
	//err = cudaMemcpy(d_C.values, C.values, size, cudaMemcpyHostToDevice);

	// Invoke kernel
	dim3 dimBlock(CUDA_BLOCK_SIZE, CUDA_BLOCK_SIZE);
	int xDim = B.width / CUDA_BLOCK_SIZE;
	if (B.width % CUDA_BLOCK_SIZE != 0)
	{
		xDim += CUDA_BLOCK_SIZE;
	}

	int yDim = A.height / CUDA_BLOCK_SIZE;
	if (A.height % CUDA_BLOCK_SIZE != 0)
	{
		yDim += CUDA_BLOCK_SIZE;
	}

	dim3 dimGrid(xDim, yDim);
	//MatMulKernel <<<dimGrid, dimBlock >>> (d_A, d_B, d_C);
	MatMul <<<dimGrid, dimBlock >>> (d_A.values, d_B.values, d_C.values, d_A.height, d_A.width , d_B.height, d_B.width, d_C.height, d_C.width);

	cudaDeviceSynchronize();
	// Read C from device memory
	err = cudaMemcpy(C.values, d_C.values, size, cudaMemcpyDeviceToHost);

	// Free device memory
	cudaFree(d_A.values);
	cudaFree(d_B.values);
	cudaFree(d_C.values);
}
