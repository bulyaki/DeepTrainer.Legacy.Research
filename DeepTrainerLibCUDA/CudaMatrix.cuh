//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <thrust/host_vector.h>
#include <thrust/device_vector.h>
#include <thrust/device_allocator.h>
#include "../DeepTrainerLib/mtype.h"


using namespace thrust;

__device__ struct KernelCudaMatrix
{
public:
	MatrixType* values;
	int width;
	int height;
	int stride;
};