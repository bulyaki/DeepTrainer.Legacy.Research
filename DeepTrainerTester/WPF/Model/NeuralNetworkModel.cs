//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.IO;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Xml;
using System.Xml.Serialization;
using DeepTrainer.StaticGraph.Managed;
using DeepTrainerTester.Utils;
using Microsoft.Win32;

namespace DeepTrainerTester.Model
{
    public enum AlgorithmType : byte
    {
        Backpropagation = 0,
        BatchBackpropagation = 1,
        DistributedBatchBackpropagation = 2,
        ResilientPropagation = 3,
        DistributedResilientPropagation = 4
    }

    public enum BlockMatrixSize : byte
    {
        block4x4 = 4,
        block8x8 = 8
    }

    public class NeuralNetworkModel : NotifyPropertyChangedBase
    {
        private bool areEventsSuspended = false;
        public void SuspendEvents() { areEventsSuspended = true; }
        public void ResumeEvents(bool processEvents = true) { areEventsSuspended = false; if (processEvents) OnPropertyChanged(); }

        public event PropertyChangedEventHandler NeuralNetworkModelPropertyChanged;

        public override void OnPropertyChanged([CallerMemberName] String propertyName = "")
        {
            if (!areEventsSuspended)
            {
                base.OnPropertyChanged(propertyName);
                if (NeuralNetworkModelPropertyChanged != null)
                {
                    NeuralNetworkModelPropertyChanged(this, new PropertyChangedEventArgs(propertyName));
                }
            }
        }

        private NeuralNetworkParameters neuralNetworkParameters;
        public NeuralNetworkParameters NeuralNetworkParameters { get { return neuralNetworkParameters; } set { neuralNetworkParameters = value; OnPropertyChanged(); } }

        private NeuralNetwork neuralNetwork;
        public NeuralNetwork NeuralNetwork { get { return neuralNetwork; } set { neuralNetwork = value; OnPropertyChanged(); } }

        private ITrainingAlgorithm algorithm;
        public ITrainingAlgorithm Algorithm { get { return algorithm; } set { algorithm = value; OnPropertyChanged(); } }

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

        private uint currentIteration;
        public uint CurrentIteration { get { return currentIteration; } set { currentIteration = value; OnPropertyChanged(); } }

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
                ActivationType.HyperbolicTangent,
                ActivationType.HyperbolicTangent,
                ActivationType.HyperbolicTangent,
                ActivationType.HyperbolicTangent };
            NumberOfIterations = 100000;
            CurrentIteration = 0;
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
            AutoGenerate3DParameterViews = true;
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
            CurrentIteration = other.CurrentIteration;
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
            DeepTrainer.StaticGraph.Managed.Globals.SetMatrixPartitionSize((int)this.MatrixPartitionBlockSize);
            Data = input;
            AlgorithmType = algorithmType;
            NeuronCounts = neurons;
            ActivationFunctions = activationFunctions;
            DataTable dataTable = DeepTrainer.Data.NumericCsv.Parse(input);

            NeuralNetworkParameters = new NeuralNetworkParameters(
                dataTable,
                NeuronCounts,
                ActivationFunctions);
            NeuralNetworkParameters.NormalizationLowerBound = (float)NormalizationLowerBound;
            NeuralNetworkParameters.NormalizationUpperBound = (float)NormalizationUpperBound;
            NeuralNetwork = new NeuralNetwork(NeuralNetworkParameters);
            ConfigureAlgorithm();
        }

        private void ConfigureAlgorithm()
        {
            Algorithm = CreateAlgorithm(NeuralNetwork, AlgorithmType);

            var distributedBatchBackpropagation = Algorithm as DistributedBatchBackpropagation;
            var distributedResilientPropagation = Algorithm as DistributedResilientPropagation;
            var backpropAlgorithm = Algorithm as IBackpropagationAlgorithm;
            var rpropAlgorithm = Algorithm as IResilientPropagationAlgorithm;

            if (distributedBatchBackpropagation != null) { HardwareThreadCount = (Algorithm as DistributedBatchBackpropagation).GetHardwareThreadCount(); }
            else if (distributedResilientPropagation != null) { HardwareThreadCount = (Algorithm as DistributedResilientPropagation).GetHardwareThreadCount(); }
            if (backpropAlgorithm != null)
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

        async public Task LoadCSV(string fileName = "")
        {
            OpenFileDialog dlg = new OpenFileDialog();
            dlg.InitialDirectory = @"C:\";
            dlg.Title = "Load CSV file";
            dlg.FileName = fileName;
            dlg.CheckFileExists = true;
            dlg.CheckPathExists = true;
            dlg.DefaultExt = "csv";
            dlg.Filter = "CSV files (*.csv)|*.csv|All files (*.*)|*.*";
            dlg.FilterIndex = 1;
            dlg.RestoreDirectory = true;
            if (dlg.ShowDialog().Value == true)
            {
                SelectedFilename = dlg.FileName;
                if (!File.Exists(SelectedFilename)) return;
            }

            var tuple = await Utility.LoadCsvFileToString(SelectedFilename);
            Data = tuple.Item1;
            DataColumns = tuple.Item2;
            DataInputs = 1;
            DataOutputs = DataColumns - DataInputs;
            NeuronCounts[0] = 1;
            NeuronCounts[NeuronCounts.Count - 1] = DataColumns - DataInputs;
        }

        async public Task ImportXNNS(string fileName = "")
        {
            if (string.IsNullOrEmpty(fileName))
            {
                OpenFileDialog dlg = new OpenFileDialog();
                dlg.InitialDirectory = @"C:\";
                dlg.Title = "Load Neural Network State XML file";
                dlg.CheckFileExists = true;
                dlg.CheckPathExists = true;
                dlg.DefaultExt = "xnns";
                dlg.Filter = "XNNS files (*.xnns)|*.xnns|All files (*.*)|*.*";
                dlg.FilterIndex = 1;
                dlg.RestoreDirectory = true;
                if (dlg.ShowDialog().Value == true)
                {
                    fileName = dlg.FileName;
                }
                else return;
            }
            var serializableModel = new SerializableModel();
            XmlSerializer serializer = new XmlSerializer(typeof(SerializableModel));
            using (var sr = new StreamReader(fileName))
            {
                serializableModel = (SerializableModel)serializer.Deserialize(sr);
            }

            CurrentIteration = serializableModel.CurrentIteration;
            AlgorithmType = serializableModel.AlgorithmType;
            NormalizationLowerBound = serializableModel.NormalizationLowerBound;
            NormalizationUpperBound = serializableModel.NormalizationUpperBound;
            LearnRate = serializableModel.LearnRate;
            Momentum = serializableModel.Momentum;
            L2Lambda = serializableModel.L2Lambda;
            UpdateIncrement = serializableModel.UpdateIncrement;
            UpdateDecrement = serializableModel.UpdateDecrement;
            UpdateMinimum = serializableModel.UpdateMinimum;
            UpdateMaximum = serializableModel.UpdateMaximum;

            SelectedFilename = serializableModel.DataFilePath;
            if (!File.Exists(SelectedFilename) || string.IsNullOrEmpty(SelectedFilename))
            {
                MessageBox.Show("Could not locate data file (" + SelectedFilename + ") associated with XNNS - please locate it.", "Could not find data file", MessageBoxButton.OK);
                await LoadCSV(SelectedFilename);
            } else
            {
                var tuple = await Utility.LoadCsvFileToString(SelectedFilename);
                Data = tuple.Item1;
                DataColumns = tuple.Item2;
            }

            DataInputs = serializableModel.InputCount;
            DataOutputs = serializableModel.OutputCount;
            if (DataColumns != DataInputs + DataOutputs)
            {
                MessageBox.Show("Data file does not match XNNS parameters!");
                return;
            }

            NeuronCounts = new List<uint>();
            NeuronCounts.Add(DataInputs);

            ActivationFunctions = new List<ActivationType>();
            ActivationFunctions.Add(ActivationType.Linear);

            foreach(var layer in serializableModel.Layers)
            {
                NeuronCounts.Add(layer.NumberOfNeurons);
                ActivationFunctions.Add(layer.ActivationFunction);
            }

            Initialize(Data, AlgorithmType, NeuronCounts, ActivationFunctions);

            for (int i = 0; i < serializableModel.Layers.Count; i++)
            {
                var layer = serializableModel.Layers[i];
                if (layer.WeightMatrix == null || layer.BiasVector == null ||
                    (ulong)layer.WeightMatrix.Count != (ulong)NeuronCounts[i] * NeuronCounts[i + 1] ||
                    layer.BiasVector.Count != NeuronCounts[i + 1])
                    throw new InvalidDataException("Invalid network layer dimensions.");
                uint size = (uint)layer.WeightMatrix.Count;
                Matrix matrix = new Matrix(NeuronCounts[i + 1], NeuronCounts[i]);
                for (int j = 0; j < size; j++)
                {
                    matrix[(uint)j] = serializableModel.Layers[i].WeightMatrix[j];
                }
                NeuralNetwork.SetWeight((uint)i + 1, matrix);

                size = (uint)serializableModel.Layers[i].BiasVector.Count;
                var vector = new Matrix(NeuronCounts[i + 1], 1);
                for (int j = 0; j < size; j++)
                {
                    vector[(uint)j] = serializableModel.Layers[i].BiasVector[j];
                }
                NeuralNetwork.SetBias((uint)i + 1, vector);
            }
            ConfigureAlgorithm();
        }

        public Task ExportXNNS(string fileName = "")
        {
            var serializableModel = new SerializableModel();
            int layerCount = NeuronCounts.Count;
            serializableModel.InputCount = NeuronCounts[0];
            serializableModel.OutputCount = NeuronCounts[NeuronCounts.Count - 1];
            serializableModel.CurrentIteration = CurrentIteration;
            serializableModel.AlgorithmType = AlgorithmType;
            serializableModel.NormalizationLowerBound = NormalizationLowerBound;
            serializableModel.NormalizationUpperBound = NormalizationUpperBound;
            serializableModel.LearnRate = LearnRate;
            serializableModel.Momentum = Momentum;
            serializableModel.L2Lambda = L2Lambda;
            serializableModel.UpdateIncrement = UpdateIncrement;
            serializableModel.UpdateDecrement = UpdateDecrement;
            serializableModel.UpdateMinimum = UpdateMinimum;
            serializableModel.UpdateMaximum = UpdateMaximum;
            serializableModel.Layers = new List<SerializableLayer>();
            serializableModel.DataFilePath = SelectedFilename;

            var trainedNetwork = Algorithm.GetNeuralNetwork();
            for (int i = 1; i < layerCount; i++)
            {
                var serializableLayer = new SerializableLayer();
                serializableLayer.ActivationFunction = ActivationFunctions[i];
                serializableLayer.NumberOfNeurons = NeuronCounts[i];

                serializableLayer.WeightMatrix = new List<float>();
                var matrix = trainedNetwork.GetWeight((uint)i);

                for (uint j = 0; j < matrix.Columns * matrix.Rows; j++)
                {
                    serializableLayer.WeightMatrix.Add((float)matrix[j]);
                }

                serializableLayer.BiasVector = new List<float>();
                var vector = trainedNetwork.GetBias((uint)i);

                for (uint j = 0; j < vector.Columns * vector.Rows; j++)
                {
                    serializableLayer.BiasVector.Add((float)vector[j]);
                }

                serializableModel.Layers.Add(serializableLayer);
            }

            if (string.IsNullOrEmpty(fileName))
            {
                SaveFileDialog dlg = new SaveFileDialog();
                dlg.InitialDirectory = @"C:\";
                dlg.Title = "Save Neural Network State XML file";
                dlg.CheckFileExists = false;
                dlg.CheckPathExists = true;
                dlg.DefaultExt = "xnns";
                dlg.Filter = "XNNS files (*.xnns)|*.xnns|All files (*.*)|*.*";
                dlg.FilterIndex = 1;
                dlg.RestoreDirectory = true;

                if (dlg.ShowDialog().Value == true)
                {
                    fileName = dlg.FileName;
                }
                else return Task.CompletedTask;
            }

            XmlSerializer serializer = new XmlSerializer(typeof(SerializableModel));
            using (XmlWriter writer = XmlWriter.Create(fileName))
            {
                serializer.Serialize(writer, serializableModel);
            }
            return Task.CompletedTask;
        }
    }
}

