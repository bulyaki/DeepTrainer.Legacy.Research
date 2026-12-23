//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "NeuralNetwork.h"
#include "Layers/LayerCollection.h"
#include "../Utils/Locker.h"
#include "../../StaticGraph/Checkpoint.h"
#include <algorithm>
#include <cmath>
#include <future>
#include <sstream>
#include <thread>

namespace DeepTrainer::DynamicGraph::Network
{
	namespace Checkpoint = DeepTrainer::StaticGraph::Checkpoint;

	CNeuralNetwork::CNeuralNetwork(const CNeuralNetworkParameters& parameters)
		: Parameters(make_shared<CNeuralNetworkParameters>(parameters)), locker(make_unique<Locker>())
	{
		Layers = LayerCollection::Create(*this, Parameters->ActivationFunctions,
			Parameters->NeuronCountCollection, Parameters->AlgorithmTypes);
		BindLayers();
		Data = Parameters->GetInputData();
		if (Data) Initialize();
	}

	CNeuralNetwork::~CNeuralNetwork() = default;

	void CNeuralNetwork::BindLayers()
	{
		LayerCount = static_cast<uint>(Parameters->NeuronCountCollection.size());
		InputCount = Parameters->GetInputCount();
		OutputCount = Parameters->GetOutputCount();
		NetworkInput = (*Layers)[0].NeuronOutputs;
		Output = (*Layers)[LayerCount - 1].NeuronOutputs;
		if (!Target)
		{
			Target = make_shared<CMatrix>(OutputCount, 1);
			NetworkTestInput = make_shared<CMatrix>(InputCount, 1);
			TestTarget = make_shared<CMatrix>(OutputCount, 1);
			TestOutput = make_shared<CMatrix>(OutputCount, 1);
		}
	}

	CNeuralNetwork::CNeuralNetwork(const CNeuralNetwork& other) : locker(make_unique<Locker>())
	{
		*this = other;
	}

	CNeuralNetwork& CNeuralNetwork::operator=(const CNeuralNetwork& other)
	{
		if (this == &other) return *this;
		scoped_lock guard(locker->m, other.locker->m);
		Parameters = make_shared<CNeuralNetworkParameters>(*other.Parameters);
		Layers = make_shared<LayerCollection>(*other.Layers);
		LearnIterations = other.LearnIterations;
		Iteration = other.Iteration;
		MeanSquareError = other.MeanSquareError;
		TestMeanSquareError = other.TestMeanSquareError;
		TestSetRatio = other.TestSetRatio;
		TestingFrequency = other.TestingFrequency;
		TrainingDataRowCount = other.TrainingDataRowCount;
		TrainingDataColumnCount = other.TrainingDataColumnCount;
		TrainIndex = other.TrainIndex;
		TestIndex = other.TestIndex;
		auto copyMatrix = [](const shared_ptr<IMatrix>& value) {
			return value ? make_shared<CMatrix>(*value) : nullptr;
		};
		if (other.Data) Parameters->SetInputData(CMatrix(*other.Data));
		Data = Parameters->GetInputData();
		InBounds = copyMatrix(other.InBounds);
		OutBounds = copyMatrix(other.OutBounds);
		InputData = copyMatrix(other.InputData);
		TargetData = copyMatrix(other.TargetData);
		OutputData = copyMatrix(other.OutputData);
		TestInputData = copyMatrix(other.TestInputData);
		TestTargetData = copyMatrix(other.TestTargetData);
		TestOutputData = copyMatrix(other.TestOutputData);
		Target = copyMatrix(other.Target);
		NetworkTestInput = copyMatrix(other.NetworkTestInput);
		TestTarget = copyMatrix(other.TestTarget);
		TestOutput = copyMatrix(other.TestOutput);
		BindLayers();
		return *this;
	}

	void CNeuralNetwork::Initialize()
	{
		Lock guard(*locker);
		if (!Data || !Data->GetRows() || Data->GetColumns() != InputCount + OutputCount)
			throw invalid_argument("Dataset columns must match the network inputs and targets");
		if (!(TestSetRatio >= 0 && TestSetRatio < 1))
			throw invalid_argument("Test ratio must be in [0, 1)");
		TrainingDataRowCount = Data->GetRows();
		TrainingDataColumnCount = Data->GetColumns();
		TrainIndex.clear();
		TestIndex.clear();
		for (uint i = 0; i < TrainingDataRowCount; ++i)
			(floor((i + 1.0) * TestSetRatio) > floor(i * TestSetRatio) ? TestIndex : TrainIndex).push_back(i);

		const auto train = static_cast<uint>(TrainIndex.size());
		const auto test = static_cast<uint>(TestIndex.size());
		const auto low = Parameters->GetNormalizationLowerBound();
		const auto high = Parameters->GetNormalizationUpperBound();
		auto prepare = [&](uint first, uint count, shared_ptr<IMatrix>& training,
			shared_ptr<IMatrix>& testing, shared_ptr<IMatrix>& bounds) {
			training = make_shared<CMatrix>(count, train);
			testing = make_shared<CMatrix>(count, test);
			bounds = make_shared<CMatrix>(count, 2);
			for (uint r = 0; r < count; ++r)
				for (uint c = 0; c < train; ++c)
					training->Set(r, c, Data->Get(TrainIndex[c], first + r));
			training->NormalizeRows(low, high, *bounds);
			for (uint r = 0; r < count; ++r)
			{
				const double start = bounds->Get(r, 0);
				const double range = bounds->Get(r, 1) - start;
				for (uint c = 0; c < test; ++c)
				{
					const auto value = Data->Get(TestIndex[c], first + r);
					if (!isfinite(value)) throw invalid_argument("Test data must be finite");
					const auto fraction = range == 0 ? 0 : (value - start) / range;
					testing->Set(r, c, static_cast<float>(low + fraction * (high - low)));
				}
			}
		};
		prepare(0, InputCount, InputData, TestInputData, InBounds);
		prepare(InputCount, OutputCount, TargetData, TestTargetData, OutBounds);
		OutputData = make_shared<CMatrix>(OutputCount, train);
		TestOutputData = make_shared<CMatrix>(OutputCount, test);
	}

	void CNeuralNetwork::ResizeHiddenLayer(uint index, uint width)
	{
		ChangeLayer(Edit::Resize, index, width, Linear, Backpropagation);
	}

	void CNeuralNetwork::InsertHiddenLayer(uint index, uint width, EActivationType activation, EAlgorithmType algorithm)
	{
		ChangeLayer(Edit::Insert, index, width, activation, algorithm);
	}

	void CNeuralNetwork::RemoveHiddenLayer(uint index)
	{
		ChangeLayer(Edit::Remove, index, 0, Linear, Backpropagation);
	}

	void CNeuralNetwork::ChangeLayer(Edit edit, uint index, uint width, EActivationType activation, EAlgorithmType algorithm)
	{
		Lock guard(*locker);
		if (!index || index >= LayerCount || (edit != Edit::Insert && index == LayerCount - 1))
			throw out_of_range("Only hidden layers can be edited");
		auto parameters = make_shared<CNeuralNetworkParameters>(*Parameters);
		auto& widths = parameters->NeuronCountCollection;
		auto& activations = parameters->ActivationFunctions;
		auto& algorithms = parameters->AlgorithmTypes;
		if (edit == Edit::Insert)
		{
			widths.insert(widths.begin() + index, width);
			activations.insert(activations.begin() + index, activation);
			algorithms.insert(algorithms.begin() + index, algorithm);
		}
		else if (edit == Edit::Remove)
		{
			widths.erase(widths.begin() + index);
			activations.erase(activations.begin() + index);
			algorithms.erase(algorithms.begin() + index);
		}
		else
		{
			if (widths[index] == width) return;
			widths[index] = width;
		}

		auto replacement = LayerCollection::Create(*this, activations, widths, algorithms);
		for (uint i = 1; i < widths.size(); ++i)
		{
			auto& dest = (*replacement)[i];
			if (edit == Edit::Insert && i == index)
			{
				if (activation == Linear && width == widths[i-1])
				{
					*dest.Weight = 0.0f;
					for (uint j = 0; j < width; ++j) dest.Weight->Set(j, j, 1);
				}
				continue;
			}
			const uint old = i < index || edit == Edit::Resize ? i : edit == Edit::Insert ? i-1 : i+1;
			const auto& source = (*Layers)[old];
			const bool affected = i == index || (edit != Edit::Remove && i == index + 1);
			if (!affected)
			{
				auto previous = dest.Previous, next = dest.Next;
				dest = source;
				dest.Previous = previous;
				dest.Next = next;
				continue;
			}
			auto& original = Layers->GetActivation(old);
			auto& current = replacement->GetActivation(i);
			current.SetSteepness(original.GetSteepness());
			current.SetNormalizationLowerBound(original.GetNormalizationLowerBound());
			current.SetNormalizationUpperBound(original.GetNormalizationUpperBound());
			for (uint r = 0; r < min(dest.NeuronCount, source.NeuronCount); ++r)
			{
				(*dest.Bias)[r] = (*source.Bias)[r];
				for (uint c = 0; c < min(dest.PreviousLayerNeuronCount, source.PreviousLayerNeuronCount); ++c)
					dest.Weight->Set(r, c, source.Weight->Get(r, c));
				// Growing a hidden layer must preserve its current predictions.
				if (edit == Edit::Resize && i == index + 1)
					for (uint c = source.PreviousLayerNeuronCount; c < width; ++c)
						dest.Weight->Set(r, c, 0);
			}
		}
		Parameters = parameters;
		Layers = replacement;
		BindLayers();
	}

	// The static and dynamic representations share the same weight file format.
	struct CheckpointView
	{
		uint LayerCount;
		vector<reference_wrapper<CMatrix>> weights, biases;
		struct Matrices
		{
			vector<reference_wrapper<CMatrix>>& values;
			CMatrix& operator[](uint i) const { return values.at(i); }
		} Weight{weights}, Bias{biases};

		explicit CheckpointView(CNeuralNetwork& network) : LayerCount(network.LayerCount)
		{
			for (auto& layer : *network.Layers)
			{
				weights.push_back(*layer->Weight);
				biases.push_back(*layer->Bias);
			}
		}
	};

	void CNeuralNetwork::Save(const string& filename)
	{
		ostringstream bytes;
		{
			Lock guard(*locker);
			Checkpoint::write(bytes, CheckpointView(*this));
		}
		ofstream output(filename, ios::binary);
		output << bytes.str();
		output.close();
		if (!output) throw runtime_error("Could not save checkpoint");
	}

	void CNeuralNetwork::Load(const string& filename)
	{
		ifstream input(filename, ios::binary);
		if (!input) throw runtime_error("Could not open checkpoint");
		Lock guard(*locker);
		CheckpointView view(*this);
		Checkpoint::read(input, view);
		for (auto& layer : *Layers)
		{
			*layer->PreviousWeightGradient = 0.0f;
			*layer->PreviousBiasGradient = 0.0f;
			*layer->PreviousWeightUpdate = 0.0f;
			*layer->PreviousBiasUpdate = 0.0f;
		}
	}

	namespace
	{
		void forward(LayerCollection& layers, uint count)
		{
			for (uint i = 1; i < count; ++i)
			{
				auto& layer = layers[i];
				auto& previous = *layers[i-1].NeuronOutputs;
				auto& activation = layers.GetActivation(i);
				for (uint r = 0; r < layer.NeuronCount; ++r)
				{
					float sum = (*layer.Bias)[r];
					for (uint c = 0; c < layer.PreviousLayerNeuronCount; ++c)
						sum += layer.Weight->Get(r, c) * previous[c];
					(*layer.NeuronInputs)[r] = sum;
					(*layer.NeuronOutputs)[r] = activation.Forward(sum);
				}
			}
		}

		void backward(LayerCollection& layers, uint count, const IMatrix& targets, uint column)
		{
			for (uint i = count - 1; i > 0; --i)
			{
				auto& layer = layers[i];
				auto& activation = layers.GetActivation(i);
				for (uint r = 0; r < layer.NeuronCount; ++r)
				{
					const float output = (*layer.NeuronOutputs)[r];
					float residual = 0;
					if (i == count - 1) residual = targets.Get(r, column) - output;
					else
					{
						auto& next = layers[i+1];
						for (uint k = 0; k < next.NeuronCount; ++k)
							residual += next.Weight->Get(k, r) * (*next.Error)[k];
					}
					float slope = (*layer.NeuronInputs)[r];
					activation.Backward(slope, output);
					const float delta = residual * slope;
					(*layer.Error)[r] = delta;
					(*layer.BiasGradient)[r] += delta;
					for (uint c = 0; c < layer.PreviousLayerNeuronCount; ++c)
						(*layer.WeightGradient)[r * layer.PreviousLayerNeuronCount + c] +=
							delta * (*layers[i-1].NeuronOutputs)[c];
				}
			}
		}

		void update(Layer& layer, EAlgorithmType algorithm, const TrainingOptions& options, uint samples)
		{
			auto apply = [&](CMatrix& values, CMatrix& gradients, CMatrix& previous,
				CMatrix& updates, CMatrix& history, float decay) {
				for (uint j = 0; j < values.GetRows() * values.GetColumns(); ++j)
				{
					float gradient = gradients[j] / static_cast<float>(samples);
					float step;
					if (algorithm >= ResilientPropagation)
					{
						const float product = gradient * previous[j];
						float size = history[j] > 0 ? history[j] : 0.1f;
						if (product > 0) size *= options.increase;
						if (product < 0)
						{
							size *= options.decrease;
							gradient = 0;
						}
						history[j] = clamp(size, options.minimum, options.maximum);
						step = gradient == 0 ? 0 : copysign(history[j], gradient);
					}
					else
					{
						step = options.rate * (gradient - decay * values[j]) + options.momentum * history[j];
						history[j] = step;
					}
					updates[j] = step;
					previous[j] = gradient;
					values[j] += step;
					gradients[j] = 0;
				}
			};
			apply(*layer.Weight, *layer.WeightGradient, *layer.PreviousWeightGradient,
				*layer.WeightUpdate, *layer.PreviousWeightUpdate, options.decay);
			apply(*layer.Bias, *layer.BiasGradient, *layer.PreviousBiasGradient,
				*layer.BiasUpdate, *layer.PreviousBiasUpdate, 0);
		}

		void sample(LayerCollection& layers, uint count, const IMatrix& inputs, uint column)
		{
			for (uint i = 0; i < inputs.GetRows(); ++i)
				(*layers[0].NeuronOutputs)[i] = inputs.Get(i, column);
			forward(layers, count);
		}

		double evaluate(LayerCollection& layers, uint count, const IMatrix& inputs,
			const IMatrix& targets, IMatrix& outputs)
		{
			double sum = 0;
			if (!inputs.GetColumns()) return 0;
			for (uint c = 0; c < inputs.GetColumns(); ++c)
			{
				sample(layers, count, inputs, c);
				for (uint r = 0; r < outputs.GetRows(); ++r)
				{
					const auto value = (*layers[count-1].NeuronOutputs)[r];
					outputs.Set(r, c, value);
					const double error = value - targets.Get(r, c);
					sum += error * error;
				}
			}
			return sum / outputs.GetRows() / outputs.GetColumns();
		}
	}

	void CNeuralNetwork::Forward()
	{
		Lock guard(*locker);
		forward(*Layers, LayerCount);
	}

	void CNeuralNetwork::Backward()
	{
		Lock guard(*locker);
		backward(*Layers, LayerCount, *Target, 0);
	}

	void CNeuralNetwork::Update(const TrainingOptions& options)
	{
		Lock guard(*locker);
		if (!(options.minimum > 0 && options.maximum >= options.minimum))
			throw invalid_argument("Invalid resilient step limits");
		for (uint i = 1; i < LayerCount; ++i)
			update((*Layers)[i], options.algorithm.value_or(Parameters->AlgorithmTypes[i]), options, 1);
	}

	void CNeuralNetwork::Test()
	{
		Lock guard(*locker);
		if (!TestInputData || !TestInputData->GetColumns()) throw logic_error("No test samples");
		LayerCollection testing(*Layers);
		TestMeanSquareError = evaluate(testing, LayerCount, *TestInputData, *TestTargetData, *TestOutputData);
		*NetworkTestInput = *testing[0].NeuronOutputs;
		*TestOutput = *testing[LayerCount-1].NeuronOutputs;
		for (uint i = 0; i < OutputCount; ++i)
			(*TestTarget)[i] = TestTargetData->Get(i, TestTargetData->GetColumns() - 1);
	}

	MatrixType CNeuralNetwork::Learn()
	{
		return static_cast<MatrixType>(TrainEpoch({}));
	}

	double CNeuralNetwork::TrainEpoch(const TrainingOptions& options)
	{
		Lock guard(*locker);
		if (!InputData || !InputData->GetColumns()) throw logic_error("No training samples");
		if (!(options.minimum > 0 && options.maximum >= options.minimum))
			throw invalid_argument("Invalid resilient step limits");
		const uint rows = InputData->GetColumns();
		const uint batch = options.batchSize ? options.batchSize : rows;
		auto algorithm = [&](uint i) { return options.algorithm.value_or(Parameters->AlgorithmTypes[i]); };
		bool parallel = false, online = false;
		for (uint i = 1; i < LayerCount; ++i)
		{
			const auto type = algorithm(i);
			parallel |= type == DistributedBatchBackpropagation || type == DistributedResilientPropagation;
			online |= type == Backpropagation;
			*(*Layers)[i].WeightGradient = 0.0f;
			*(*Layers)[i].BiasGradient = 0.0f;
		}
		if (parallel && online) throw invalid_argument("Parallel batches cannot include online layers");
		auto stopped = [&] { return options.cancelled && options.cancelled->load(); };
		auto accumulateRange = [&](LayerCollection& layers, uint first, uint last) {
			for (uint c = first; c < last && !stopped(); ++c)
			{
				sample(layers, LayerCount, *InputData, c);
				backward(layers, LayerCount, *TargetData, c);
				if (online)
					for (uint i = 1; i < LayerCount; ++i)
						if (algorithm(i) == Backpropagation) update(layers[i], algorithm(i), options, 1);
			}
		};

		for (uint first = 0; first < rows;)
		{
			const uint size = min(batch, rows - first);
			const uint workers = parallel ? min(size, max(1u, thread::hardware_concurrency())) : 1;
			if (workers == 1) accumulateRange(*Layers, first, first + size);
			else
			{
				// Workers own their activations and gradients. Reduce in partition order.
				vector<future<LayerCollection>> tasks;
				for (uint w = 0; w < workers; ++w)
				{
					auto boundary = [&](uint k) { return first + k * (size / workers) + min(k, size % workers); };
					tasks.emplace_back(async(launch::async, [&, start = boundary(w), end = boundary(w+1)] {
						LayerCollection local(*Layers);
						accumulateRange(local, start, end);
						return local;
					}));
				}
				vector<LayerCollection> results;
				for (auto& task : tasks) results.push_back(task.get());
				for (auto& local : results)
					for (uint i = 1; i < LayerCount; ++i)
					{
						auto& layer = (*Layers)[i];
						for (uint j = 0; j < layer.NeuronCount; ++j)
							(*layer.BiasGradient)[j] += (*local[i].BiasGradient)[j];
						for (uint j = 0; j < layer.NeuronCount * layer.PreviousLayerNeuronCount; ++j)
							(*layer.WeightGradient)[j] += (*local[i].WeightGradient)[j];
					}
			}
			if (stopped()) return static_cast<double>(MeanSquareError);
			for (uint i = 1; i < LayerCount; ++i)
				if (algorithm(i) != Backpropagation) update((*Layers)[i], algorithm(i), options, size);
			first += size;
		}
		if (options.connections)
			for (uint i = 1; i < LayerCount; ++i)
			{
				const auto& layer = (*Layers)[i];
				*options.connections += static_cast<unsigned long long>(rows) *
					layer.NeuronCount * layer.PreviousLayerNeuronCount;
			}
		++Iteration;
		if (TestingFrequency && Iteration % TestingFrequency == 0 && !TestIndex.empty())
			TestMeanSquareError = evaluate(*Layers, LayerCount, *TestInputData, *TestTargetData, *TestOutputData);
		MeanSquareError = evaluate(*Layers, LayerCount, *InputData, *TargetData, *OutputData);
		for (uint i = 0; i < OutputCount; ++i) (*Target)[i] = TargetData->Get(i, rows-1);
		return static_cast<double>(MeanSquareError);
	}
}
