//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

struct KernelCudaMatrix
{
    float* values;
    int width;
    int height;
    int stride = 0; // Zero selects contiguous rows. Otherwise measured in floats.
};
