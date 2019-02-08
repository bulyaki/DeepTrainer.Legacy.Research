//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../DeepTrainerLib/StaticGraph/mtype.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			public ref class Globals abstract sealed
			{
			public:
				static void SetMatrixPartitionSize(int size);
				static unsigned int MatrixPartitionSize;
			};
		}
	}
}