//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "IActivation.h"

using namespace placeholders;

//////////////////////////////////////////////////////////////////////////////
/// All these functions are thread safe because in case of reentry they  
/// are not modifying any static data, they only work on the input.
/// In this instance const means thread safety as well.
/// As soon as you need an activation function that needs to store a 
/// static state you will have to use the Threading::Locker class to protect
/// the function from re-entry.
//////////////////////////////////////////////////////////////////////////////

class LinearActivation : public IActivation
{
public:
	LinearActivation() {};
	virtual ~LinearActivation() {};

	virtual MatrixType Forward(MatrixType In) const { return Steepness*In; }
	virtual void Backward(MatrixType& In, MatrixType Out) const { In = Steepness; };
	virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
	virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
	virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
	virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	virtual MatrixType GetSteepness() const { return Steepness; };
	virtual void SetSteepness(MatrixType value) { Steepness = value; };
	virtual EActivation GetActivationType() { return Linear; }
private:
	MatrixType NormalizationUpperBound = 0.0;
	MatrixType NormalizationLowerBound = 0.0;
	MatrixType Steepness = 1.0;
};

typedef LinearActivation InputActivation;

class SigmoidActivation : public IActivation
{
public:
	SigmoidActivation() {};
	virtual ~SigmoidActivation() {};

	virtual MatrixType Forward(MatrixType In) const { return 1.0 / (1.0 + exp(-(Steepness * In))); }
	virtual void Backward(MatrixType& In, MatrixType Out) const { In = Steepness * Out * (1.0 - Out); };
	virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
	virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
	virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
	virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	virtual MatrixType GetSteepness() const { return Steepness; };
	virtual void SetSteepness(MatrixType value) { Steepness = value; };
	virtual EActivation GetActivationType() { return Sigmoid; }
private:
	MatrixType NormalizationUpperBound = 0.9;
	MatrixType NormalizationLowerBound = 0.1;
	MatrixType Steepness = 1.0;
};

class HyperbolicTangentActivation : public IActivation
{
public:
	HyperbolicTangentActivation() {};
	virtual ~HyperbolicTangentActivation() {};

	virtual MatrixType Forward(MatrixType In) const { return tanh(Steepness * In); }
	virtual void Backward(MatrixType& In, MatrixType Out) const { In = Steepness * (1.0 - Out * Out); };
	virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
	virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
	virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
	virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	virtual MatrixType GetSteepness() const { return Steepness; };
	virtual void SetSteepness(MatrixType value) { Steepness = value; };
	virtual EActivation GetActivationType() { return HyperbolicTangent; }
private:
	MatrixType NormalizationUpperBound = 0.9;
	MatrixType NormalizationLowerBound = -0.9;
	MatrixType Steepness = 1.0;
};

class ArcusTangentActivation : public IActivation
{
public:
	ArcusTangentActivation() {};
	virtual ~ArcusTangentActivation() {};

	virtual MatrixType Forward(MatrixType In) const { return atan(Steepness * In); }
	virtual void Backward(MatrixType& In, MatrixType Out) const { In = Steepness / (Steepness * Steepness * In * In + 1); };
	virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
	virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
	virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
	virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	virtual MatrixType GetSteepness()const { return Steepness; };
	virtual void SetSteepness(MatrixType value) { Steepness = value; };
	virtual EActivation GetActivationType() { return ArcusTangent; }
private:
	MatrixType NormalizationUpperBound = 1.0;
	MatrixType NormalizationLowerBound = -1.0;
	MatrixType Steepness = 1.0;
};

class ReLUActivation : public IActivation
{
public:
	ReLUActivation() {};
	virtual ~ReLUActivation() {};

	virtual MatrixType Forward(MatrixType In) const { return In < 0.0 ? 0.0 : In; }
	virtual void Backward(MatrixType& In, MatrixType Out) const { In = In < 0.0 ? 0.0 : 1.0; };
	virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
	virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
	virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
	virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	virtual MatrixType GetSteepness() const { return Steepness; };
	virtual void SetSteepness(MatrixType value) { Steepness = value; };
	virtual EActivation GetActivationType() { return ReLU; }
private:
	MatrixType NormalizationUpperBound = 0.5;
	MatrixType NormalizationLowerBound = -0.5;
	MatrixType Steepness = 1.0;
};

class PReLUActivation : public IActivation
{
public:
	PReLUActivation() {};
	virtual ~PReLUActivation() {};

	virtual MatrixType Forward(MatrixType In) const { return In < 0.0 ? 0.01 * In : /*Steepness * */ In; }
	virtual void Backward(MatrixType& In, MatrixType Out) const { In = In < 0.0 ? 0.01 : Steepness; };
	virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
	virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
	virtual MatrixType GetNormalizationLowerBound()  const { return NormalizationLowerBound; };
	virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	virtual MatrixType GetSteepness()  const { return Steepness; };
	virtual void SetSteepness(MatrixType value) { Steepness = value; };
	virtual EActivation GetActivationType() { return PReLU; }
private:
	MatrixType NormalizationUpperBound = 0.9;
	MatrixType NormalizationLowerBound = 0.1;
	MatrixType Steepness = 1.0;
};

class ELUActivation : public IActivation
{
public:
	ELUActivation() {};
	virtual ~ELUActivation() {};

	virtual MatrixType Forward(MatrixType In) const { return In < 0.0 ? 0.01 * exp(In) - 1 : In; }
	virtual void Backward(MatrixType& In, MatrixType Out) const { In = In < 0.0 ? Out + 0.01 : 1.0; };
	virtual MatrixType GetNormalizationUpperBound()  const { return NormalizationUpperBound; };
	virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
	virtual MatrixType GetNormalizationLowerBound()  const { return NormalizationLowerBound; };
	virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	virtual MatrixType GetSteepness() const { return Steepness; };
	virtual void SetSteepness(MatrixType value) { Steepness = value; };
	virtual EActivation GetActivationType() { return ELU; }
private:
	MatrixType NormalizationUpperBound = 0.9;
	MatrixType NormalizationLowerBound = 0.0;
	MatrixType Steepness = 1.0;
};

class SoftPlusActivation : public IActivation
{
public:
	SoftPlusActivation() {};
	virtual ~SoftPlusActivation() {};

	virtual MatrixType Forward(MatrixType In) const { return log(1.0 + exp(In)); }
	virtual void Backward(MatrixType& In, MatrixType Out) const { In = 1.0 / (1.0 + exp(-In)); };
	virtual MatrixType GetNormalizationUpperBound()  const { return NormalizationUpperBound; };
	virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
	virtual MatrixType GetNormalizationLowerBound()  const { return NormalizationLowerBound; };
	virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
	virtual MatrixType GetSteepness()  const { return Steepness; };
	virtual void SetSteepness(MatrixType value) { Steepness = value; };
	virtual EActivation GetActivationType() { return SoftPlus; }
private:
	MatrixType NormalizationUpperBound = 0.9;
	MatrixType NormalizationLowerBound = -0.1;
	MatrixType Steepness = 1.0;
};
