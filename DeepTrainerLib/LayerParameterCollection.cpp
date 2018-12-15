//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <exception>
#include <stdexcept>
#include <iostream>
#include "NeuralNetwork.h"
#include "LayerParameterCollection.h"

namespace DeepTrainer
{
	LayerParameterCollection::LayerParameterCollection(const LayerParameterCollection &other)
		: FirstIndexValue(other.FirstIndexValue)
	{
		layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
		activationFunctions = make_shared<vector<shared_ptr<IActivation>>>(vector<shared_ptr<IActivation>>());
		for (uint i = 0; i < other.layerParameters->size(); ++i)
		{
			layerParameters->push_back(make_shared<CMatrix>(*(*other.layerParameters)[i]));
			activationFunctions->push_back(ActivationFactory::CreateOrRetrieve((*other.activationFunctions)[i]->GetActivationType()));
		}
	}

	LayerParameterCollection::LayerParameterCollection(LayerParameterCollection &&other)
		: FirstIndexValue(other.FirstIndexValue)
	{
		layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
		activationFunctions = make_shared<vector<shared_ptr<IActivation>>>(vector<shared_ptr<IActivation>>());
		for (uint i = 0; i < other.layerParameters->size(); ++i)
		{
			layerParameters->push_back(make_shared<CMatrix>(*(*other.layerParameters)[i]));
			activationFunctions->push_back(ActivationFactory::CreateOrRetrieve((*other.activationFunctions)[i]->GetActivationType()));
			(*other.layerParameters)[i] = nullptr;
			(*other.activationFunctions)[i] = nullptr;
		}
		other.layerParameters = nullptr;
		other.activationFunctions = nullptr;
	}

	LayerParameterCollection& LayerParameterCollection::operator=(const LayerParameterCollection &other)
	{
		if (this != &other)
		{
			FirstIndexValue = other.FirstIndexValue;
			layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
			activationFunctions = make_shared<vector<shared_ptr<IActivation>>>(vector<shared_ptr<IActivation>>());
			for (uint i = 0; i < other.layerParameters->size(); ++i)
			{
				layerParameters->push_back(make_shared<CMatrix>(*(*other.layerParameters)[i]));
				activationFunctions->push_back(ActivationFactory::CreateOrRetrieve((*other.activationFunctions)[i]->GetActivationType()));
			}
		}
		return *this;
	}

	LayerParameterCollection::LayerParameterCollection(uint firstIndexValue)
		: FirstIndexValue(firstIndexValue)
	{
		auto tempLayerParameters = new vector<shared_ptr<IMatrix>>();
		layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(*tempLayerParameters);
		auto tempActivationFunctions = new vector<shared_ptr<IActivation>>();
		activationFunctions = make_shared<vector<shared_ptr<IActivation>>>(*tempActivationFunctions);
	}

	LayerParameterCollection& LayerParameterCollection::operator=(LayerParameterCollection &&other)
	{
		if (this != &other)
		{
			FirstIndexValue = other.FirstIndexValue;
			layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
			activationFunctions = make_shared<vector<shared_ptr<IActivation>>>(vector<shared_ptr<IActivation>>());
			for (uint i = 0; i < other.layerParameters->size(); ++i)
			{
				layerParameters->push_back(make_shared<CMatrix>(*(*other.layerParameters)[i]));
				activationFunctions->push_back(ActivationFactory::CreateOrRetrieve((*other.activationFunctions)[i]->GetActivationType()));
				(*other.layerParameters)[i] = nullptr;
				(*other.activationFunctions)[i] = nullptr;
			}
			other.layerParameters = nullptr;
			other.activationFunctions = nullptr;
		}
		return *this;
	}

	IMatrix& LayerParameterCollection::operator[](uint layerIndex)
	{
		if (layerIndex < FirstIndexValue || layerIndex >(layerParameters->size() - 1 + FirstIndexValue))
		{
			throw invalid_argument("index out of range");
		}

		return *(*layerParameters)[layerIndex - FirstIndexValue];
	}

	const IMatrix& LayerParameterCollection::operator[](uint layerIndex) const
	{
		if (layerIndex < FirstIndexValue || layerIndex >(layerParameters->size() - 1 + FirstIndexValue))
		{
			throw invalid_argument("index out of range");
		}

		return *(*layerParameters)[layerIndex - FirstIndexValue];
	}

	void LayerParameterCollection::AddLayerParameterVector(uint currentLayerNeuronCount)
	{
		layerParameters->push_back(make_shared<CMatrix>(CMatrix(currentLayerNeuronCount, 1)));
	}

	void LayerParameterCollection::AddLayerParameterVector(const IMatrix &matrix)
	{
		layerParameters->push_back(make_shared<CMatrix>(CMatrix(matrix.GetRows(), 1)));
		*(*layerParameters)[layerParameters->size() - 1] = matrix;
	}

	void LayerParameterCollection::AddLayerParameterMatrix(uint currentLayerNeuronCount, uint previousLayerNeuronCount)
	{
		layerParameters->push_back(make_shared<CMatrix>(CMatrix(currentLayerNeuronCount, previousLayerNeuronCount)));
	}

	void LayerParameterCollection::AddLayerParameterMatrix(uint currentLayerNeuronCount)
	{
		layerParameters->push_back(make_shared<CMatrix>(CMatrix(currentLayerNeuronCount, LastLayerNeuronCount())));
	}

	void LayerParameterCollection::AddLayerParameterMatrix(const IMatrix &matrix)
	{
		layerParameters->push_back(make_shared<CMatrix>(CMatrix(matrix.GetRows(), matrix.GetColumns())));
		*(*layerParameters)[layerParameters->size() - 1] = matrix;
	}

	LayerParameterCollection LayerParameterCollection::Create(uint firstIndexValue)
	{
		return LayerParameterCollection(firstIndexValue);
	}

	void LayerParameterCollection::AddActivation(EActivation activation)
	{
		activationFunctions->push_back(ActivationFactory::CreateOrRetrieve(activation));
	}

	IActivation& LayerParameterCollection::GetActivation(uint layerIndex) const
	{
		if (layerIndex < FirstIndexValue || layerIndex >(activationFunctions->size() - 1 + FirstIndexValue))
		{
			throw invalid_argument("index out of range");
		}

		return *(*activationFunctions)[layerIndex - FirstIndexValue];
	}

	int LayerParameterCollection::LastLayerNeuronCount()
	{
		if (layerParameters->size() == 0) return 1;
		return ((*layerParameters)[layerParameters->size() - 1])->GetRows();
	}

	shared_ptr<IMatrix> LayerParameterCollection::Share(uint layerIndex)
	{
		if (layerIndex < FirstIndexValue || layerIndex >(layerParameters->size() - 1 + FirstIndexValue))
		{
			throw invalid_argument("index out of range");
		}
		return (*layerParameters)[layerIndex - FirstIndexValue];
	}
}
