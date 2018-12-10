//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "IMatrix.h"

namespace DeepTrainer
{
	class CMatrix;

	class Regularization
	{
	public:
		Regularization()
			: LearnRate(0.003)
			, RegularizationConstant(0.01)
			, L2Multiplier([this](unsigned long TrainingPatterns) { return 1.0 - (LearnRate * RegularizationConstant) / ((MatrixType)TrainingPatterns); })
		{}
		MatrixType LearnRate;
		MatrixType RegularizationConstant;
		function<MatrixType(unsigned long TrainingPatterns)> L2Multiplier;
	};
}