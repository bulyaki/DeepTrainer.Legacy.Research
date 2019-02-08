//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../DeepTrainerLib/StaticGraph/ResilientPropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			public ref class ResilientPropagation : DisposableWrapper<CResilientPropagation>, IResilientPropagationAlgorithm
			{
			public:
				ResilientPropagation(NeuralNetwork ^neuralNetwork);
				virtual double Learn();
				virtual unsigned long long GetConnections();
				virtual property MatrixType UpdateIncrement { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType UpdateDecrement { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType UpdateMinimum { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType UpdateMaximum { MatrixType get(); void set(MatrixType value); };
				virtual NeuralNetwork^ GetNeuralNetwork();
			};
		}
	}
}
