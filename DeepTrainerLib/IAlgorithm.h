//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once
#include "IMatrix.h"
class CMatrix;

class IAlgorithm
{
public:
	virtual double Learn() = 0;
	virtual CMatrix ActivateForward(const IMatrix &Inputs) = 0;
	virtual void ActivateBack(IMatrix& Inputs, const IMatrix &Outputs) = 0;
	virtual void PropagateForward() = 0;
	virtual void PropagateBack() = 0;
	virtual void Test() = 0;
};

