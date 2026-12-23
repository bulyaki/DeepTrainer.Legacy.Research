//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <vector>

namespace DeepTrainer::DynamicGraph::Matrix
{
    // Matrices remain host-accessible. The CUDA kernel owns its device buffers.
    template<class T>
    using DefaultMatrixAllocator = std::allocator<T>;

    template<class T>
    using Vector = std::vector<T>;
}
