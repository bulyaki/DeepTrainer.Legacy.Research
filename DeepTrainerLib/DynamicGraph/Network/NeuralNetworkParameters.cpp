//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <fstream>
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <time.h>
#include <iterator>
#include "NeuralNetworkParameters.h"
#include "../Utils/FileUtility.h"

namespace DeepTrainer::DynamicGraph::Network
{
	using namespace Utils;

	CNeuralNetworkParameters::CNeuralNetworkParameters() = default;

	CNeuralNetworkParameters::CNeuralNetworkParameters(const string& filename,
		const vector<uint>& widths, const vector<EActivationType>& activations, const vector<EAlgorithmType>& algorithms)
		: NeuronCountCollection(widths), ActivationFunctions(activations), AlgorithmTypes(algorithms)
		, InputData(make_shared<CMatrix>(FileUtility::LoadDatafile(filename)))
	{}

	CNeuralNetworkParameters::CNeuralNetworkParameters(const CMatrix& input,
		const vector<uint>& widths, const vector<EActivationType>& activations, const vector<EAlgorithmType>& algorithms)
		: NeuronCountCollection(widths), ActivationFunctions(activations), AlgorithmTypes(algorithms)
		, InputData(make_shared<CMatrix>(input))
	{}

	CNeuralNetworkParameters::CNeuralNetworkParameters(const CNeuralNetworkParameters&) = default;
	CNeuralNetworkParameters::CNeuralNetworkParameters(CNeuralNetworkParameters&&) = default;
	CNeuralNetworkParameters::~CNeuralNetworkParameters() = default;
	CNeuralNetworkParameters& CNeuralNetworkParameters::operator=(const CNeuralNetworkParameters&) = default;
	CNeuralNetworkParameters& CNeuralNetworkParameters::operator=(CNeuralNetworkParameters&&) = default;

	void CNeuralNetworkParameters::SetActivation(const vector<EActivationType>& activationFunctions)
	{
		ActivationFunctions = activationFunctions;
	}

	uint CNeuralNetworkParameters::GetInputCount()
	{
		return NeuronCountCollection.at(0);
	}

	uint CNeuralNetworkParameters::GetOutputCount()
	{
		return NeuronCountCollection.at(NeuronCountCollection.size() - 1);
	}

	void CNeuralNetworkParameters::SetInputCount(const uint inputs)
	{
		NeuronCountCollection.at(0) = inputs;
	}

	void CNeuralNetworkParameters::SetOutputCount(const uint outputs)
	{
		NeuronCountCollection.at(NeuronCountCollection.size() - 1) = outputs;
	}

	void  CNeuralNetworkParameters::SetLayers(const vector<uint> &layers)
	{
		NeuronCountCollection = vector<uint>(layers);
	}

	bool CNeuralNetworkParameters::StoreDatafile(const string &filename)
	{
		bool ret = true;
		try
		{
			InputData = make_shared<CMatrix>(FileUtility::LoadDatafile(filename));
		}
		catch (const std::exception&)
		{
			ret = false;
		}
		return ret;
	}

	void CNeuralNetworkParameters::SetInputData(const CMatrix& data)
	{
		InputData = make_shared<CMatrix>(data);
	}

	shared_ptr<CMatrix> CNeuralNetworkParameters::GetInputData()
	{
		return InputData;
	}
}
