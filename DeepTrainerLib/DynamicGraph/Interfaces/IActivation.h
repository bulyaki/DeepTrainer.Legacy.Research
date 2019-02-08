//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <memory>
#include <vector>
#include <fstream>
#include <functional>
#include "../Algorithms/Types.h"
#include "../mtype.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Interfaces
	{
		using namespace std;
		using namespace placeholders;
		using namespace Algorithms;

		class IActivation
		{
		public:
			virtual MatrixType Forward(MatrixType) = 0;
			virtual void Backward(MatrixType&, MatrixType) = 0;
			virtual MatrixType GetNormalizationUpperBound() const = 0;
			virtual void SetNormalizationUpperBound(MatrixType) = 0;
			virtual MatrixType GetNormalizationLowerBound() const = 0;
			virtual void SetNormalizationLowerBound(MatrixType) = 0;
			virtual MatrixType GetSteepness() const = 0;
			virtual void SetSteepness(MatrixType) = 0;
			virtual Algorithms::EActivationType GetActivationType() = 0;
		};
	}
}
