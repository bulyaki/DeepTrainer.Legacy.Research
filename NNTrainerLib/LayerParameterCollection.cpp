//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <exception>
#include <stdexcept>
#include <iostream>
#include "NeuralNetwork.h"
#include "LayerParameterCollection.h"

#pragma hdrstop

LayerParameterCollection::LayerParameterCollection(const LayerParameterCollection &other)
	: FirstIndexValue(other.FirstIndexValue)
{
	layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
	for (uint i = 0; i < other.layerParameters->size(); ++i)
	{
		layerParameters->push_back(make_shared<CMatrix>(*(*other.layerParameters)[i]));
}	
}

LayerParameterCollection::LayerParameterCollection(LayerParameterCollection &&other)
	: FirstIndexValue(other.FirstIndexValue)
{
	layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
	for (uint i = 0; i < other.layerParameters->size(); ++i)
	{
		layerParameters->push_back(make_shared<CMatrix>(*(*other.layerParameters)[i]));
		(*other.layerParameters)[i] = nullptr;
	}
	other.layerParameters = nullptr;
}

LayerParameterCollection& LayerParameterCollection::operator=(const LayerParameterCollection &other)
{
	if (this != &other)
	{
		FirstIndexValue = other.FirstIndexValue;
		layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
		for (uint i = 0; i < other.layerParameters->size(); ++i)
		{
			layerParameters->push_back(make_shared<CMatrix>(*(*other.layerParameters)[i]));
		}
	}
	return *this;
}

LayerParameterCollection& LayerParameterCollection::operator=(LayerParameterCollection &&other)
{
	if (this != &other)
	{
		FirstIndexValue = other.FirstIndexValue;
		layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
		for (uint i = 0; i < other.layerParameters->size(); ++i)
		{
			layerParameters->push_back(make_shared<CMatrix>(*(*other.layerParameters)[i]));
			(*other.layerParameters)[i] = nullptr;
		}
		other.layerParameters = nullptr;
	}
	return *this;
}

LayerParameterCollection::LayerParameterCollection(uint firstIndexValue)
	: FirstIndexValue(firstIndexValue)
{
	auto tempData = new vector<shared_ptr<IMatrix>>();
	layerParameters = make_shared<vector<shared_ptr<IMatrix>>>(*tempData);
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