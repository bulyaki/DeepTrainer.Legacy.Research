//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../DeepTrainerLib/BatchBackpropagation.h"
#include "Backpropagation.h"
#include "NeuralNetwork.h"

namespace DeepTrainer
{
	public ref class BatchBackpropagation : public Backpropagation
	{
	public:
		BatchBackpropagation(NeuralNetwork ^neuralNetwork);
		~BatchBackpropagation();
		!BatchBackpropagation();
		virtual double Learn() override;
		virtual unsigned long long GetConnections() override;
		property unsigned int BatchSize { unsigned int get(); void set(unsigned int value); };
		virtual NeuralNetwork^ GetNeuralNetwork() override;
	private:
		CBatchBackpropagation* NativeBatchBackpropagation;
	};
}
