//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "AlgorithmBase.h"
#include "../Interfaces/IResilientPropagation.h"

namespace DeepTrainer::DynamicGraph
{
	using namespace Interfaces;

	namespace Algorithms
	{
		class CResilientPropagationBase : virtual public CAlgorithmBase, public IResilientPropagation
		{
		public:
			NNTRAINERLIB_API explicit CResilientPropagationBase(const Network::CNeuralNetwork &neuralNetwork);
			NNTRAINERLIB_API virtual ~CResilientPropagationBase();
			NNTRAINERLIB_API CResilientPropagationBase(CResilientPropagationBase&& other);
			NNTRAINERLIB_API CResilientPropagationBase(const CResilientPropagationBase& other);
			NNTRAINERLIB_API CResilientPropagationBase& operator=(const CResilientPropagationBase& other);
			NNTRAINERLIB_API CResilientPropagationBase& operator=(CResilientPropagationBase&& other);

			NNTRAINERLIB_API virtual void SetUpdateIncrement(MatrixType);
			NNTRAINERLIB_API virtual void SetUpdateDecrement(MatrixType);
			NNTRAINERLIB_API virtual void SetUpdateMinimum(MatrixType);
			NNTRAINERLIB_API virtual void SetUpdateMaximum(MatrixType);
			NNTRAINERLIB_API virtual MatrixType GetUpdateIncrement();
			NNTRAINERLIB_API virtual MatrixType GetUpdateDecrement();
			NNTRAINERLIB_API virtual MatrixType GetUpdateMinimum();
			NNTRAINERLIB_API virtual MatrixType GetUpdateMaximum();
			NNTRAINERLIB_API virtual shared_ptr<Layer> LayerFactoryCreate(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount);
			NNTRAINERLIB_API virtual double Learn() = 0;
			NNTRAINERLIB_API virtual EAlgorithmType GetAlgorithmType() = 0;

		protected:
			void UpdateWeights();

			MatrixType UpdateIncrement;
			MatrixType UpdateDecrement;
			MatrixType UpdateMinimum;
			MatrixType UpdateMaximum;
		};
	}
}