//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <thrust/host_vector.h>
#include <thrust/device_vector.h>
#include <thrust/device_allocator.h>
#include "CudaMatrix.cuh"

using namespace thrust;

struct CudaLayer
{
public:
	__device__ device_vector<CudaMatrix, device_allocator<CudaMatrix>> layerParameters;
};
