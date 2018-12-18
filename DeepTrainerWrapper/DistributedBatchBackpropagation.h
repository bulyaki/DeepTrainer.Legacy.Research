//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../DeepTrainerLib/DistributedBatchBackpropagation.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"

namespace DeepTrainer
{
	public ref class DistributedBatchBackpropagation : ITrainingAlgorithm
	{
	public:
		DistributedBatchBackpropagation(NeuralNetwork ^neuralNetwork);
		~DistributedBatchBackpropagation();
		!DistributedBatchBackpropagation();
		virtual double Learn();
		virtual unsigned long long GetConnections();
		property double Momentum { double get(); void set(double value); };
		property double LearnRate{ double get(); void set(double value); };
		uint GetHardwareThreadCount();
		virtual NeuralNetwork^ GetNeuralNetwork();
	private:
		CDistributedBatchBackpropagation* NativeBackpropagation;
	};
}
