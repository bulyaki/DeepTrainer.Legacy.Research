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

	CNeuralNetworkParameters::CNeuralNetworkParameters()
		: ActivationFunctions(EActivationType::Sigmoid)
		, NeuronCountCollection(vector<uint>())
		, AlgorithmTypes(vector<EAlgorithmType>())
		, NormalizationUpperBound(0.9f)
		, NormalizationLowerBound(-0.9f)
		, InputData(nullptr)
	{
	}

	CNeuralNetworkParameters::CNeuralNetworkParameters(const string &filename, const vector<uint> &neuronCountCollection, const vector<EActivationType>& activationFunctions, const vector<EAlgorithmType>& algorithmTypes)
		: ActivationFunctions(activationFunctions)
		, NeuronCountCollection(neuronCountCollection)
		, AlgorithmTypes(algorithmTypes)
		, NormalizationUpperBound(0.9f)
		, NormalizationLowerBound(-0.9f)
	{
		StoreDatafile(filename);
	}

	CNeuralNetworkParameters::CNeuralNetworkParameters(const CMatrix& inputData, const vector<uint> &neuronCountCollection, const vector<EActivationType> &activationFunctions, const vector<EAlgorithmType>& algorithmTypes)
		: ActivationFunctions(activationFunctions)
		, NeuronCountCollection(neuronCountCollection)
		, AlgorithmTypes(algorithmTypes)
		, InputData(nullptr)
		, NormalizationUpperBound(0.9f)
		, NormalizationLowerBound(-0.9f)
	{
		SetInputData(inputData);
	}

	CNeuralNetworkParameters::CNeuralNetworkParameters(const CNeuralNetworkParameters& other)
		: ActivationFunctions(other.ActivationFunctions)
		, NeuronCountCollection(other.NeuronCountCollection)
		, AlgorithmTypes(other.AlgorithmTypes)
		, InputData(other.InputData)
		, NormalizationUpperBound(other.NormalizationUpperBound)
		, NormalizationLowerBound(other.NormalizationLowerBound)
	{
		NeuronCountCollection.resize(other.NeuronCountCollection.size());
		copy(cbegin(other.NeuronCountCollection), cend(other.NeuronCountCollection), begin(NeuronCountCollection));
	}

	CNeuralNetworkParameters::CNeuralNetworkParameters(CNeuralNetworkParameters&& other)
		: ActivationFunctions(move(other.ActivationFunctions))
		, NeuronCountCollection(move(other.NeuronCountCollection))
		, AlgorithmTypes(move(other.AlgorithmTypes))
		, InputData(move(other.InputData))
		, NormalizationUpperBound(move(other.NormalizationUpperBound))
		, NormalizationLowerBound(move(other.NormalizationLowerBound))
	{
	}

	CNeuralNetworkParameters::~CNeuralNetworkParameters()
	{
	}

	CNeuralNetworkParameters& CNeuralNetworkParameters::operator=(const CNeuralNetworkParameters& other)
	{
		if (this != &other)
		{
			NeuronCountCollection.resize(other.NeuronCountCollection.size());
			copy(cbegin(other.NeuronCountCollection), cend(other.NeuronCountCollection), begin(NeuronCountCollection));
			ActivationFunctions = other.ActivationFunctions;
			AlgorithmTypes = other.AlgorithmTypes;
			InputData = other.InputData;
			NormalizationUpperBound = other.NormalizationUpperBound;
			NormalizationLowerBound = other.NormalizationLowerBound;
		}
		return *this;
	} 

	CNeuralNetworkParameters& CNeuralNetworkParameters::operator=(CNeuralNetworkParameters&& other)
	{
		if (this != &other)
		{
			NeuronCountCollection = move(other.NeuronCountCollection);
			ActivationFunctions = move(other.ActivationFunctions);
			AlgorithmTypes = move(other.AlgorithmTypes);
			InputData = move(other.InputData);
			NormalizationUpperBound = move(other.NormalizationUpperBound);
			NormalizationLowerBound = move(other.NormalizationLowerBound);
		}
		return *this;
	}

	void CNeuralNetworkParameters::SetActivation(const vector<EActivationType>& activationFunctions)
	{
		ActivationFunctions = activationFunctions;
	}

	uint CNeuralNetworkParameters::GetInputCount()
	{
		return (NeuronCountCollection)[0];
	}

	uint CNeuralNetworkParameters::GetOutputCount()
	{
		return (NeuronCountCollection)[(NeuronCountCollection).size() - 1];
	}

	void CNeuralNetworkParameters::SetInputCount(const uint inputs)
	{
		(NeuronCountCollection)[0] = inputs;
	}

	void CNeuralNetworkParameters::SetOutputCount(const uint outputs)
	{
		(NeuronCountCollection)[(NeuronCountCollection).size() - 1] = outputs;
	}

	void  CNeuralNetworkParameters::SetLayers(const vector<uint> &layers)
	{
		try
		{
			NeuronCountCollection = vector<uint>(layers);
		}
		catch (const int e)
		{
			exit(e);
		}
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
		CMatrix tempData = data;
		InputData = make_shared<CMatrix>(data);
	}

	shared_ptr<CMatrix> CNeuralNetworkParameters::GetInputData()
	{
		return InputData;
	}
}