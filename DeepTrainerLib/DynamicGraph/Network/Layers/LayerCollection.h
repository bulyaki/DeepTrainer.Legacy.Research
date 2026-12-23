//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../../Interfaces/IActivation.h"
#include "../../Algorithms/Types.h"
#include "../../Algorithms/ActivationFactory.h"
#include "../../Algorithms/AlgorithmBase.h"
#include "Layer.h"
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include <vector>


namespace DeepTrainer::DynamicGraph
{
	using namespace Algorithms;

	namespace Network
	{
		namespace Layers
		{
			class LayerCollection
			{
			public:
				typedef vector<shared_ptr<Layer>>::iterator Iterator;
				typedef vector<shared_ptr<Layer>>::reverse_iterator ReverseIterator;
				DEEPTRAINER_API LayerCollection();
				DEEPTRAINER_API LayerCollection(const LayerCollection &other);
				DEEPTRAINER_API LayerCollection(LayerCollection &&other);
				DEEPTRAINER_API LayerCollection& operator=(const LayerCollection &other);
				DEEPTRAINER_API LayerCollection& operator=(LayerCollection &&other);
				DEEPTRAINER_API virtual shared_ptr<Layer> Share(uint layerIndex);
				DEEPTRAINER_API virtual Layer& operator[](uint layerIndex);
				DEEPTRAINER_API virtual const Layer& operator[](uint layerIndex) const;
				DEEPTRAINER_API virtual void AddLayer(const Layer& matrix);
				DEEPTRAINER_API virtual IActivation& GetActivation(uint layerIndex) const;
				static shared_ptr<LayerCollection> Create(const CNeuralNetwork& neuralNetwork, vector<EActivationType>& activationFunctions, vector<uint>& neuronCounts, vector<EAlgorithmType>& algorithms);
				DEEPTRAINER_API virtual Iterator last();
				DEEPTRAINER_API virtual Iterator begin();
				DEEPTRAINER_API virtual Iterator end();
				DEEPTRAINER_API virtual ReverseIterator rbegin();
				DEEPTRAINER_API virtual ReverseIterator rend();
			private:
				void Append(shared_ptr<Layer> layer);
				vector<shared_ptr<Layer>> layers;
			};

			template<class T>
			class ReverseAdapter
			{
			public:
				ReverseAdapter(T& container) : m_container(container) {}
				typename T::ReverseIterator begin() { return m_container.rbegin(); }
				typename T::ReverseIterator end() { return m_container.rend(); }

			private:
				T& m_container;
			};

			template<class T>
			ReverseAdapter<T> MakeReverse(T& container)
			{
				return ReverseAdapter<T>(container);
			}
		}
	}
}
