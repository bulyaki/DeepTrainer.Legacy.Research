//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Globals.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			void Globals::SetMatrixPartitionSize(int size)
			{
				if (size == 4 || size == 8)
					MatrixPartitionSize = size;
			}
		}
	}
}
