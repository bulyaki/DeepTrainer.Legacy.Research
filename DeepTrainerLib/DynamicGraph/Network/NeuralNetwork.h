//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../Interfaces/IMatrix.h"
#include <atomic>
#include "NeuralNetworkParameters.h"

namespace DeepTrainer::DynamicGraph
{
	namespace Utils::Threading { class Locker; }

	using namespace Interfaces;
	using namespace Utils::Threading;

	namespace Network
	{
		namespace Layers { class LayerCollection; }

		using namespace std;
		using namespace Layers;

		struct TrainingOptions
		{
			optional<EAlgorithmType> algorithm;
			uint batchSize = 0;
			float rate = 0.003f, momentum = 0.6f, decay = 0;
			float increase = 1.2f, decrease = 0.5f, minimum = 1e-6f, maximum = 50;
			const atomic<bool>* cancelled = nullptr;
			unsigned long long* connections = nullptr;
		};

		class CNeuralNetwork
		{
		public:
			uint LayerCount = 0;
			unsigned long LearnIterations = 0;
			unsigned long Iteration = 0;
			long double MeanSquareError = 0;
			long double TestMeanSquareError = 0;
			double TestSetRatio = 0;
			unsigned long TestingFrequency = 1;
			uint InputCount = 0;
			uint OutputCount = 0;
			uint TrainingDataRowCount = 0;
			uint TrainingDataColumnCount = 0;

			shared_ptr<CNeuralNetworkParameters> Parameters;

			vector<uint> TestIndex;
			vector<uint> TrainIndex;

			shared_ptr<IMatrix> InBounds;
			shared_ptr<IMatrix> OutBounds;

			shared_ptr<IMatrix> Data;
			shared_ptr<IMatrix> InputData;
			shared_ptr<IMatrix> OutputData;
			shared_ptr<IMatrix> TargetData;
			shared_ptr<IMatrix> TestInputData;
			shared_ptr<IMatrix> TestOutputData;
			shared_ptr<IMatrix> TestTargetData;
			shared_ptr<IMatrix> NetworkInput;
			shared_ptr<IMatrix> NetworkTestInput;
			shared_ptr<IMatrix> Output;
			shared_ptr<IMatrix> Target;
			shared_ptr<IMatrix> TestOutput;
			shared_ptr<IMatrix> TestTarget;

			shared_ptr<LayerCollection> Layers;

			DEEPTRAINER_API explicit CNeuralNetwork(const CNeuralNetworkParameters &parameters);
			DEEPTRAINER_API CNeuralNetwork(const CNeuralNetwork &other);
			DEEPTRAINER_API CNeuralNetwork& operator=(const CNeuralNetwork& other);
			DEEPTRAINER_API virtual ~CNeuralNetwork();
			DEEPTRAINER_API void Initialize();
			DEEPTRAINER_API void Load(const string &filename);
			DEEPTRAINER_API void Save(const string &filename);
			DEEPTRAINER_API MatrixType Learn();

			DEEPTRAINER_API void ResizeHiddenLayer(uint index, uint width);
			DEEPTRAINER_API void InsertHiddenLayer(uint index, uint width, EActivationType activation, EAlgorithmType algorithm);
			DEEPTRAINER_API void RemoveHiddenLayer(uint index);
			DEEPTRAINER_API double TrainEpoch(const TrainingOptions& options);
			DEEPTRAINER_API void Test();
			DEEPTRAINER_API void Forward();
			DEEPTRAINER_API void Backward();
			DEEPTRAINER_API void Update(const TrainingOptions& options);
		private:
			enum class Edit { Insert, Remove, Resize };
			void ChangeLayer(Edit edit, uint index, uint width, EActivationType activation, EAlgorithmType algorithm);
			void BindLayers();
			unique_ptr<Locker> locker;
		};
	}
}
