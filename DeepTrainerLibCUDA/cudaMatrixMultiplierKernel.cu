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

__global__ void MatMulKernel(KernelCudaMatrix &A, KernelCudaMatrix &B, KernelCudaMatrix &C)
{
	/*
	// Block row and column
	int blockRow = blockIdx.y;
	int blockCol = blockIdx.x;

	// Each thread block computes one sub-matrix Csub of C
	KernelCudaMatrix Csub = GetSubMatrix(C, blockRow, blockCol);

	// Each thread computes one element of Csub
	// by accumulating results into Cvalue
	float Cvalue = 0;

	// Thread row and column within Csub
	int row = threadIdx.y;
	int col = threadIdx.x;

	// Loop over all the sub-matrices of A and B that are
	// required to compute Csub
	// Multiply each pair of sub-matrices together
	// and accumulate the results
	for (int m = 0; m < (A.width / CUDA_BLOCK_SIZE); ++m) {

		// Get sub-matrix Asub of A
		KernelCudaMatrix Asub = GetSubMatrix(A, blockRow, m);

		// Get sub-matrix Bsub of B
		KernelCudaMatrix Bsub = GetSubMatrix(B, m, blockCol);

		// Shared memory used to store Asub and Bsub respectively
		__shared__ float As[CUDA_BLOCK_SIZE][CUDA_BLOCK_SIZE];
		__shared__ float Bs[CUDA_BLOCK_SIZE][CUDA_BLOCK_SIZE];

		// Load Asub and Bsub from device memory to shared memory
		// Each thread loads one element of each sub-matrix
		As[row][col] = GetElement(Asub, row, col);
		Bs[row][col] = GetElement(Bsub, row, col);

		// Synchronize to make sure the sub-matrices are loaded
		// before starting the computation
		__syncthreads();
		// Multiply Asub and Bsub together
		for (int e = 0; e < CUDA_BLOCK_SIZE; ++e)
			Cvalue += As[row][e] * Bs[e][col];

		// Synchronize to make sure that the preceding
		// computation is done before loading two new
		// sub-matrices of A and B in the next iteration
		__syncthreads();
	}

	// Write Csub to device memory
	// Each thread writes one element
	SetElement(Csub, row, col, Cvalue);
	//AddElement(Csub, row, col, Cvalue);
	*/

	float Cvalue = 0;
	int row = blockIdx.y*blockDim.y + threadIdx.y;
	int col = blockIdx.x*blockDim.x + threadIdx.x;
	for (int e = 0; e < A.width; ++e)
	{
		Cvalue += A.values[row*A.width + e] * B.values[e*B.width + col];
	}
	C.values[row*C.width + col] = Cvalue;
}

template <int BLOCK_SIZE> __global__ void MatrixMulCUDA(float *C, float *A, float *B, int wA, int wB) 
{
	// Block index
	int bx = blockIdx.x;
	int by = blockIdx.y;

	// Thread index
	int tx = threadIdx.x;
	int ty = threadIdx.y;

	// Index of the first sub-matrix of A processed by the block
	int aBegin = wA * BLOCK_SIZE * by;

	// Index of the last sub-matrix of A processed by the block
	int aEnd = aBegin + wA - 1;

	// Step size used to iterate through the sub-matrices of A
	int aStep = BLOCK_SIZE;

	// Index of the first sub-matrix of B processed by the block
	int bBegin = BLOCK_SIZE * bx;

	// Step size used to iterate through the sub-matrices of B
	int bStep = BLOCK_SIZE * wB;

	// Csub is used to store the element of the block sub-matrix
	// that is computed by the thread
	float Csub = 0;

	// Loop over all the sub-matrices of A and B
	// required to compute the block sub-matrix
	for (int a = aBegin, b = bBegin;
		a <= aEnd;
		a += aStep, b += bStep) {
		// Declaration of the shared memory array As used to
		// store the sub-matrix of A
		__shared__ float As[BLOCK_SIZE][BLOCK_SIZE];

		// Declaration of the shared memory array Bs used to
		// store the sub-matrix of B
		__shared__ float Bs[BLOCK_SIZE][BLOCK_SIZE];

		// Load the matrices from device memory
		// to shared memory; each thread loads
		// one element of each matrix
		As[ty][tx] = A[a + wA * ty + tx];
		Bs[ty][tx] = B[b + wB * ty + tx];

		// Synchronize to make sure the matrices are loaded
		__syncthreads();

		// Multiply the two matrices together;
		// each thread computes one element
		// of the block sub-matrix
#pragma unroll

		for (int k = 0; k < BLOCK_SIZE; ++k) {
			Csub += As[ty][k] * Bs[k][tx];
		}

		// Synchronize to make sure that the preceding
		// computation is done before loading two new
		// sub-matrices of A and B in the next iteration
		__syncthreads();
	}

	// Write the block sub-matrix to device memory;
	// each thread writes one element
	int c = wB * BLOCK_SIZE * by + BLOCK_SIZE * bx;
	C[c + wB * ty + tx] = Csub;
}

void ConstantInit(float *data, int size, float val) {
	for (int i = 0; i < size; ++i) {
		data[i] = val;
	}
}


int MatrixMultiply(KernelCudaMatrix& A, KernelCudaMatrix &B, KernelCudaMatrix &C)
{
	dim3 dimsA(A.width, A.height, 1);
	dim3 dimsB(B.width, B.height, 1);

	// Allocate host memory for matrices A and B
	unsigned int size_A = dimsA.x * dimsA.y;
	unsigned int mem_size_A = sizeof(float) * size_A;
	unsigned int size_B = dimsB.x * dimsB.y;
	unsigned int mem_size_B = sizeof(float) * size_B;

	// Allocate device memory
	float *d_A, *d_B, *d_C;

	// Allocate host matrix C
	dim3 dimsC(dimsB.x, dimsA.y, 1);
	unsigned int mem_size_C = dimsC.x * dimsC.y * sizeof(float);

	checkCudaErrors(cudaMalloc(reinterpret_cast<void **>(&d_A), mem_size_A));

	checkCudaErrors(cudaMalloc(reinterpret_cast<void **>(&d_B), mem_size_B));

	checkCudaErrors(cudaMalloc(reinterpret_cast<void **>(&d_C), mem_size_C));

	// copy host memory to device
	checkCudaErrors(cudaMemcpy(d_A, A.values, mem_size_A, cudaMemcpyHostToDevice));
	checkCudaErrors(cudaMemcpy(d_B, B.values, mem_size_B, cudaMemcpyHostToDevice));
	//checkCudaErrors(cudaMemcpy(d_C, C.values, mem_size_C, cudaMemcpyHostToDevice));
	// Setup execution parameters
	dim3 threads(CUDA_BLOCK_SIZE, CUDA_BLOCK_SIZE);
//	dim3 grid(dimsB.x / threads.x, dimsA.y / threads.y);

	// Create and start timer
	printf("Computing result using CUDA Kernel...\n");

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

	// Performs warmup operation using matrixMul CUDA kernel
	if (CUDA_BLOCK_SIZE == 16) {
		MatrixMulCUDA<16> <<< dimGrid, threads >>> (d_C, d_B, d_A, dimsA.x, dimsB.x);
	}
	else {
		MatrixMulCUDA<32> <<< dimGrid, threads >>> (d_C, d_B, d_A, dimsA.x, dimsB.x);
	}

	cudaDeviceSynchronize();

	checkCudaErrors(cudaMemcpy(C.values, d_C, mem_size_C, cudaMemcpyDeviceToHost));

	bool correct = true;

	checkCudaErrors(cudaFree(d_A));
	checkCudaErrors(cudaFree(d_B));
	checkCudaErrors(cudaFree(d_C));

	if (correct) {
		return EXIT_SUCCESS;
	}
	else {
		return EXIT_FAILURE;
	}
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
