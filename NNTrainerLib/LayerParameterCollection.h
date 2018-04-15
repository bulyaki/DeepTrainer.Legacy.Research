//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************
#pragma once

#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include <vector>
#include "CMatrix.h"

#ifdef NNTRAINERLIB_EXPORTS
#define NNTRAINERLIB_API __declspec(dllexport)
#else
#define NNTRAINERLIB_API __declspec(dllimport)
#endif

class LayerParameterCollection
{
public:
	NNTRAINERLIB_API LayerParameterCollection(const LayerParameterCollection &other);
	NNTRAINERLIB_API LayerParameterCollection(LayerParameterCollection &&other);
	NNTRAINERLIB_API LayerParameterCollection& operator=(const LayerParameterCollection &other);
	NNTRAINERLIB_API LayerParameterCollection& operator=(LayerParameterCollection &&other);
	NNTRAINERLIB_API LayerParameterCollection(int firstIndexValue = 0);
	virtual NNTRAINERLIB_API IMatrix &operator[](int layerIndex);
	virtual NNTRAINERLIB_API const IMatrix& operator[](int layerIndex) const;
	virtual NNTRAINERLIB_API void AddLayerParameterVector(int currentLayerNeuronCount);
	virtual NNTRAINERLIB_API void AddLayerParameterVector(const IMatrix &matrix);
	virtual NNTRAINERLIB_API void AddLayerParameterMatrix(int currentLayerNeuronCount, int previousLayerNeuronCount);
	virtual NNTRAINERLIB_API void AddLayerParameterMatrix(int currentLayerNeuronCount);
	virtual NNTRAINERLIB_API void AddLayerParameterMatrix(const IMatrix &matrix);
	static NNTRAINERLIB_API LayerParameterCollection Create(int firstIndexValue = 0);

private:
	int LastLayerNeuronCount();
	shared_ptr<vector<shared_ptr<IMatrix>>> data;
	const unsigned int FirstIndexValue;
};