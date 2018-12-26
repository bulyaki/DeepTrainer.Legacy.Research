//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../DeepTrainerLib/Backpropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"
//#include "../Disposable/DisposableBackpropagation.h"

//namespace DeepTrainer { namespace Disposable { public ref class Placeholder {}; } }

//using namespace DeepTrainer::Disposable;

namespace DeepTrainer
{
	namespace Managed
	{
		public ref class Backpropagation : ManagedWrapper<CBackpropagation>, IBackpropagationAlgorithm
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

