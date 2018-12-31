//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Globals.h"

namespace DeepTrainer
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
