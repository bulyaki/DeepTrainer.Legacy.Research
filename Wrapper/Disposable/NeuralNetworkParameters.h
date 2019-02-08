//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <string>
#include <msclr\marshal_cppstd.h>
#include "../../DeepTrainerLib/StaticGraph/NeuralNetworkParameters.h"
#include "../../DeepTrainerLib/StaticGraph/ActivationFactory.h"
#include "Matrix.h"
#include "DisposableWrapper.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			public enum class ActivationType
			{
				Linear = -3,
				Input = -2,
				Sigmoid = 0,
				HyperbolicTangent = 1,
				ArcusTangent = 2,
				ReLU = 3,
				PReLU = 4,
				ELU = 5,
				SoftPlus = 6
			};

			public ref class NeuralNetworkParameters : DisposableWrapper<CNeuralNetworkParameters>
			{
			public:

				NeuralNetworkParameters(System::String ^filename, System::Collections::Generic::List<unsigned int> ^layerCounts, System::Collections::Generic::List<ActivationType>^ activationFunctions);
				NeuralNetworkParameters(Matrix ^inputData, System::Collections::Generic::List<unsigned int> ^layerCounts, System::Collections::Generic::List<ActivationType>^ activationFunctions);
				NeuralNetworkParameters(System::Data::DataTable ^inputData, System::Collections::Generic::List<unsigned int> ^layerCounts, System::Collections::Generic::List<ActivationType>^ activationFunctions);
				void SetInputCount(const unsigned int inputs);
				void SetOutputCount(const unsigned int outputs);
				unsigned int GetLayerCount();
				unsigned int GetInputCount();
				unsigned int GetOutputCount();
				EActivation ConvertActivation(ActivationType activation);
				void SetActivation(System::Collections::Generic::List<ActivationType>^ activation);
				static unsigned int GetDataDimensionCount(System::String ^filename);
				shared_ptr<CNeuralNetworkParameters> GetNative();
				property MatrixType NormalizationLowerBound { MatrixType get(); void set(MatrixType); }
				property MatrixType NormalizationUpperBound { MatrixType get(); void set(MatrixType); }

			private:
				Matrix^ LoadDatafile(System::String ^filename);
				template <class T, class U>
				System::Boolean IsInstance(U);
				template <class T, class U>
				System::Nullable<T> AsInstance(U);
			};
		}
	}
}
