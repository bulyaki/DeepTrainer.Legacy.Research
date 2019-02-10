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
			DEEPTRAINER_API explicit CResilientPropagationBase(const Network::CNeuralNetwork &neuralNetwork);
			DEEPTRAINER_API virtual ~CResilientPropagationBase();
			DEEPTRAINER_API CResilientPropagationBase(CResilientPropagationBase&& other);
			DEEPTRAINER_API CResilientPropagationBase(const CResilientPropagationBase& other);
			DEEPTRAINER_API CResilientPropagationBase& operator=(const CResilientPropagationBase& other);
			DEEPTRAINER_API CResilientPropagationBase& operator=(CResilientPropagationBase&& other);

			DEEPTRAINER_API virtual void SetUpdateIncrement(MatrixType);
			DEEPTRAINER_API virtual void SetUpdateDecrement(MatrixType);
			DEEPTRAINER_API virtual void SetUpdateMinimum(MatrixType);
			DEEPTRAINER_API virtual void SetUpdateMaximum(MatrixType);
			DEEPTRAINER_API virtual MatrixType GetUpdateIncrement();
			DEEPTRAINER_API virtual MatrixType GetUpdateDecrement();
			DEEPTRAINER_API virtual MatrixType GetUpdateMinimum();
			DEEPTRAINER_API virtual MatrixType GetUpdateMaximum();
			DEEPTRAINER_API virtual shared_ptr<Layer> LayerFactoryCreate(EActivationType activation, uint currentLayerNeuronCount, uint previousLayerNeuronCount);
			DEEPTRAINER_API virtual double Learn() = 0;
			DEEPTRAINER_API virtual EAlgorithmType GetAlgorithmType() = 0;
			DEEPTRAINER_API void UpdateWeights();

		protected:
			MatrixType UpdateIncrement;
			MatrixType UpdateDecrement;
			MatrixType UpdateMinimum;
			MatrixType UpdateMaximum;
		};
	}
}