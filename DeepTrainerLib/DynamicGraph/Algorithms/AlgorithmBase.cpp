//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "AlgorithmBase.h"
#include "../Utils/Locker.h"
#include "../Network/NeuralNetwork.h"
#include "../Network/Layers/LayerCollection.h"
#include <thread>
#include "../Interfaces/IBackpropagation.h"
#include "../Interfaces/IResilientPropagation.h"

namespace DeepTrainer::DynamicGraph::Algorithms
{

	CAlgorithmBase::CAlgorithmBase(const CNeuralNetwork &neuralNetwork)
		: NeuralNetwork(make_shared<CNeuralNetwork>(neuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(0.0)
		, Connections(0)
	{
	}

	CAlgorithmBase::~CAlgorithmBase()
	{
		PreviousLayer.reset();
		CurrentLayer.reset();
		NextLayer.reset();
	}

	CAlgorithmBase::CAlgorithmBase(CAlgorithmBase&& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(std::move(*other.NeuralNetwork)))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(std::move(other.TempMeanSquareError))
		, Connections(std::move(other.Connections))
	{
	}

	CAlgorithmBase::CAlgorithmBase(const CAlgorithmBase& other)
		: NeuralNetwork(make_shared<CNeuralNetwork>(*other.NeuralNetwork))
		, NN(*NeuralNetwork)
		, TempMeanSquareError(other.TempMeanSquareError)
		, Connections(other.Connections)
	{
	}

	CAlgorithmBase& CAlgorithmBase::operator=(const CAlgorithmBase& other)
	{
		if (this != &other)
		{
			NN = other.NN;
			TempMeanSquareError = other.TempMeanSquareError;
			Connections = other.Connections;
		}
		return *this;
	}

	CAlgorithmBase& CAlgorithmBase::operator=(CAlgorithmBase&& other)
	{
		if (this != &other)
		{
			NN = other.NN;
			TempMeanSquareError = std::move(other.TempMeanSquareError);
			Connections = std::move(other.Connections);
		}
		return *this;
	}

	void CAlgorithmBase::SetConnections(unsigned long long connections) { Connections = connections; }

	unsigned long long CAlgorithmBase::GetConnections() { return Connections; }

	long double CAlgorithmBase::GetTempMeanSquareError() { return TempMeanSquareError; }

	///////////////////////////////////////////////////////////////////////////////
	// Backpropagation
	//

	CMatrix CAlgorithmBase::ActivateForward(const IMatrix& inputs, IActivation& activation)
	{
		CMatrix values(inputs);
		for (uint i = 0; i < values.GetRows() * values.GetColumns(); ++i)
			values[i] = activation.Forward(values[i]);
		return values;
	}

	void CAlgorithmBase::ActivateBack(IMatrix& inputs, const IMatrix& outputs, IActivation& activation)
	{
		if (inputs.GetRows() != outputs.GetRows() || inputs.GetColumns() != outputs.GetColumns())
			throw invalid_argument("Activation shapes do not match");
		for (uint i = 0; i < inputs.GetRows() * inputs.GetColumns(); ++i)
			activation.Backward(inputs[i], outputs[i]);
	}

	void CAlgorithmBase::PropagateBack() { NN.Backward(); }
	void CAlgorithmBase::PropagateBack(CNeuralNetwork& nn) { nn.Backward(); }
	void CAlgorithmBase::PropagateForward() { NN.Forward(); }
	void CAlgorithmBase::PropagateForward(CNeuralNetwork& nn) { nn.Forward(); }
	void CAlgorithmBase::Test() { NN.Test(); }
	uint CAlgorithmBase::GetHardwareThreadCount() { return max(1u, thread::hardware_concurrency()); }
	const weak_ptr<CNeuralNetwork> CAlgorithmBase::GetNeuralNetwork() { return NeuralNetwork; }

	TrainingOptions CAlgorithmBase::Options()
	{
		TrainingOptions options;
		options.algorithm = GetAlgorithmType();
		if (auto bp = dynamic_cast<IBackpropagation*>(this))
		{
			options.rate = bp->GetLearnRate();
			options.momentum = bp->GetMomentum();
			options.decay = bp->GetL2Lambda();
		}
		if (auto rp = dynamic_cast<IResilientPropagation*>(this))
		{
			options.increase = rp->GetUpdateIncrement();
			options.decrease = rp->GetUpdateDecrement();
			options.minimum = rp->GetUpdateMinimum();
			options.maximum = rp->GetUpdateMaximum();
		}
		return options;
	}

	double CAlgorithmBase::RunEpoch(uint batchSize, const atomic<bool>* cancelled)
	{
		auto options = Options();
		options.batchSize = batchSize;
		options.cancelled = cancelled;
		options.connections = &Connections;
		const auto error = NN.TrainEpoch(options);
		TempMeanSquareError = error;
		return error;
	}
}
