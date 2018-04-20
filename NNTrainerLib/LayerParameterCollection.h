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
	NNTRAINERLIB_API LayerParameterCollection(unsigned int firstIndexValue = 0);
	virtual NNTRAINERLIB_API shared_ptr<IMatrix> Share(unsigned int layerIndex);
	virtual NNTRAINERLIB_API IMatrix &operator[](unsigned int layerIndex);
	virtual NNTRAINERLIB_API const IMatrix& operator[](unsigned int layerIndex) const;
	virtual NNTRAINERLIB_API void AddLayerParameterVector(unsigned int currentLayerNeuronCount);
	virtual NNTRAINERLIB_API void AddLayerParameterVector(const IMatrix &matrix);
	virtual NNTRAINERLIB_API void AddLayerParameterMatrix(unsigned int currentLayerNeuronCount, unsigned int previousLayerNeuronCount);
	virtual NNTRAINERLIB_API void AddLayerParameterMatrix(unsigned int currentLayerNeuronCount);
	virtual NNTRAINERLIB_API void AddLayerParameterMatrix(const IMatrix &matrix);
	static NNTRAINERLIB_API LayerParameterCollection Create(unsigned int firstIndexValue = 0);

private:
	int LastLayerNeuronCount();
	shared_ptr<vector<shared_ptr<IMatrix>>> data;
	unsigned int FirstIndexValue;
};