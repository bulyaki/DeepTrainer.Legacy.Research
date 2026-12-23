//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "cudaMatrixMultiplierKernel.cuh"
#include <cuda_runtime.h>
#include <stdexcept>

namespace {
constexpr unsigned tile = 16;

__global__ void multiply(KernelCudaMatrix a, KernelCudaMatrix b, KernelCudaMatrix c)
{
    __shared__ float left[tile][tile];
    __shared__ float right[tile][tile];
    const unsigned x = threadIdx.x, y = threadIdx.y;
    const unsigned col = blockIdx.x * tile + x, row = blockIdx.y * tile + y;
    float sum = 0;
    for (unsigned k = 0; k < a.width; k += tile) {
        left[y][x] = row < a.height && k + x < a.width
            ? a.values[static_cast<size_t>(row) * a.width + k + x] : 0;
        right[y][x] = k + y < b.height && col < b.width
            ? b.values[static_cast<size_t>(k + y) * b.width + col] : 0;
        __syncthreads();
        for (unsigned i = 0; i < tile; ++i) sum += left[y][i] * right[i][x];
        __syncthreads();
    }
    if (row < c.height && col < c.width)
        c.values[static_cast<size_t>(row) * c.width + col] = sum;
}

bool valid(const KernelCudaMatrix& m)
{
    return m.values && m.width > 0 && m.height > 0 && (m.stride == 0 || m.stride >= m.width);
}

struct DeviceMatrix {
    KernelCudaMatrix matrix{};
    DeviceMatrix() = default;
    DeviceMatrix(const DeviceMatrix&) = delete;
    DeviceMatrix& operator=(const DeviceMatrix&) = delete;
    ~DeviceMatrix() { if (matrix.values) cudaFree(matrix.values); }

    cudaError_t allocate(const KernelCudaMatrix& host)
    {
        matrix.width = matrix.stride = host.width;
        matrix.height = host.height;
        return cudaMalloc(&matrix.values, sizeof(float) * host.width * host.height);
    }

    cudaError_t copy(const KernelCudaMatrix& host, cudaMemcpyKind direction)
    {
        const size_t row = sizeof(float) * matrix.width;
        const size_t pitch = host.stride ? sizeof(float) * host.stride : row;
        if (direction == cudaMemcpyHostToDevice)
            return cudaMemcpy2D(matrix.values, row, host.values, pitch, row, host.height, direction);
        return cudaMemcpy2D(host.values, pitch, matrix.values, row, row, host.height, direction);
    }
};
}

int MatrixMultiply(KernelCudaMatrix& a, KernelCudaMatrix& b, KernelCudaMatrix& c)
{
    if (!valid(a) || !valid(b) || !valid(c) || a.width != b.height ||
        c.width != b.width || c.height != a.height) return cudaErrorInvalidValue;

    DeviceMatrix left, right, result;
    auto status = left.allocate(a);
    if (status == cudaSuccess) status = right.allocate(b);
    if (status == cudaSuccess) status = result.allocate(c);
    if (status == cudaSuccess) status = left.copy(a, cudaMemcpyHostToDevice);
    if (status == cudaSuccess) status = right.copy(b, cudaMemcpyHostToDevice);
    if (status != cudaSuccess) return status;

    const dim3 grid((c.width + tile - 1) / tile, (c.height + tile - 1) / tile);
    multiply<<<grid, dim3(tile, tile)>>>(left.matrix, right.matrix, result.matrix);
    status = cudaGetLastError();
    if (status != cudaSuccess) return status;
    return result.copy(c, cudaMemcpyDeviceToHost);
}

void MatMul(KernelCudaMatrix& a, KernelCudaMatrix& b, KernelCudaMatrix& c)
{
    const auto status = static_cast<cudaError_t>(MatrixMultiply(a, b, c));
    if (status != cudaSuccess) throw std::runtime_error(cudaGetErrorString(status));
}
