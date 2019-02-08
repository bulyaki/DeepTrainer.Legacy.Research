//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once
#include "mtype.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		class IBackpropagation
		{
		public:
			virtual void SetLearnRate(MatrixType) = 0;
			virtual void SetMomentum(MatrixType) = 0;
			virtual void SetL2Lambda(MatrixType) = 0;
			virtual MatrixType GetLearnRate() = 0;
			virtual MatrixType GetMomentum() = 0;
			virtual MatrixType GetL2Lambda() = 0;
		};
	}
}
