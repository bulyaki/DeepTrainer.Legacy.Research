//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			public interface class ITrainingAlgorithm : System::IDisposable
			{
				virtual double Learn();
				virtual unsigned long long GetConnections();
				virtual NeuralNetwork^ GetNeuralNetwork();
			};

			public interface class IBackpropagationAlgorithm : ITrainingAlgorithm
			{
				virtual property MatrixType LearnRate { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType Momentum { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType L2Lambda { MatrixType get(); void set(MatrixType value); };
			};

			public interface class IResilientPropagationAlgorithm : ITrainingAlgorithm
			{
				virtual property MatrixType UpdateIncrement { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType UpdateDecrement { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType UpdateMinimum { MatrixType get(); void set(MatrixType value); };
				virtual property MatrixType UpdateMaximum { MatrixType get(); void set(MatrixType value); };
			};
		}
	}
}
