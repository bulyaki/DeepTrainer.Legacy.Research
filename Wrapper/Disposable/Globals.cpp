//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "Globals.h"
#include "../../DeepTrainerLib/StaticGraph/Globals.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			void Globals::SetMatrixPartitionSize(int size)
			{
				if (size == 4 || size == 8)
					{
                        DeepTrainer::StaticGraph::Globals::SetMatrixPartitionSize(size);
                        MatrixPartitionSize = size;
                    }
			}
		}
	}
}
