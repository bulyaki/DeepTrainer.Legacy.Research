//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "CudaMatrix.cuh"
#include "CudaLayer.cuh"
//#include "../DeepTrainerLib/mtype.h"

using namespace thrust;

struct CudaNeuralNetwork
{
public:
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> InBounds;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> OutBounds;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> Data;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> InputData;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> OutputData;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> TargetData;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> TestInputData;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> TestOutputData;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> TestTargetData;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> NetworkInput;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> NetworkTestInput;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> Output;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> Target;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> TestOutput;
	__device__ thrust::device_vector<CudaMatrix, thrust::device_allocator<CudaMatrix>> TestTarget;

	__device__ CudaLayer Weight;
	__device__ CudaLayer WeightGradient;
	__device__ CudaLayer WeightUpdate;

	__device__ CudaLayer Bias;
	__device__ CudaLayer BiasGradient;
	__device__ CudaLayer BiasUpdate;

	__device__ CudaLayer PreviousWeightGradient;
	__device__ CudaLayer PreviousWeightUpdate;
	__device__ CudaLayer MetaWeightGradient;

	__device__ CudaLayer PreviousBiasGradient;
	__device__ CudaLayer PreviousBiasUpdate;
	__device__ CudaLayer MetaBiasGradient;

	__device__ CudaLayer NeuronInputs;
	__device__ CudaLayer NeuronOutputs;
	__device__ CudaLayer Error;

	__device__ CudaLayer WeightDecision;
	__device__ CudaLayer WeightUpdatePositive;
	__device__ CudaLayer WeightUpdateZero;
	__device__ CudaLayer WeightUpdateNegative;
	__device__ CudaLayer MetaWeightGradientPositive;
	__device__ CudaLayer MetaWeightGradientZero;
	__device__ CudaLayer MetaWeightGradientNegative;

	__device__ CudaLayer BiasDecision;
	__device__ CudaLayer BiasUpdatePositive;
	__device__ CudaLayer BiasUpdateZero;
	__device__ CudaLayer BiasUpdateNegative;
	__device__ CudaLayer MetaBiasGradientPositive;
	__device__ CudaLayer MetaBiasGradientZero;
	__device__ CudaLayer MetaBiasGradientNegative;
};
