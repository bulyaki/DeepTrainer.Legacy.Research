using DeepTrainer;
using DeepTrainerTesterWPF.ViewModel.Network;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;

namespace DeepTrainerTesterWPF
{
    public partial class NeuralNetworkParametersViewModel : NotifyPropertyChangedBase
    {
        public NeuralNetworkParametersViewModel() { }
        public NeuralNetworkParametersViewModel(ref NeuralNetworkParameters parameters, ref NeuralNetwork network)
        {
            NeuralNetwork = network;
            Parameters = parameters;

            _selectedAlgorithmEntry = "Distributed Resilient Propagation";
            _algorithmEntries = new List<AlgorithmEntry>();
            _algorithmEntries.Add(new AlgorithmEntry("Backpropagation"));
            _algorithmEntries.Add(new AlgorithmEntry("Batch Backpropagation"));
            _algorithmEntries.Add(new AlgorithmEntry("Distributed Batch Backpropagation"));
            _algorithmEntries.Add(new AlgorithmEntry("Resilient Propagation"));
            _algorithmEntries.Add(new AlgorithmEntry(_selectedAlgorithmEntry));

            _selectedBlockSizeEntry = "8x8 float";
            _blockSizeEntries = new List<BlockSizeEntry>();
            _blockSizeEntries.Add(new BlockSizeEntry("4x4 float"));
            _blockSizeEntries.Add(new BlockSizeEntry(_selectedBlockSizeEntry));

            _activationEntries = new List<ActivationEntry>();
            _activationEntries.Add(new ActivationEntry("Linear"));
            _activationEntries.Add(new ActivationEntry("Sigmoid"));
            _activationEntries.Add(new ActivationEntry("TanH"));
            _activationEntries.Add(new ActivationEntry("ArcTan"));
            _activationEntries.Add(new ActivationEntry("ReLU"));
            _activationEntries.Add(new ActivationEntry("PReLU"));
            _activationEntries.Add(new ActivationEntry("ELU"));
            _activationEntries.Add(new ActivationEntry("SoftPlus"));
        }

        public bool IsFileLoaded
        {
            get { return File.Exists(FileName); }
        }

        public NeuralNetworkParameters Parameters { get; set; }
        public NeuralNetwork NeuralNetwork { get; set; }
        public List<uint> Neurons { get; set; }

        private readonly IList<ActivationEntry> _activationEntries;
        private String _selectedActivationEntryLayerInput = "Linear";
        private String _selectedActivationEntryLayer1 = "PReLU";
        private String _selectedActivationEntryLayer2 = "PReLU";
        private String _selectedActivationEntryLayer3 = "PReLU";
        private String _selectedActivationEntryLayer4 = "PReLU";
        private String _selectedActivationEntryLayer5 = "PReLU";
        private String _selectedActivationEntryLayer6 = "PReLU";
        private String _selectedActivationEntryLayer7 = "PReLU";
        private String _selectedActivationEntryLayer8 = "PReLU";
        private String _selectedActivationEntryLayerOutput = "TanH";

        public IList<ActivationEntry> ActivationEntries
        {
            get { return _activationEntries; }
        }

        public String SelectedActivationEntryLayerInput { get { return _selectedActivationEntryLayerInput; } set { if (_selectedActivationEntryLayerInput == value) return; _selectedActivationEntryLayerInput = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer1 { get { return _selectedActivationEntryLayer1; } set { if (_selectedActivationEntryLayer1 == value) return; _selectedActivationEntryLayer1 = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer2 { get { return _selectedActivationEntryLayer2; } set { if (_selectedActivationEntryLayer2 == value) return; _selectedActivationEntryLayer2 = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer3 { get { return _selectedActivationEntryLayer3; } set { if (_selectedActivationEntryLayer3 == value) return; _selectedActivationEntryLayer3 = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer4 { get { return _selectedActivationEntryLayer4; } set { if (_selectedActivationEntryLayer4 == value) return; _selectedActivationEntryLayer4 = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer5 { get { return _selectedActivationEntryLayer5; } set { if (_selectedActivationEntryLayer5 == value) return; _selectedActivationEntryLayer5 = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer6 { get { return _selectedActivationEntryLayer6; } set { if (_selectedActivationEntryLayer6 == value) return; _selectedActivationEntryLayer6 = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer7 { get { return _selectedActivationEntryLayer7; } set { if (_selectedActivationEntryLayer7 == value) return; _selectedActivationEntryLayer7 = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer8 { get { return _selectedActivationEntryLayer8; } set { if (_selectedActivationEntryLayer8 == value) return; _selectedActivationEntryLayer8 = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayerOutput { get { return _selectedActivationEntryLayerOutput; } set { if (_selectedActivationEntryLayerOutput == value) return; _selectedActivationEntryLayerOutput = value; OnPropertyChanged(); } }

        private readonly IList<AlgorithmEntry> _algorithmEntries;
        private String _selectedAlgorithmEntry;
        private string _fileName;
        public string FileName { get { return _fileName; }
            set {
                _fileName = value;
                _inputOutputSum = NeuralNetworkParameters.GetDataDimensionCount(_fileName);
                UpDownLayerInputValue = 1;
                UpDownLayerOutputValue = _inputOutputSum - 1;
                TriggerUpDownMaxValuePropertyChanged();
            } }

        public IList<AlgorithmEntry> AlgorithmEntries
        {
            get { return _algorithmEntries; }
        }

        public String SelectedAlgorithmEntry
        {
            get { return _selectedAlgorithmEntry; }
            set
            {
                if (_selectedAlgorithmEntry == value) return;
                _selectedAlgorithmEntry = value;
                OnPropertyChanged();
            }
        }

        private uint _inputOutputSum = 6;
        private Visibility _upDownLayer1Visible;
        private Visibility _upDownLayer2Visible;
        private Visibility _upDownLayer3Visible;
        private Visibility _upDownLayer4Visible;
        private Visibility _upDownLayer5Visible;
        private Visibility _upDownLayer6Visible;
        private Visibility _upDownLayer7Visible;
        private Visibility _upDownLayer8Visible;

        private uint _upDownLayerInputValue = 5;
        private uint _upDownLayerOutputValue = 1;

        public uint UpDownLayerInputValue { get { return _upDownLayerInputValue; } set { _upDownLayerInputValue = value; _upDownLayerOutputValue = _inputOutputSum - _upDownLayerInputValue; OnPropertyChanged(); OnPropertyChanged("UpDownLayerOutputValue"); TriggerUpDownMaxValuePropertyChanged(); } }
        public uint UpDownLayerOutputValue { get { return _upDownLayerOutputValue; } set { _upDownLayerOutputValue = value; _upDownLayerInputValue = _inputOutputSum - _upDownLayerOutputValue; OnPropertyChanged(); OnPropertyChanged("UpDownLayerInputValue"); TriggerUpDownMaxValuePropertyChanged(); } }

        public uint UpDownLayerOutputMaxValue { get { return _inputOutputSum - _upDownLayerInputValue; } }
        public uint UpDownLayerInputMaxValue { get { return _inputOutputSum - _upDownLayerOutputValue; } }

        public Visibility UpDownLayer1Visible { get { if (_sliderValue >= 1) _upDownLayer1Visible = Visibility.Visible; else _upDownLayer1Visible = Visibility.Hidden; return _upDownLayer1Visible; } set { _upDownLayer1Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer2Visible { get { if (_sliderValue >= 2) _upDownLayer2Visible = Visibility.Visible; else _upDownLayer2Visible = Visibility.Hidden; return _upDownLayer2Visible; } set { _upDownLayer2Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer3Visible { get { if (_sliderValue >= 3) _upDownLayer3Visible = Visibility.Visible; else _upDownLayer3Visible = Visibility.Hidden; return _upDownLayer3Visible; } set { _upDownLayer3Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer4Visible { get { if (_sliderValue >= 4) _upDownLayer4Visible = Visibility.Visible; else _upDownLayer4Visible = Visibility.Hidden; return _upDownLayer4Visible; } set { _upDownLayer4Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer5Visible { get { if (_sliderValue >= 5) _upDownLayer5Visible = Visibility.Visible; else _upDownLayer5Visible = Visibility.Hidden; return _upDownLayer5Visible; } set { _upDownLayer5Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer6Visible { get { if (_sliderValue >= 6) _upDownLayer6Visible = Visibility.Visible; else _upDownLayer6Visible = Visibility.Hidden; return _upDownLayer6Visible; } set { _upDownLayer6Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer7Visible { get { if (_sliderValue >= 7) _upDownLayer7Visible = Visibility.Visible; else _upDownLayer7Visible = Visibility.Hidden; return _upDownLayer7Visible; } set { _upDownLayer7Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer8Visible { get { if (_sliderValue >= 8) _upDownLayer8Visible = Visibility.Visible; else _upDownLayer8Visible = Visibility.Hidden; return _upDownLayer8Visible; } set { _upDownLayer8Visible = value; OnPropertyChanged(); } }

        private uint _upDownLayer1Value = 10;
        private uint _upDownLayer2Value = 10;
        private uint _upDownLayer3Value = 10;
        private uint _upDownLayer4Value = 10;
        private uint _upDownLayer5Value = 10;
        private uint _upDownLayer6Value = 10;
        private uint _upDownLayer7Value = 10;
        private uint _upDownLayer8Value = 10;

        public uint UpDownLayer1Value { get { return _upDownLayer1Value; } set { _upDownLayer1Value = value; OnPropertyChanged(); } }
        public uint UpDownLayer2Value { get { return _upDownLayer2Value; } set { _upDownLayer2Value = value; OnPropertyChanged(); } }
        public uint UpDownLayer3Value { get { return _upDownLayer3Value; } set { _upDownLayer3Value = value; OnPropertyChanged(); } }
        public uint UpDownLayer4Value { get { return _upDownLayer4Value; } set { _upDownLayer4Value = value; OnPropertyChanged(); } }
        public uint UpDownLayer5Value { get { return _upDownLayer5Value; } set { _upDownLayer5Value = value; OnPropertyChanged(); } }
        public uint UpDownLayer6Value { get { return _upDownLayer6Value; } set { _upDownLayer6Value = value; OnPropertyChanged(); } }
        public uint UpDownLayer7Value { get { return _upDownLayer7Value; } set { _upDownLayer7Value = value; OnPropertyChanged(); } }
        public uint UpDownLayer8Value { get { return _upDownLayer8Value; } set { _upDownLayer8Value = value; OnPropertyChanged(); } }

        public ActivationType ToActivationType(String value)
        {
            switch (value)
            {
                default:
                case "Linear": return ActivationType.Linear;
                case "Sigmoid": return ActivationType.Sigmoid;
                case "TanH": return ActivationType.HyperbolicTangent;
                case "ArcTan": return ActivationType.ArcusTangent;
                case "ReLU": return ActivationType.ReLU;
                case "PReLU": return ActivationType.PReLU;
                case "ELU": return ActivationType.ELU;
                case "SoftPlus": return ActivationType.SoftPlus;
            }
        }

        public DataTable LoadCsvFile(String fileName)
        {
            DataTable dataTable = new DataTable();
            string Fulltext;
            char separator = ';';
            if (File.Exists(fileName))
            {
                using (StreamReader sr = new StreamReader(fileName))
                {
                    string firstLine = sr.ReadLine();
                    int semiColonPos = firstLine.IndexOf(';');
                    if (semiColonPos < 0)
                    {
                        separator = ',';
                    }
                }
                using (StreamReader sr = new StreamReader(fileName))
                {
                    while (!sr.EndOfStream)
                    {
                        Fulltext = sr.ReadToEnd().ToString();
                        string[] rows = Fulltext.Split('\n');
                        for (int i = 0; i < rows.Count() - 1; i++)
                        {
                            string[] rowValues = rows[i].Split(separator);
                            {
                                if (i == 0)
                                {
                                    for (int j = 0; j < rowValues.Count(); j++)
                                    {
                                        if (string.IsNullOrEmpty(rowValues[j].ToString())) break;
                                        dataTable.Columns.Add(j.ToString());
                                    }
                                }
                                DataRow dr = dataTable.NewRow();
                                for (int k = 0; k < rowValues.Count(); k++)
                                {
                                    string tempStr = rowValues[k].ToString();
                                    if (string.IsNullOrEmpty(tempStr)) break;
                                    dr[k] = tempStr.Replace(',', '.');
                                }
                                dataTable.Rows.Add(dr);
                            }
                        }
                    }
                }
            }
            return dataTable;
        }

        public void InitializeNetwork(List<uint> neurons, List<ActivationType> activationFunctions)
        {
            if (!string.IsNullOrEmpty(FileName))
            {
                Neurons = neurons;
                DataTable data = LoadCsvFile(FileName);

                Parameters = new NeuralNetworkParameters(
                    data, 
                    neurons,
                    activationFunctions);
                NeuralNetwork = new NeuralNetwork(Parameters);
            }
        }

        public bool IsValid()
        {
            return !string.IsNullOrEmpty(FileName);
        }


        private readonly IList<BlockSizeEntry> _blockSizeEntries;
        private String _selectedBlockSizeEntry;

        public IList<BlockSizeEntry> BlockSizeEntries
        {
            get { return _blockSizeEntries; }
        }

        public String SelectedBlockSizeEntry
        {
            get { return _selectedBlockSizeEntry; }
            set
            {
                if (_selectedBlockSizeEntry == value) return;
                _selectedBlockSizeEntry = value;
                OnPropertyChanged();
            }
        }

        private void TriggerUpDownVisiblePropertyChanged()
        {
            OnPropertyChanged("UpDownLayer1Visible");
            OnPropertyChanged("UpDownLayer2Visible");
            OnPropertyChanged("UpDownLayer3Visible");
            OnPropertyChanged("UpDownLayer4Visible");
            OnPropertyChanged("UpDownLayer5Visible");
            OnPropertyChanged("UpDownLayer6Visible");
            OnPropertyChanged("UpDownLayer7Visible");
            OnPropertyChanged("UpDownLayer8Visible");
            UpdateNetwork();
        }

        private void TriggerUpDownMaxValuePropertyChanged()
        {
            OnPropertyChanged("UpDownLayerInputMaxValue");
            OnPropertyChanged("UpDownLayerOutputMaxValue");
        }

        private uint _sliderValue = 2;
        public uint SliderValue
        {
            get { return _sliderValue; }
            set
            {
                _sliderValue = value;
                OnPropertyChanged();
                TriggerUpDownVisiblePropertyChanged();
            }
        }

        public void PopulateWithNetworkData(List<uint> neuronCounts)
        {
            this.network = new NetworkViewModel();

            for (int layer = 0; layer < neuronCounts.Count - 1; layer++)
            {
                List<NodeViewModel> prevNodes = new List<NodeViewModel>();
                List<NodeViewModel> nodes = new List<NodeViewModel>();
                for (int prevNeuron = 0; prevNeuron < neuronCounts[layer]; prevNeuron++)
                {
                    NodeViewModel node = CreateNode("Node", new Point(50 + layer * 250, 20 + prevNeuron * 100), false);
                    prevNodes.Add(node);
                    node.X = 50 + layer * 250;
                    node.Y = 20 + prevNeuron * 100;
                }

                for (int neuron = 0; neuron < neuronCounts[layer + 1]; neuron++)
                {
                    NodeViewModel node = CreateNode("Node", new Point(50 + (layer + 1) * 250, 20 + neuron * 100), false);
                    nodes.Add(node);
                }

                for (int prevNeuron = 0; prevNeuron < neuronCounts[layer]; prevNeuron++)
                {
                    for (int neuron = 0; neuron < neuronCounts[layer + 1]; neuron++)
                    {
                        ConnectionViewModel connection = new ConnectionViewModel();
                        connection.SourceConnector = prevNodes[prevNeuron].OutputConnectors[0];
                        connection.DestConnector = nodes[neuron].InputConnectors[0];

                        network.Connections.Add(connection);
                    }
                }
            }
        }

        public void UpdateNetwork()
        {
            Application.Current.Dispatcher.Invoke(new Action(() =>
            {
                var neurons = new List<uint>();
                var activationFunctions = new List<ActivationType>();
                activationFunctions.Add(ActivationType.Linear);
                neurons.Add((uint)UpDownLayerInputValue);
                if (UpDownLayer1Visible == Visibility.Visible) { neurons.Add((uint)UpDownLayer1Value); activationFunctions.Add(ToActivationType(SelectedActivationEntryLayer1)); }
                if (UpDownLayer2Visible == Visibility.Visible) { neurons.Add((uint)UpDownLayer2Value); activationFunctions.Add(ToActivationType(SelectedActivationEntryLayer2)); }
                if (UpDownLayer3Visible == Visibility.Visible) { neurons.Add((uint)UpDownLayer3Value); activationFunctions.Add(ToActivationType(SelectedActivationEntryLayer3)); }
                if (UpDownLayer4Visible == Visibility.Visible) { neurons.Add((uint)UpDownLayer4Value); activationFunctions.Add(ToActivationType(SelectedActivationEntryLayer4)); }
                if (UpDownLayer5Visible == Visibility.Visible) { neurons.Add((uint)UpDownLayer5Value); activationFunctions.Add(ToActivationType(SelectedActivationEntryLayer5)); }
                if (UpDownLayer6Visible == Visibility.Visible) { neurons.Add((uint)UpDownLayer6Value); activationFunctions.Add(ToActivationType(SelectedActivationEntryLayer6)); }
                if (UpDownLayer7Visible == Visibility.Visible) { neurons.Add((uint)UpDownLayer7Value); activationFunctions.Add(ToActivationType(SelectedActivationEntryLayer7)); }
                if (UpDownLayer8Visible == Visibility.Visible) { neurons.Add((uint)UpDownLayer8Value); activationFunctions.Add(ToActivationType(SelectedActivationEntryLayer8)); }
                neurons.Add((uint)UpDownLayerOutputValue);
                activationFunctions.Add(ToActivationType(SelectedActivationEntryLayerOutput));

                InitializeNetwork(neurons, activationFunctions);
                PopulateWithNetworkData(neurons);
            }));
        }

    }
}
