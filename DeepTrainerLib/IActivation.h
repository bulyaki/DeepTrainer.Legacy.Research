//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************
#pragma once
#include <memory>
#include <vector>
#include <fstream>
#include <functional>
#include "mtype.h"

using namespace std;

class IActivation
{
public:
	virtual MatrixType Forward(const MatrixType) const = 0;
	virtual void Backward(MatrixType&, const MatrixType) const = 0;
	virtual MatrixType GetNormalizationUpperBound() const = 0;
	virtual void SetNormalizationUpperBound(const MatrixType) = 0;
	virtual MatrixType GetNormalizationLowerBound() const = 0;
	virtual void SetNormalizationLowerBound(const MatrixType) = 0;
	virtual MatrixType GetSteepness() const = 0;
	virtual void SetSteepness(const MatrixType) = 0;
};