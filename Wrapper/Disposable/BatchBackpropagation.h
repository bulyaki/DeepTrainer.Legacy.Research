//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "DisposableWrapper.h"
#include "../../DeepTrainerLib/StaticGraph/BatchBackpropagation.h"
#include "Backpropagation.h"
#include "NeuralNetwork.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			public ref class BatchBackpropagation : public DisposableWrapper<CBatchBackpropagation>, public IBackpropagationAlgorithm
			{
			public:
				BatchBackpropagation(NeuralNetwork ^neuralNetwork);
				virtual double Learn() override;
				virtual unsigned long long GetConnections() override;
				virtual property MatrixType Momentum { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType LearnRate { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType L2Lambda { MatrixType get(); void set(MatrixType value); };
				property unsigned int BatchSize { unsigned int get(); void set(unsigned int value); };
				virtual NeuralNetwork^ GetNeuralNetwork() override;
			};
		}
	}
}
