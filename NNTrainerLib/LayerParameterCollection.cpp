//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include <exception>
#include <stdexcept>
#include <iostream>
#include "CNeuralNetwork.h"
#include "LayerParameterCollection.h"

#pragma hdrstop

LayerParameterCollection::LayerParameterCollection(const LayerParameterCollection &other)
	: FirstIndexValue(other.FirstIndexValue)
{
	data = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
	for (unsigned int i = FirstIndexValue; i < other.data->size() + FirstIndexValue; ++i)
	{
		data->push_back(make_shared<CMatrix>(*(*other.data)[i]));
}	
}

LayerParameterCollection::LayerParameterCollection(LayerParameterCollection &&other)
	: FirstIndexValue(other.FirstIndexValue)
{
	data = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
	for (unsigned i = FirstIndexValue; i < other.data->size() + FirstIndexValue; ++i)
	{
		data->push_back(make_shared<CMatrix>(*(*other.data)[i]));
		(*other.data)[i] = nullptr;
	}
	other.data = nullptr;
}

LayerParameterCollection& LayerParameterCollection::operator=(const LayerParameterCollection &other)
{
	if (this != &other)
	{
		FirstIndexValue = other.FirstIndexValue;
		data = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
		for (unsigned i = FirstIndexValue; i < other.data->size() + FirstIndexValue; ++i)
		{
			data->push_back(make_shared<CMatrix>(*(*other.data)[i]));
		}
	}
	return *this;
}

LayerParameterCollection& LayerParameterCollection::operator=(LayerParameterCollection &&other)
{
	if (this != &other)
	{
		FirstIndexValue = other.FirstIndexValue;
		data = make_shared<vector<shared_ptr<IMatrix>>>(vector<shared_ptr<IMatrix>>());
		for (unsigned int i = FirstIndexValue; i < other.data->size() + FirstIndexValue; ++i)
		{
			data->push_back(make_shared<CMatrix>(*(*other.data)[i]));
			(*other.data)[i] = nullptr;
		}
		other.data = nullptr;
	}
	return *this;
}

LayerParameterCollection::LayerParameterCollection(unsigned int firstIndexValue)
	: FirstIndexValue(firstIndexValue)
{
	auto tempData = new vector<shared_ptr<IMatrix>>();
	data = make_shared<vector<shared_ptr<IMatrix>>>(*tempData);
}

IMatrix& LayerParameterCollection::operator[](unsigned int layerIndex)
{
	if (layerIndex < FirstIndexValue || layerIndex >(data->size() - 1 + FirstIndexValue))
	{
		throw invalid_argument("index out of range");
	}

	return *(*data)[layerIndex - FirstIndexValue];
}

const IMatrix& LayerParameterCollection::operator[](unsigned int layerIndex) const
{
	if (layerIndex < FirstIndexValue || layerIndex >(data->size() - 1 + FirstIndexValue))
	{
		throw invalid_argument("index out of range");
	}

	return *(*data)[layerIndex - FirstIndexValue];
}

void LayerParameterCollection::AddLayerParameterVector(unsigned int currentLayerNeuronCount)
{
	data->push_back(make_shared<CMatrix>(CMatrix(currentLayerNeuronCount, 1)));
}

void LayerParameterCollection::AddLayerParameterVector(const IMatrix &matrix)
{
	data->push_back(make_shared<CMatrix>(CMatrix(matrix.GetRows(), 1)));
	*(*data)[data->size() - 1] = matrix;
}

void LayerParameterCollection::AddLayerParameterMatrix(unsigned int currentLayerNeuronCount, unsigned int previousLayerNeuronCount)
{
	data->push_back(make_shared<CMatrix>(CMatrix(currentLayerNeuronCount, previousLayerNeuronCount)));
}

void LayerParameterCollection::AddLayerParameterMatrix(unsigned int currentLayerNeuronCount)
{
	data->push_back(make_shared<CMatrix>(CMatrix(currentLayerNeuronCount, LastLayerNeuronCount())));
}

void LayerParameterCollection::AddLayerParameterMatrix(const IMatrix &matrix)
{
	data->push_back(make_shared<CMatrix>(CMatrix(matrix.GetRows(), matrix.GetColumns())));
	*(*data)[data->size() - 1] = matrix;
}

LayerParameterCollection LayerParameterCollection::Create(unsigned int firstIndexValue)
{
	return LayerParameterCollection(firstIndexValue);
}

int LayerParameterCollection::LastLayerNeuronCount()
{
	if (data->size() == 0) return 1;
	return ((*data)[data->size() - 1])->GetRows();
}

shared_ptr<IMatrix> LayerParameterCollection::Share(unsigned int layerIndex)
{
	if (layerIndex < FirstIndexValue || layerIndex >(data->size() - 1 + FirstIndexValue))
	{
		throw invalid_argument("index out of range");
	}
	return (*data)[layerIndex - FirstIndexValue];
}