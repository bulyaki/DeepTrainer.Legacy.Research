using DeepTrainer.StaticGraph.Disposable;
using DeepTrainerTester;
using DeepTrainerTester.Model;
using System;
using System.Collections.Generic;
using System.Data;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Xml;
using System.Xml.Serialization;

namespace DeepTrainerTester
{
    public class NeuralNetworkModel : IDisposable
    {
        public NeuralNetworkModel(NeuralNetworkSettings settings)
        {
            Settings = settings;
        }
        public NeuralNetworkParameters NeuralNetworkParameters = null;
        public NeuralNetwork NeuralNetwork = null;
        public ITrainingAlgorithm Algorithm = null;
        public NeuralNetworkSettings Settings { get; set; }

        public void Dispose()
        {
            NeuralNetworkParameters?.Dispose();
            NeuralNetwork?.Dispose();
            Algorithm?.Dispose();
            NeuralNetworkParameters = null;
            NeuralNetwork = null;
            Algorithm = null;
        }

        public static NeuralNetworkModel Initialize(ref NeuralNetworkSettings settings)
        {
            NeuralNetworkModel model = new NeuralNetworkModel(settings);
            Globals.SetMatrixPartitionSize((int)settings.MatrixPartitionBlockSize);
            DataTable dataTable = Utility.LoadCSVFromString(settings.Data).Result;

            model.NeuralNetworkParameters = new NeuralNetworkParameters(
                dataTable,
                model.Settings.NeuronCounts,
                model.Settings.ActivationFunctions);
            model.NeuralNetwork = new NeuralNetwork(model.NeuralNetworkParameters);
            model.Algorithm = CreateAlgorithm(model.NeuralNetwork, settings.AlgorithmType);

            var distributedBatchBackpropagation = model.Algorithm as DistributedBatchBackpropagation;
            var distributedResilientPropagation = model.Algorithm as DistributedResilientPropagation;
            var backpropAlgorithm = model.Algorithm as IBackpropagationAlgorithm;
            var rpropAlgorithm = model.Algorithm as IResilientPropagationAlgorithm;

            if (distributedBatchBackpropagation != null) { settings.HardwareThreadCount = (model.Algorithm as DistributedBatchBackpropagation).GetHardwareThreadCount(); }
            else if (distributedResilientPropagation != null) { settings.HardwareThreadCount = (model.Algorithm as DistributedResilientPropagation).GetHardwareThreadCount(); }
            else if (backpropAlgorithm != null)
            {
                backpropAlgorithm.LearnRate = (float)model.Settings.LearnRate;
                backpropAlgorithm.Momentum = (float)model.Settings.Momentum;
                backpropAlgorithm.L2Lambda = (float)model.Settings.L2Lambda;
            }
            else if (rpropAlgorithm != null)
            {
                rpropAlgorithm.UpdateIncrement = (float)model.Settings.UpdateIncrement;
                rpropAlgorithm.UpdateDecrement = (float)model.Settings.UpdateDecrement;
                rpropAlgorithm.UpdateMinimum = (float)model.Settings.UpdateMinimum;
                rpropAlgorithm.UpdateMaximum = (float)model.Settings.UpdateMaximum;
            }

            return model;
        }

        public static ITrainingAlgorithm CreateAlgorithm(NeuralNetwork network, AlgorithmType algorithmType)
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

        static public NeuralNetworkModel Initialize(ref NeuralNetworkSettings settings, uint selectedAlgorithmType)
        {
            settings.AlgorithmType = AlgorithmType.Backpropagation;

            switch (selectedAlgorithmType)
            {
                default:
                case 0: settings.AlgorithmType = AlgorithmType.Backpropagation; break;
                case 1: settings.AlgorithmType = AlgorithmType.BatchBackpropagation; break;
                case 2: settings.AlgorithmType = AlgorithmType.DistributedBatchBackpropagation; break;
                case 3: settings.AlgorithmType = AlgorithmType.ResilientPropagation; break;
                case 4: settings.AlgorithmType = AlgorithmType.DistributedResilientPropagation; break;
            }

            return Initialize(ref settings);
        }

        public static void LoadCSV(ref NeuralNetworkSettings settings)
        {
            OpenFileDialog dlg = new OpenFileDialog();
            dlg.InitialDirectory = @"C:\";
            dlg.Title = "Load CSV file";
            dlg.FileName = settings.SelectedFilename;
            dlg.CheckFileExists = true;
            dlg.CheckPathExists = true;
            dlg.DefaultExt = "csv";
            dlg.Filter = "CSV files (*.csv)|*.csv|All files (*.*)|*.*";
            dlg.FilterIndex = 1;
            dlg.RestoreDirectory = true;
            if (dlg.ShowDialog() == DialogResult.OK)
            {
                settings.SelectedFilename = dlg.FileName;
                if (!File.Exists(settings.SelectedFilename)) return;
            }

            var tuple = Utility.LoadCsvFileToString(settings.SelectedFilename).Result;
            settings.Data = tuple.Item1;
            settings.DataColumns = tuple.Item2;
            settings.DataInputs = 1;
            settings.DataOutputs = settings.DataColumns - settings.DataInputs;
            settings.NeuronCounts[0] = 1;
            settings.NeuronCounts[settings.NeuronCounts.Count - 1] = settings.DataColumns - settings.DataInputs;
        }

        public static NeuralNetworkModel ImportXNNS(ref NeuralNetworkSettings settings, string fileName = "")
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
                if (dlg.ShowDialog() == DialogResult.OK)
                {
                    fileName = dlg.FileName;
                }
            }
            var serializableModel = new SerializableModel();
            XmlSerializer serializer = new XmlSerializer(typeof(SerializableModel));
            using (var sr = new StreamReader(fileName))
            {
                serializableModel = (SerializableModel)serializer.Deserialize(sr);
            }

            settings.DataInputs = serializableModel.InputCount;
            settings.DataOutputs = serializableModel.OutputCount;
            settings.CurrentIteration = serializableModel.CurrentIteration;
            settings.AlgorithmType = serializableModel.AlgorithmType;
            settings.NormalizationLowerBound = serializableModel.NormalizationLowerBound;
            settings.NormalizationUpperBound = serializableModel.NormalizationUpperBound;
            settings.LearnRate = serializableModel.LearnRate;
            settings.Momentum = serializableModel.Momentum;
            settings.L2Lambda = serializableModel.L2Lambda;
            settings.UpdateIncrement = serializableModel.UpdateIncrement;
            settings.UpdateDecrement = serializableModel.UpdateDecrement;
            settings.UpdateMinimum = serializableModel.UpdateMinimum;
            settings.UpdateMaximum = serializableModel.UpdateMaximum;

            settings.SelectedFilename = serializableModel.DataFilePath;
            if (!File.Exists(settings.SelectedFilename) || string.IsNullOrEmpty(settings.SelectedFilename))
            {
                MessageBox.Show("Could not locate data file (" + settings.SelectedFilename + ") associated with XNNS - please locate it.", "Could not find data file", MessageBoxButtons.OK);
                NeuralNetworkModel.LoadCSV(ref settings);
            }
            else
            {
                var tuple = Utility.LoadCsvFileToString(settings.SelectedFilename).Result;
                settings.Data = tuple.Item1;
                settings.DataColumns = tuple.Item2;
                settings.DataInputs = 1;
                settings.DataOutputs = settings.DataColumns - settings.DataInputs;
            }

            if (settings.DataColumns != settings.DataInputs + settings.DataOutputs)
            {
                MessageBox.Show("Data file does not match XNNS parameters!");
                return null;
            }

            settings.NeuronCounts = new List<uint>();
            settings.NeuronCounts.Add(settings.DataInputs);

            settings.ActivationFunctions = new List<ActivationType>();
            settings.ActivationFunctions.Add(ActivationType.Linear);

            foreach (var layer in serializableModel.Layers)
            {
                settings.NeuronCounts.Add(layer.NumberOfNeurons);
                settings.ActivationFunctions.Add(layer.ActivationFunction);
            }

            var model = Initialize(ref settings);

            for (int i = 0; i < serializableModel.Layers.Count; i++)
            {
                uint size = (uint)serializableModel.Layers[i].WeightMatrix.Count;
                Matrix matrix = new Matrix(settings.NeuronCounts[i], settings.NeuronCounts[i + 1]);
                for (int j = 0; j < size; j++)
                {
                    matrix[(uint)j] = serializableModel.Layers[i].WeightMatrix[j];
                }
                model.NeuralNetwork.SetWeight((uint)i + 1, matrix);

                size = (uint)serializableModel.Layers[i].BiasVector.Count;
                var vector = new Matrix(settings.NeuronCounts[i + 1], 1);
                for (int j = 0; j < size; j++)
                {
                    vector[(uint)j] = serializableModel.Layers[i].BiasVector[j];
                }
                model.NeuralNetwork.SetBias((uint)i + 1, vector);
            }
            return model;
        }

        async public Task ExportXNNS(string fileName = "")
        {
            var serializableModel = new SerializableModel();
            int layerCount = Settings.NeuronCounts.Count;
            serializableModel.InputCount = Settings.NeuronCounts[0];
            serializableModel.OutputCount = Settings.NeuronCounts[Settings.NeuronCounts.Count - 1];
            serializableModel.CurrentIteration = Settings.CurrentIteration;
            serializableModel.AlgorithmType = Settings.AlgorithmType;
            serializableModel.NormalizationLowerBound = Settings.NormalizationLowerBound;
            serializableModel.NormalizationUpperBound = Settings.NormalizationUpperBound;
            serializableModel.LearnRate = Settings.LearnRate;
            serializableModel.Momentum = Settings.Momentum;
            serializableModel.L2Lambda = Settings.L2Lambda;
            serializableModel.UpdateIncrement = Settings.UpdateIncrement;
            serializableModel.UpdateDecrement = Settings.UpdateDecrement;
            serializableModel.UpdateMinimum = Settings.UpdateMinimum;
            serializableModel.UpdateMaximum = Settings.UpdateMaximum;
            serializableModel.Layers = new List<SerializableLayer>();
            serializableModel.DataFilePath = Settings.SelectedFilename;

            for (int i = 1; i < layerCount; i++)
            {
                var serializableLayer = new SerializableLayer();
                serializableLayer.ActivationFunction = Settings.ActivationFunctions[i];
                serializableLayer.NumberOfNeurons = Settings.NeuronCounts[i];

                serializableLayer.WeightMatrix = new List<float>();
                var matrix = NeuralNetwork.GetWeight((uint)i);

                for (uint j = 0; j < matrix.Columns * matrix.Rows; j++)
                {
                    serializableLayer.WeightMatrix.Add((float)matrix[j]);
                }

                serializableLayer.BiasVector = new List<float>();
                var vector = NeuralNetwork.GetBias((uint)i);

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

                if (dlg.ShowDialog() == DialogResult.OK)
                {
                    fileName = dlg.FileName;
                }
            }

            XmlSerializer serializer = new XmlSerializer(typeof(SerializableModel));
            using (var sw = new StringWriter())
            {
                using (XmlWriter writer = XmlWriter.Create(fileName))
                {
                    serializer.Serialize(writer, serializableModel);
                }
            }
        }
    }
}
