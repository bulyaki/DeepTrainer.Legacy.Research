//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#ifndef MTypeH
#define MTypeH

#ifndef DEEPTRAINER_API
#if defined(_WIN32) || defined(_MSC_VER)
#ifdef NNTRAINERLIB_EXPORTS
#define DEEPTRAINER_API __declspec(dllexport)
#else
#define DEEPTRAINER_API __declspec(dllimport)
#endif
#else
#define DEEPTRAINER_API __attribute__((visibility("default")))
#endif
#endif

#define MatrixType float
#define CUDA_BLOCK_SIZE 8
typedef unsigned int uint;

#endif
