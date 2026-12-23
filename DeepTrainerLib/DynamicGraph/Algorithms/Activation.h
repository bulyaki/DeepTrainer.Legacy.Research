//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <cmath>

#include "../Interfaces/IActivation.h"

namespace DeepTrainer::DynamicGraph
{
	using namespace Interfaces;

	namespace Algorithms
	{
		using namespace placeholders;

		class LinearActivation : public IActivation
		{
		public:
			LinearActivation() {};
			virtual ~LinearActivation() {};

			virtual MatrixType Forward(MatrixType In) { return Steepness * In; }
			virtual void Backward(MatrixType& In, MatrixType Out) { In = Steepness; };
			virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
			virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
			virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
			virtual MatrixType GetSteepness() const { return Steepness; };
			virtual void SetSteepness(MatrixType value) { Steepness = value; };
			virtual EActivationType GetActivationType() { return Linear; }
		private:
			MatrixType NormalizationUpperBound = 0.0f;
			MatrixType NormalizationLowerBound = 0.0f;
			MatrixType Steepness = 1.0;
		};

		typedef LinearActivation InputActivation;

		class SigmoidActivation : public IActivation
		{
		public:
			SigmoidActivation() {};
			virtual ~SigmoidActivation() {};

			virtual MatrixType Forward(MatrixType In) { return 1.0f / (1.0f + exp(-(Steepness * In))); }
			virtual void Backward(MatrixType& In, MatrixType Out) { In = Steepness * Out * (1.0f - Out); };
			virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
			virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
			virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
			virtual MatrixType GetSteepness() const { return Steepness; };
			virtual void SetSteepness(MatrixType value) { Steepness = value; };
			virtual EActivationType GetActivationType() { return Sigmoid; }
		private:
			MatrixType NormalizationUpperBound = 0.9f;
			MatrixType NormalizationLowerBound = 0.1f;
			MatrixType Steepness = 1.0f;
		};

		class HyperbolicTangentActivation : public IActivation
		{
		public:
			HyperbolicTangentActivation() {};
			virtual ~HyperbolicTangentActivation() {};

			virtual MatrixType Forward(MatrixType In) { return tanh(0.5f * Steepness * In); }
			virtual void Backward(MatrixType& In, MatrixType Out) { In = 0.5f * Steepness * (1.0f - Out * Out); };
			virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
			virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
			virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
			virtual MatrixType GetSteepness() const { return Steepness; };
			virtual void SetSteepness(MatrixType value) { Steepness = value; };
			virtual EActivationType GetActivationType() { return HyperbolicTangent; }
		private:
			MatrixType NormalizationUpperBound = 0.9f;
			MatrixType NormalizationLowerBound = -0.9f;
			MatrixType Steepness = 1.0f;
		};

		class ArcusTangentActivation : public IActivation
		{
		public:
			ArcusTangentActivation() {};
			virtual ~ArcusTangentActivation() {};

			virtual MatrixType Forward(MatrixType In) { return atan(Steepness * In); }
			virtual void Backward(MatrixType& In, MatrixType Out) { In = Steepness / (Steepness * Steepness * In * In + 1.0f); };
			virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
			virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
			virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
			virtual MatrixType GetSteepness()const { return Steepness; };
			virtual void SetSteepness(MatrixType value) { Steepness = value; };
			virtual EActivationType GetActivationType() { return ArcusTangent; }
		private:
			MatrixType NormalizationUpperBound = 1.0f;
			MatrixType NormalizationLowerBound = -1.0f;
			MatrixType Steepness = 1.0f;
		};

		class ReLUActivation : public IActivation
		{
		public:
			ReLUActivation() {};
			virtual ~ReLUActivation() {};

			virtual MatrixType Forward(MatrixType In) { return In < 0.0f ? 0.0f : In; }
			virtual void Backward(MatrixType& In, MatrixType Out) { In = In < 0.0f ? 0.0f : 1.0f; };
			virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
			virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			virtual MatrixType GetNormalizationLowerBound() const { return NormalizationLowerBound; };
			virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
			virtual MatrixType GetSteepness() const { return Steepness; };
			virtual void SetSteepness(MatrixType value) { Steepness = value; };
			virtual EActivationType GetActivationType() { return ReLU; }
		private:
			MatrixType NormalizationUpperBound = 0.5f;
			MatrixType NormalizationLowerBound = -0.5f;
			MatrixType Steepness = 1.0f;
		};

		class PReLUActivation : public IActivation
		{
		public:
			PReLUActivation() {};
			virtual ~PReLUActivation() {};

			virtual MatrixType Forward(MatrixType In) { return In < 0.0f ? 0.01f * In : In; }
			virtual void Backward(MatrixType& In, MatrixType Out) { In = In < 0.0f ? 0.01f : 1.0f; };
			virtual MatrixType GetNormalizationUpperBound() const { return NormalizationUpperBound; };
			virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			virtual MatrixType GetNormalizationLowerBound()  const { return NormalizationLowerBound; };
			virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
			virtual MatrixType GetSteepness()  const { return Steepness; };
			virtual void SetSteepness(MatrixType value) { Steepness = value; };
			virtual EActivationType GetActivationType() { return PReLU; }
		private:
			MatrixType NormalizationUpperBound = 0.9f;
			MatrixType NormalizationLowerBound = 0.1f;
			MatrixType Steepness = 1.0f;
		};

		class ELUActivation : public IActivation
		{
		public:
			ELUActivation() {};
			virtual ~ELUActivation() {};

			virtual MatrixType Forward(MatrixType In) { return In < 0.0f ? 0.01f * std::expm1(In) : In; }
			virtual void Backward(MatrixType& In, MatrixType Out) { In = In < 0.0f ? Out + 0.01f : 1.0f; };
			virtual MatrixType GetNormalizationUpperBound()  const { return NormalizationUpperBound; };
			virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			virtual MatrixType GetNormalizationLowerBound()  const { return NormalizationLowerBound; };
			virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
			virtual MatrixType GetSteepness() const { return Steepness; };
			virtual void SetSteepness(MatrixType value) { Steepness = value; };
			virtual EActivationType GetActivationType() { return ELU; }
		private:
			MatrixType NormalizationUpperBound = 0.9f;
			MatrixType NormalizationLowerBound = 0.0f;
			MatrixType Steepness = 1.0f;
		};

		class SoftPlusActivation : public IActivation
		{
		public:
			SoftPlusActivation() {};
			virtual ~SoftPlusActivation() {};

			virtual MatrixType Forward(MatrixType In) { return (In > 0 ? In : 0) + std::log1p(std::exp(-std::abs(In))); }
			virtual void Backward(MatrixType& In, MatrixType Out) { In = 1.0f / (1.0f + exp(-In)); };
			virtual MatrixType GetNormalizationUpperBound()  const { return NormalizationUpperBound; };
			virtual void SetNormalizationUpperBound(MatrixType value) { NormalizationUpperBound = value; };
			virtual MatrixType GetNormalizationLowerBound()  const { return NormalizationLowerBound; };
			virtual void SetNormalizationLowerBound(MatrixType value) { NormalizationLowerBound = value; };
			virtual MatrixType GetSteepness()  const { return Steepness; };
			virtual void SetSteepness(MatrixType value) { Steepness = value; };
			virtual EActivationType GetActivationType() { return SoftPlus; }
		private:
			MatrixType NormalizationUpperBound = 0.9f;
			MatrixType NormalizationLowerBound = -0.1f;
			MatrixType Steepness = 1.0f;
		};
	}
}
