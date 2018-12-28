using System;
using System.Collections.Generic;
using System.Data;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using DeepTrainer.Managed;

namespace DeepTrainerTester.Model
{
    public enum AlgorithmType : byte
    {
        Backpropagation,
        BatchBackpropagation,
        DistributedBatchBackpropagation,
        ResilientPropagation,
        DistributedResilientPropagation
    }

    public class NeuralNetworkModel
    {
        public NeuralNetworkParameters NeuralNetworkParameters { get; set; }
        public NeuralNetwork NeuralNetwork { get; set; }
        public ITrainingAlgorithm Algorithm { get; set; }

        public AlgorithmType AlgorithmType;
        public string SelectedFilename { get; set; }
        public string Data { get; set; }
        public uint SelectedAlgorithm { get; set; }
        public uint DataInputs { get; set; }
        public uint DataOutputs { get; set; }
        public uint DataColumns { get; set; }
        public uint HardwareThreadCount { get; set; }
        public List<uint> NeuronCounts { get; set; }
        public List<ActivationType> ActivationFunctions { get; set; }
        public uint NumberOfIterations { get; set; }
        public float NormalizationLowerBound { get; set; }
        public float NormalizationUpperBound { get; set; }
        public float LearnRate { get; set; }
        public float Momentum { get; set; }
        public float L2Lambda { get; set; }
        public float UpdateIncrement { get; set; }
        public float UpdateDecrement { get; set; }
        public float UpdateMinimum { get; set; }
        public float UpdateMaximum { get; set; }

        public bool AutoGenerateViews { get; set; }
        public bool AutoGenerate3DParameterViews { get; set; }

        public NeuralNetworkModel()
        {
            SelectedFilename = string.Empty;
            Data = string.Empty;
            SelectedAlgorithm = 4;
            DataInputs = 1;
            DataOutputs = 1;
            DataColumns = 2;
            HardwareThreadCount = 1;
            NeuronCounts = new List<uint>() { 1, 16, 16, 16, 1 };
            ActivationFunctions = new List<ActivationType>() {
                ActivationType.Linear,
                ActivationType.PReLU,
                ActivationType.PReLU,
                ActivationType.PReLU,
                ActivationType.HyperbolicTangent };
            NumberOfIterations = 100000;
            NormalizationLowerBound = -0.9f;
            NormalizationUpperBound = 0.9f;
            LearnRate = 0.003f;
            Momentum = 0.6f;
            L2Lambda = 0.0f;
            UpdateIncrement = 1.2f;
            UpdateDecrement = 0.5f;
            UpdateMinimum = 0.000001f;
            UpdateMaximum = 50.0f;
            AutoGenerateViews = true;
            AutoGenerate3DParameterViews = false;
        }

        public NeuralNetworkModel(NeuralNetworkModel other)
        {
            SelectedFilename = other.SelectedFilename;
            Data = other.Data;
            SelectedAlgorithm = other.SelectedAlgorithm;
            DataInputs = other.DataInputs;
            DataOutputs = other.DataOutputs;
            DataColumns = other.DataColumns;
            HardwareThreadCount = other.HardwareThreadCount;
            NeuronCounts = new List<uint>();
            other.NeuronCounts.ForEach(s => NeuronCounts.Add(s));
            ActivationFunctions = new List<ActivationType>();
            other.ActivationFunctions.ForEach(s => ActivationFunctions.Add(s));
            NumberOfIterations = other.NumberOfIterations;
            NormalizationLowerBound = other.NormalizationLowerBound;
            NormalizationUpperBound = other.NormalizationUpperBound;
            LearnRate = other.LearnRate;
            Momentum = other.Momentum;
            L2Lambda = other.L2Lambda;
            UpdateIncrement = other.UpdateIncrement;
            UpdateDecrement = other.UpdateDecrement;
            UpdateMinimum = other.UpdateMinimum;
            UpdateMaximum = other.UpdateMaximum;
            AutoGenerateViews = other.AutoGenerateViews;
            AutoGenerate3DParameterViews = other.AutoGenerate3DParameterViews;
        }

        public ITrainingAlgorithm CreateAlgorithm(NeuralNetwork network, AlgorithmType algorithmType)
        {
            switch (algorithmType)
            {
                default:
                case AlgorithmType.Backpropagation: return new Backpropagation(network);
                case AlgorithmType.BatchBackpropagation: return new BatchBackpropagation(network);
                case AlgorithmType.DistributedBatchBackpropagation: return new DistributedBatchBackpropagation(network);
                case AlgorithmType.ResilientPropagation: return new ResilientPropagation(network);
                case AlgorithmType.DistributedResilientPropagation: return new DistributedResilientPropagation(network);
            }
        }

        public void Initialize(string input, uint selectedAlgorithmType, List<uint> neurons, List<ActivationType> activationFunctions)
        {
            AlgorithmType algorithmType = AlgorithmType.Backpropagation;

            switch (selectedAlgorithmType)
            {
                default:
                case 0: algorithmType = AlgorithmType.Backpropagation; break;
                case 1: algorithmType = AlgorithmType.BatchBackpropagation; break;
                case 2: algorithmType = AlgorithmType.DistributedBatchBackpropagation; break;
                case 3: algorithmType = AlgorithmType.ResilientPropagation; break;
                case 4: algorithmType = AlgorithmType.DistributedResilientPropagation; break;
            }

            Initialize(input, algorithmType, neurons, activationFunctions);
        }

        public void Initialize(string input, AlgorithmType algorithmType, List<uint> neurons, List<ActivationType> activationFunctions)
        {
            Data = input;
            AlgorithmType = algorithmType;
            NeuronCounts = neurons;
            ActivationFunctions = activationFunctions;
            DataTable dataTable = Utils.Utility.LoadCSVFromString(input).Result;

            NeuralNetworkParameters = new NeuralNetworkParameters(
                dataTable,
                NeuronCounts,
                ActivationFunctions);
            NeuralNetwork = new NeuralNetwork(NeuralNetworkParameters);
            Algorithm = CreateAlgorithm(NeuralNetwork, algorithmType);

            var distributedBatchBackpropagation = Algorithm as DistributedBatchBackpropagation;
            var distributedResilientPropagation = Algorithm as DistributedResilientPropagation;
            var backpropAlgorithm = Algorithm as IBackpropagationAlgorithm;
            var rpropAlgorithm = Algorithm as IResilientPropagationAlgorithm;

            if (distributedBatchBackpropagation != null) { HardwareThreadCount = (Algorithm as DistributedBatchBackpropagation).GetHardwareThreadCount(); }
            else if (distributedResilientPropagation != null) { HardwareThreadCount = (Algorithm as DistributedResilientPropagation).GetHardwareThreadCount(); }
            else if (backpropAlgorithm != null)
            {
                backpropAlgorithm.LearnRate = (float)LearnRate;
                backpropAlgorithm.Momentum = (float)Momentum;
                backpropAlgorithm.L2Lambda = (float)L2Lambda;
            }
            else if (rpropAlgorithm != null)
            {
                rpropAlgorithm.UpdateIncrement = (float)UpdateIncrement;
                rpropAlgorithm.UpdateDecrement = (float)UpdateDecrement;
                rpropAlgorithm.UpdateMinimum = (float)UpdateMinimum;
                rpropAlgorithm.UpdateMaximum = (float)UpdateMaximum;
            }

        }
    }
}
