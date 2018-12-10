//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <thrust/host_vector.h>
#include <thrust/device_vector.h>
#include "CudaMatrix.cuh"

void MatMul(KernelCudaMatrix& A, KernelCudaMatrix &B, KernelCudaMatrix &C);
int MatrixMultiply(KernelCudaMatrix& A, KernelCudaMatrix &B, KernelCudaMatrix &C);