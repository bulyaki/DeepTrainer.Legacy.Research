//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#ifndef MTypeH
#define MTypeH

#ifdef NNTRAINERLIB_EXPORTS
#define NNTRAINERLIB_API __declspec(dllexport)
#else
#define NNTRAINERLIB_API __declspec(dllimport)
#endif

#define MatrixType float
#define CUDA_BLOCK_SIZE 8
typedef unsigned int uint;

#endif
