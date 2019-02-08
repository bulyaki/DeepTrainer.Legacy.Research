//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once
#include "mtype.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		class IResilientPropagation
		{
		public:
			virtual void SetUpdateIncrement(MatrixType) = 0;
			virtual void SetUpdateDecrement(MatrixType) = 0;
			virtual void SetUpdateMinimum(MatrixType) = 0;
			virtual void SetUpdateMaximum(MatrixType) = 0;
			virtual MatrixType GetUpdateIncrement() = 0;
			virtual MatrixType GetUpdateDecrement() = 0;
			virtual MatrixType GetUpdateMinimum() = 0;
			virtual MatrixType GetUpdateMaximum() = 0;
		};
	}
}
