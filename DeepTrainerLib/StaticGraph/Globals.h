//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#ifdef NNTRAINERLIB_EXPORTS
#define NNTRAINERLIB_API __declspec(dllexport)
#else
#define NNTRAINERLIB_API __declspec(dllimport)
#endif

#pragma once

namespace DeepTrainer
{
	namespace StaticGraph
	{
		class Globals
		{
		public:
			NNTRAINERLIB_API static void SetMatrixPartitionSize(int size);
			NNTRAINERLIB_API static unsigned int MatrixPartitionSize;
		};
	}
}
