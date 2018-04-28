//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../NNTrainerLib/BatchBackpropagation.h"
#include "NeuralNetwork.h"

namespace NNTrainerLib
{
	public ref class BatchBackpropagation
	{
	public:
		BatchBackpropagation(NeuralNetwork ^neuralNetwork);
		~BatchBackpropagation();
		!BatchBackpropagation();
		virtual double Learn();
		unsigned long GetConnections();
	private:
		CBatchBackpropagation* NativBatchBackpropagation;
	};
}
