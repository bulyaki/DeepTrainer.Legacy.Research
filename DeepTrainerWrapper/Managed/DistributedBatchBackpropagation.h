//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../DeepTrainerLib/DistributedBatchBackpropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"
#include "ManagedWrapper.h"

namespace DeepTrainer
{
	namespace Managed
	{
		public ref class DistributedBatchBackpropagation : ManagedWrapper<CDistributedBatchBackpropagation>, IBackpropagationAlgorithm
		{
		public:
			DistributedBatchBackpropagation(NeuralNetwork ^neuralNetwork);
			//!DistributedBatchBackpropagation();
			virtual double Learn();
			virtual void Stop() { GetInstance()->Stop(); };
			virtual unsigned long long GetConnections();
			virtual property MatrixType Momentum { MatrixType get(); void set(MatrixType value); };
			virtual property MatrixType LearnRate { MatrixType get(); void set(MatrixType value); };
			virtual property MatrixType L2Lambda { MatrixType get(); void set(MatrixType value); };
			uint GetHardwareThreadCount();
			virtual NeuralNetwork^ GetNeuralNetwork();
		};
	}
}
