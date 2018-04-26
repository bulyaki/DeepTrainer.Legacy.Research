#pragma once
#include "BackpropagationBase.h"
class CResilientPropagation : public CBackpropagationBase
{
public:
	long double RPropUpdateIncrement;
	long double RPropUpdateDecrement;
	long double RPropMinUpdate;
	long double RPropMaxUpdate;
public:
	NNTRAINERLIB_API CResilientPropagation(CNeuralNetwork &neuralNetwork);
	NNTRAINERLIB_API ~CResilientPropagation();
	NNTRAINERLIB_API CResilientPropagation(const CResilientPropagation& other);
	NNTRAINERLIB_API CResilientPropagation(CResilientPropagation&& other);
	NNTRAINERLIB_API CResilientPropagation& operator=(const CResilientPropagation& other);
	NNTRAINERLIB_API CResilientPropagation& operator=(CResilientPropagation&& other);
	NNTRAINERLIB_API virtual double Learn();
private:
	void GetSummedGradient(void);
};

