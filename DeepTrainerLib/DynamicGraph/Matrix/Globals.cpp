//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "Globals.h"
#include <stdexcept>

namespace DeepTrainer::DynamicGraph::Matrix
{
	DEEPTRAINER_API unsigned int Globals::MatrixPartitionSize = 8;

	void Globals::SetMatrixPartitionSize(int size)
	{
		if (size != 4 && size != 8)
			throw std::invalid_argument("Matrix partitions must be 4 or 8");
		MatrixPartitionSize = static_cast<unsigned int>(size);
	}
}
