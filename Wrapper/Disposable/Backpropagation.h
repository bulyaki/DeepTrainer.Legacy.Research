//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../DeepTrainerLib/StaticGraph/Backpropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			public ref class Backpropagation : DisposableWrapper<CBackpropagation>, IBackpropagationAlgorithm
			{
			public:
				Backpropagation(NeuralNetwork ^neuralNetwork);
				virtual double Learn();
				virtual unsigned long long GetConnections();
				virtual property MatrixType Momentum { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType LearnRate { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType L2Lambda { MatrixType get(); void set(MatrixType value); };
				virtual NeuralNetwork^ GetNeuralNetwork();
			};
		}
	}
}
