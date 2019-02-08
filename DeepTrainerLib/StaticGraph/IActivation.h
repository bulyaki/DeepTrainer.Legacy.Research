//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <memory>
#include <vector>
#include <fstream>
#include <functional>
#include "mtype.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		using namespace std;
		using namespace placeholders;

		enum EActivation {
			Linear = -3,
			Input = -2,
			Sigmoid = 0,
			HyperbolicTangent = 1,
			ArcusTangent = 2,
			ReLU = 3,
			PReLU = 4,
			ELU = 5,
			SoftPlus = 6
		};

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
			virtual EActivation GetActivationType() = 0;
		};
	}
}
