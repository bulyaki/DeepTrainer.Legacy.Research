//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../DeepTrainerLib/mtype.h"

namespace DeepTrainer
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