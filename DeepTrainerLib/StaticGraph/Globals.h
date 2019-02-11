//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#ifdef NNTRAINERLIB_EXPORTS
#define DEEPTRAINER_API __declspec(dllexport)
#else
#define DEEPTRAINER_API __declspec(dllimport)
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
