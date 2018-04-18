//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once
#include <string>
#include <msclr\marshal_cppstd.h>
#include "Matrix.h"
#include "../NNTrainerLib/CNeuralNetwork.h"

using namespace System;
using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;

namespace NNTrainerLib
{
	public ref class NeuralNetwork
	{
	private:
		CNeuralNetwork *NativeNeuralNetwork;
	public:

		NeuralNetwork(List<unsigned int> ^parameters);
		!NeuralNetwork();
		~NeuralNetwork();
		void Initialize(Matrix ^loadedData);
		void Learn(void);
		void Test(void);
		void PropagateForward(void);
		void Save(String ^filename);
		void Load(String ^filename);
		double GetError();
		shared_ptr<CNeuralNetwork> GetNative();
	};
}
