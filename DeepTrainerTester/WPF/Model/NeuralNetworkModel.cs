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

    public enum BlockMatrixSize : byte
    {
        block4x4 = 4,
        block8x8 = 8
    }

    public class NeuralNetworkModel : NotifyPropertyChangedBase
    {

        private NeuralNetworkParameters neuralNetworkParameters;
        public NeuralNetworkParameters NeuralNetworkParameters { get { return neuralNetworkParameters; } set { neuralNetworkParameters = value; OnPropertyChanged(); } }

        private NeuralNetwork neuralNetwork;
        public NeuralNetwork NeuralNetwork { get { return neuralNetwork; } set { neuralNetwork = value; OnPropertyChanged(); } }

        private ITrainingAlgorithm algorithm;
        public ITrainingAlgorithm Algorithm { get { return algorithm; } set { algorithm = value; OnPropertyChanged(); } }

        private AlgorithmType algorithmType;
        public AlgorithmType AlgorithmType;

        private string selectedFilename;
        public string SelectedFilename { get { return selectedFilename; } set { selectedFilename = value; OnPropertyChanged(); } }

        private string data;
        public string Data { get { return data; } set { data = value; OnPropertyChanged(); } }

        private uint selectedAlgorithm;
        public uint SelectedAlgorithm { get { return selectedAlgorithm; } set { selectedAlgorithm = value; OnPropertyChanged(); } }

        private uint dataInputs;
        public uint DataInputs { get { return dataInputs; } set { dataInputs = value; OnPropertyChanged(); } }

        private uint dataOutputs;
        public uint DataOutputs { get { return dataOutputs; } set { dataOutputs = value; OnPropertyChanged(); } }

        private uint dataColumns;
        public uint DataColumns { get { return dataColumns; } set { dataColumns = value; OnPropertyChanged(); } }

        private uint hardwareThreadCount;
        public uint HardwareThreadCount { get { return hardwareThreadCount; } set { hardwareThreadCount = value; OnPropertyChanged(); } }

        private List<uint> neuronCounts;
        public List<uint> NeuronCounts { get { return neuronCounts; } set { neuronCounts = value; OnPropertyChanged(); } }

        private List<ActivationType> activationFunctions;
        public List<ActivationType> ActivationFunctions { get { return activationFunctions; } set { activationFunctions = value; OnPropertyChanged(); } }

        private uint numberOfIterations;
        public uint NumberOfIterations { get { return numberOfIterations; } set { numberOfIterations = value; OnPropertyChanged(); } }

        private float normalizationLowerBound;
        public float NormalizationLowerBound { get { return normalizationLowerBound; } set { normalizationLowerBound = value; OnPropertyChanged(); } }

        private float normalizationUpperBound;
        public float NormalizationUpperBound { get { return normalizationUpperBound; } set { normalizationUpperBound = value; OnPropertyChanged(); } }

        private float learnRate;
        public float LearnRate { get { return learnRate; } set { learnRate = value; OnPropertyChanged(); } }

        private float momentum;
        public float Momentum { get { return momentum; } set { momentum = value; OnPropertyChanged(); } }

        private float l2Lambda;
        public float L2Lambda { get { return l2Lambda; } set { l2Lambda = value; OnPropertyChanged(); } }

        private float updateIncrement;
        public float UpdateIncrement { get { return updateIncrement; } set { updateIncrement = value; OnPropertyChanged(); } }

        private float updateDecrement;
        public float UpdateDecrement { get { return updateDecrement; } set { updateDecrement = value; OnPropertyChanged(); } }

        private float updateMinimum;
        public float UpdateMinimum { get { return updateMinimum; } set { updateMinimum = value; OnPropertyChanged(); } }

        private float updateMaximum;
        public float UpdateMaximum { get { return updateMaximum; } set { updateMaximum = value; OnPropertyChanged(); } }

        private bool autoGenerateViews;
        public bool AutoGenerateViews { get { return autoGenerateViews; } set { autoGenerateViews = value; OnPropertyChanged(); } }

        private bool autoGenerate3DParameterViews;
        public bool AutoGenerate3DParameterViews { get { return autoGenerate3DParameterViews; } set { autoGenerate3DParameterViews = value; OnPropertyChanged(); } }

        private bool synchronizeViewsWithIteration;
        public bool SynchronizeViewsWithIteration { get { return synchronizeViewsWithIteration; } set { synchronizeViewsWithIteration = value; OnPropertyChanged(); } }

        private BlockMatrixSize matrixPartitionBlockSize;
        public BlockMatrixSize MatrixPartitionBlockSize { get { return matrixPartitionBlockSize; } set { matrixPartitionBlockSize = value; OnPropertyChanged(); } }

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
            SynchronizeViewsWithIteration = false;
            MatrixPartitionBlockSize = BlockMatrixSize.block8x8;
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
            SynchronizeViewsWithIteration = other.SynchronizeViewsWithIteration;
            MatrixPartitionBlockSize = other.MatrixPartitionBlockSize;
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
            DeepTrainer.Managed.Globals.SetMatrixPartitionSize((int)this.MatrixPartitionBlockSize);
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
