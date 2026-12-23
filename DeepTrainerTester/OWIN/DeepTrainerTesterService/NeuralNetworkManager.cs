//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.Caching;
using System.Security.Principal;
using System.Security.Claims;
using DeepTrainer.Data;
using DeepTrainer.StaticGraph.Managed;
using DeepTrainerTesterService.Model;
using DeepTrainerTesterService.Models;

namespace DeepTrainerTesterService
{
    public sealed class NeuralNetworkManager
    {
        private readonly object gate = new object();
        private NeuralNetworkParameters parameters;
        private ITrainingAlgorithm algorithm;
        private NeuralNetworkSetupModel current;
        private uint iteration;

        private NeuralNetworkManager() { }

        public static NeuralNetworkManager ForUser(IPrincipal user)
        {
            var identity = user?.Identity as ClaimsIdentity;
            string id = identity?.FindFirst(ClaimTypes.NameIdentifier)?.Value;
            if (identity?.IsAuthenticated != true || string.IsNullOrWhiteSpace(id))
                throw new System.Web.Http.HttpResponseException(System.Net.HttpStatusCode.Unauthorized);

            string key = "training:" + id;
            var candidate = new NeuralNetworkManager();
            var policy = new CacheItemPolicy { SlidingExpiration = TimeSpan.FromHours(1) };
            return (NeuralNetworkManager)MemoryCache.Default.AddOrGetExisting(key, candidate, policy) ?? candidate;
        }

        public NeuralNetworkSetupModel CurrentModel
        {
            get { lock (gate) return current; }
        }

        public void Create(NeuralNetworkSetupModel model)
        {
            lock (gate) Configure(model, null);
        }

        private static bool Finite(float value) => !float.IsNaN(value) && !float.IsInfinity(value);

        private void Configure(NeuralNetworkSetupModel model, NeuralNetworkStateModel state)
        {
            if (model?.NeuronCounts == null || model.ActivationFunctions == null ||
                model.NeuronCounts.Count < 3 || model.NeuronCounts.Count != model.ActivationFunctions.Count ||
                model.NeuronCounts.Any(n => n == 0) ||
                model.ActivationFunctions.Any(a => !Enum.IsDefined(typeof(ActivationType), a)) ||
                !Enum.IsDefined(typeof(AlgorithmType), model.AlgorithmType))
                throw new ArgumentException("Invalid network topology or algorithm.");

            var sizes = model.NeuronCounts;
            ulong weights = 0;
            for (int i = 1; i < sizes.Count; ++i)
            {
                weights += (ulong)sizes[i - 1] * sizes[i];
                if (weights > 1000000) throw new ArgumentException("This service supports up to one million weights.");
            }

            using (var data = NumericCsv.Parse(model.csvData))
            {
                if ((ulong)sizes.First() + sizes.Last() != (ulong)data.Columns.Count)
                    throw new ArgumentException("Dataset columns do not match the inputs and outputs.");
                var next = new NeuralNetworkParameters(data, sizes, model.ActivationFunctions);
                if (state != null)
                {
                    if (!Finite(state.NormalizationLowerBound) || !Finite(state.NormalizationUpperBound) ||
                        state.NormalizationLowerBound >= state.NormalizationUpperBound)
                        throw new ArgumentException("Invalid normalization range.");
                    next.NormalizationLowerBound = state.NormalizationLowerBound;
                    next.NormalizationUpperBound = state.NormalizationUpperBound;
                }
                var network = new NeuralNetwork(next);
                if (state != null)
                {
                    for (int i = 0; i < state.Layers.Count; ++i)
                    {
                        var layer = state.Layers[i];
                        var matrix = new Matrix(sizes[i + 1], sizes[i]);
                        var bias = new Matrix(sizes[i + 1], 1);
                        for (int j = 0; j < layer.WeightMatrix.Count; ++j) matrix[(uint)j] = layer.WeightMatrix[j];
                        for (int j = 0; j < layer.BiasVector.Count; ++j) bias[(uint)j] = layer.BiasVector[j];
                        network.SetWeight((uint)i + 1, matrix);
                        network.SetBias((uint)i + 1, bias);
                    }
                }
                var trainer = AlgorithmFactory.Create(model.AlgorithmType, network);
                algorithm = trainer;
                parameters = next;
                current = model;
                iteration = state?.CurrentIteration ?? 0;
            }
        }

        public double[] Learn(int iterations)
        {
            if (iterations < 1 || iterations > 1000) throw new ArgumentOutOfRangeException(nameof(iterations));
            lock (gate)
            {
                if (algorithm == null) throw new InvalidOperationException("Set up a network first.");
                var errors = new double[iterations];
                for (int i = 0; i < iterations; ++i)
                {
                    errors[i] = algorithm.Learn();
                    iteration++;
                }
                return errors;
            }
        }

        public NeuralNetworkStateModel ExportState()
        {
            lock (gate)
            {
                if (algorithm == null) throw new InvalidOperationException("Set up a network first.");
                var network = algorithm.GetNeuralNetwork();
                var state = new NeuralNetworkStateModel
                {
                    InputCount = current.NeuronCounts.First(),
                    OutputCount = current.NeuronCounts.Last(),
                    AlgorithmType = current.AlgorithmType,
                    NormalizationLowerBound = parameters.NormalizationLowerBound,
                    NormalizationUpperBound = parameters.NormalizationUpperBound,
                    CurrentIteration = iteration,
                    Layers = new List<LayerStateModel>()
                };
                for (int i = 1; i < current.NeuronCounts.Count; ++i)
                {
                    var layer = new LayerStateModel
                    {
                        ActivationFunction = current.ActivationFunctions[i],
                        NumberOfNeurons = current.NeuronCounts[i],
                        WeightMatrix = new List<float>(),
                        BiasVector = new List<float>()
                    };
                    var matrix = network.GetWeight((uint)i);
                    var bias = network.GetBias((uint)i);
                    for (uint j = 0; j < matrix.Rows * matrix.Columns; ++j) layer.WeightMatrix.Add((float)matrix[j]);
                    for (uint j = 0; j < bias.Rows * bias.Columns; ++j) layer.BiasVector.Add((float)bias[j]);
                    state.Layers.Add(layer);
                }
                return state;
            }
        }

        public void ImportState(NeuralNetworkStateModel state)
        {
            lock (gate)
            {
                if (current == null) throw new InvalidOperationException("Set up the dataset first.");
                if (state?.Layers == null || state.Layers.Count < 2)
                    throw new ArgumentException("Missing network layers.");
                var setup = new NeuralNetworkSetupModel
                {
                    csvData = current.csvData,
                    AlgorithmType = state.AlgorithmType,
                    NeuronCounts = new List<uint> { state.InputCount },
                    ActivationFunctions = new List<ActivationType> { ActivationType.Linear }
                };
                foreach (var layer in state.Layers)
                {
                    if (layer?.WeightMatrix == null || layer.BiasVector == null ||
                        (ulong)layer.WeightMatrix.Count != (ulong)setup.NeuronCounts.Last() * layer.NumberOfNeurons ||
                        layer.BiasVector.Count != layer.NumberOfNeurons ||
                        !layer.WeightMatrix.All(Finite) || !layer.BiasVector.All(Finite))
                        throw new ArgumentException("Invalid layer dimensions or values.");
                    setup.NeuronCounts.Add(layer.NumberOfNeurons);
                    setup.ActivationFunctions.Add(layer.ActivationFunction);
                }
                if (setup.NeuronCounts.Last() != state.OutputCount)
                    throw new ArgumentException("Inconsistent output count.");
                Configure(setup, state);
            }
        }
    }
}
