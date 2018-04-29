//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../NNTrainerLib/BatchBackpropagation.h"
#include "Backpropagation.h"
#include "NeuralNetwork.h"

namespace NNTrainerLib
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
	private:
		CBatchBackpropagation* NativeBatchBackpropagation;
	};
}
