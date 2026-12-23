//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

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

#pragma once

namespace DeepTrainer
{
	namespace StaticGraph
	{
		class Globals
		{
		public:
			DEEPTRAINER_API static void SetMatrixPartitionSize(int size);
			DEEPTRAINER_API static unsigned int MatrixPartitionSize;
		};
	}
}
