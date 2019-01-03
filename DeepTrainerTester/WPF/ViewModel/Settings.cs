//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.Managed;
using DeepTrainerTester.Common;
using DeepTrainerTester.Model;
using DeepTrainerTester.Utils;
using System;
using System.Collections.Generic;
using System.Data;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;

namespace DeepTrainerTester.ViewModel
{
    public partial class Settings : NotifyPropertyChangedBase
    {
        public Settings(NeuralNetworkModel model)
        {
            Model = model;

            _algorithmEntries = new List<AlgorithmEntry>();
            _algorithmEntries.Add(new AlgorithmEntry("Backpropagation"));
            _algorithmEntries.Add(new AlgorithmEntry("Batch Backpropagation"));
            _algorithmEntries.Add(new AlgorithmEntry("Distributed Batch Backpropagation"));
            _algorithmEntries.Add(new AlgorithmEntry("Resilient Propagation"));
            _algorithmEntries.Add(new AlgorithmEntry("Distributed Resilient Propagation"));
            _selectedAlgorithmEntry = _algorithmEntries[(int)Model.SelectedAlgorithm].Name;

            _selectedBlockSizeEntry = "8x8 float";
            _blockSizeEntries = new List<BlockSizeEntry>();
            _blockSizeEntries.Add(new BlockSizeEntry("4x4 float"));
            _blockSizeEntries.Add(new BlockSizeEntry(_selectedBlockSizeEntry));

            _activationEntries = new List<ActivationEntry>();
            _activationEntries.Add(new ActivationEntry(ActivationTypeToString(ActivationType.Linear)));
            _activationEntries.Add(new ActivationEntry(ActivationTypeToString(ActivationType.Sigmoid)));
            _activationEntries.Add(new ActivationEntry(ActivationTypeToString(ActivationType.HyperbolicTangent)));
            _activationEntries.Add(new ActivationEntry(ActivationTypeToString(ActivationType.ArcusTangent)));
            _activationEntries.Add(new ActivationEntry(ActivationTypeToString(ActivationType.ReLU)));
            _activationEntries.Add(new ActivationEntry(ActivationTypeToString(ActivationType.PReLU)));
            _activationEntries.Add(new ActivationEntry(ActivationTypeToString(ActivationType.ELU)));
            _activationEntries.Add(new ActivationEntry(ActivationTypeToString(ActivationType.SoftPlus)));

            _selectedActivationEntryLayerInput = ActivationTypeToString(ActivationType.Linear);
            _selectedActivationEntryLayer1 = ActivationTypeToString(ActivationType.PReLU);
            _selectedActivationEntryLayer2 = ActivationTypeToString(ActivationType.PReLU);
            _selectedActivationEntryLayer3 = ActivationTypeToString(ActivationType.PReLU);
            _selectedActivationEntryLayer4 = ActivationTypeToString(ActivationType.PReLU);
            _selectedActivationEntryLayer5 = ActivationTypeToString(ActivationType.PReLU);
            _selectedActivationEntryLayer6 = ActivationTypeToString(ActivationType.PReLU);
            _selectedActivationEntryLayer7 = ActivationTypeToString(ActivationType.PReLU);
            _selectedActivationEntryLayer8 = ActivationTypeToString(ActivationType.PReLU);
            _selectedActivationEntryLayerOutput = ActivationTypeToString(ActivationType.HyperbolicTangent);


            _inputOutputSum = Model.NeuronCounts[0] + Model.NeuronCounts[Model.NeuronCounts.Count - 1];
            TriggerUpDownMaxValuePropertyChanged();
            UpDownLayerInputValue = Model.NeuronCounts[0];

            _sliderValue = (uint)Model.ActivationFunctions.Count - 2;

            _selectedActivationEntryLayerInput = ActivationTypeToString(Model.ActivationFunctions[0]);
            if (Model.ActivationFunctions.Count - 2 >= 1) { _selectedActivationEntryLayer1 = ActivationTypeToString(Model.ActivationFunctions[1]); _upDownLayer1Value = Model.NeuronCounts[1]; }
            if (Model.ActivationFunctions.Count - 2 >= 2) { _selectedActivationEntryLayer2 = ActivationTypeToString(Model.ActivationFunctions[2]); _upDownLayer2Value = Model.NeuronCounts[2]; }
            if (Model.ActivationFunctions.Count - 2 >= 3) { _selectedActivationEntryLayer3 = ActivationTypeToString(Model.ActivationFunctions[3]); _upDownLayer3Value = Model.NeuronCounts[3]; }
            if (Model.ActivationFunctions.Count - 2 >= 4) { _selectedActivationEntryLayer4 = ActivationTypeToString(Model.ActivationFunctions[4]); _upDownLayer4Value = Model.NeuronCounts[4]; }
            if (Model.ActivationFunctions.Count - 2 >= 5) { _selectedActivationEntryLayer5 = ActivationTypeToString(Model.ActivationFunctions[5]); _upDownLayer5Value = Model.NeuronCounts[5]; }
            if (Model.ActivationFunctions.Count - 2 >= 6) { _selectedActivationEntryLayer6 = ActivationTypeToString(Model.ActivationFunctions[6]); _upDownLayer6Value = Model.NeuronCounts[6]; }
            if (Model.ActivationFunctions.Count - 2 >= 7) { _selectedActivationEntryLayer7 = ActivationTypeToString(Model.ActivationFunctions[7]); _upDownLayer7Value = Model.NeuronCounts[7]; }
            if (Model.ActivationFunctions.Count - 2 >= 8) { _selectedActivationEntryLayer8 = ActivationTypeToString(Model.ActivationFunctions[8]); _upDownLayer8Value = Model.NeuronCounts[8]; }
            _selectedActivationEntryLayerOutput = ActivationTypeToString(Model.ActivationFunctions[Model.ActivationFunctions.Count - 1]);
            TriggerUpDownVisiblePropertyChanged();
            TriggerUpDownValueChanged();
            TriggerActivationChanged();
            OnPropertyChanged("UpDownLayerInputValue");
        }

        public bool IsFileLoaded
        {
            get { return File.Exists(FileName); }
        }

        public NeuralNetworkModel Model { get; set; }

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

        public String SelectedActivationEntryLayerInput { get { return _selectedActivationEntryLayerInput; } set { if (_selectedActivationEntryLayerInput == value) return; _selectedActivationEntryLayerInput = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer1 { get { return _selectedActivationEntryLayer1; } set { if (_selectedActivationEntryLayer1 == value) return; _selectedActivationEntryLayer1 = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer2 { get { return _selectedActivationEntryLayer2; } set { if (_selectedActivationEntryLayer2 == value) return; _selectedActivationEntryLayer2 = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer3 { get { return _selectedActivationEntryLayer3; } set { if (_selectedActivationEntryLayer3 == value) return; _selectedActivationEntryLayer3 = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer4 { get { return _selectedActivationEntryLayer4; } set { if (_selectedActivationEntryLayer4 == value) return; _selectedActivationEntryLayer4 = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer5 { get { return _selectedActivationEntryLayer5; } set { if (_selectedActivationEntryLayer5 == value) return; _selectedActivationEntryLayer5 = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer6 { get { return _selectedActivationEntryLayer6; } set { if (_selectedActivationEntryLayer6 == value) return; _selectedActivationEntryLayer6 = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer7 { get { return _selectedActivationEntryLayer7; } set { if (_selectedActivationEntryLayer7 == value) return; _selectedActivationEntryLayer7 = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayer8 { get { return _selectedActivationEntryLayer8; } set { if (_selectedActivationEntryLayer8 == value) return; _selectedActivationEntryLayer8 = value; UpdateModel(); OnPropertyChanged(); } }
        public String SelectedActivationEntryLayerOutput { get { return _selectedActivationEntryLayerOutput; } set { if (_selectedActivationEntryLayerOutput == value) return; _selectedActivationEntryLayerOutput = value; UpdateModel(); OnPropertyChanged(); } }

        private readonly IList<AlgorithmEntry> _algorithmEntries;
        private String _selectedAlgorithmEntry;
        private string _fileName;
        public string FileName
        {
            get { return _fileName; }
            set
            {
                _fileName = value;
                _inputOutputSum = NeuralNetworkParameters.GetDataDimensionCount(_fileName);
                UpDownLayerInputValue = 1;
                UpDownLayerOutputValue = _inputOutputSum - 1;
                TriggerUpDownMaxValuePropertyChanged();
            }
        }

        public uint SelectedAlgorithm { get { return Model.SelectedAlgorithm; } set { Model.SelectedAlgorithm = value; CheckSelectedAlgorithm(); OnPropertyChanged(); } }

        private Visibility backpropGroupVisible = Visibility.Hidden;
        public Visibility BackpropGroupVisible { get { return backpropGroupVisible; } set { backpropGroupVisible = value; if (value == Visibility.Visible) rpropGroupVisible = Visibility.Hidden; else rpropGroupVisible = Visibility.Visible; OnPropertyChanged(); } }

        private Visibility rpropGroupVisible = Visibility.Visible;
        public Visibility RpropGroupVisible { get { return rpropGroupVisible; } set { rpropGroupVisible = value; if (value == Visibility.Visible) backpropGroupVisible = Visibility.Hidden; else backpropGroupVisible = Visibility.Visible; OnPropertyChanged(); } }

        private void CheckSelectedAlgorithm()
        {
            switch (Model.SelectedAlgorithm)
            {
                default:
                case 0:
                case 1:
                case 2:
                    {
                        BackpropGroupVisible = Visibility.Visible;
                        RpropGroupVisible = Visibility.Hidden;
                    }
                    break;
                case 3:
                case 4:
                    {
                        RpropGroupVisible = Visibility.Visible;
                        BackpropGroupVisible = Visibility.Hidden;
                    }
                    break;
            }
        }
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

        public uint UpDownLayerInputValue { get { return _upDownLayerInputValue; } set { Model.DataInputs = _upDownLayerInputValue = value; _upDownLayerOutputValue = _inputOutputSum - _upDownLayerInputValue; OnPropertyChanged(); OnPropertyChanged("UpDownLayerOutputValue"); } }
        public uint UpDownLayerOutputValue { get { return _upDownLayerOutputValue; } set { Model.DataOutputs = _upDownLayerOutputValue = value; _upDownLayerInputValue = _inputOutputSum - _upDownLayerOutputValue; OnPropertyChanged(); OnPropertyChanged("UpDownLayerInputValue"); } }

        public uint UpDownLayerOutputMaxValue { get { return _inputOutputSum; } }
        public uint UpDownLayerInputMaxValue { get { return _inputOutputSum; } }

        public Visibility UpDownLayer1Visible { get { if (_sliderValue >= 1) _upDownLayer1Visible = Visibility.Visible; else _upDownLayer1Visible = Visibility.Hidden; return _upDownLayer1Visible; } set { _upDownLayer1Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer2Visible { get { if (_sliderValue >= 2) _upDownLayer2Visible = Visibility.Visible; else _upDownLayer2Visible = Visibility.Hidden; return _upDownLayer2Visible; } set { _upDownLayer2Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer3Visible { get { if (_sliderValue >= 3) _upDownLayer3Visible = Visibility.Visible; else _upDownLayer3Visible = Visibility.Hidden; return _upDownLayer3Visible; } set { _upDownLayer3Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer4Visible { get { if (_sliderValue >= 4) _upDownLayer4Visible = Visibility.Visible; else _upDownLayer4Visible = Visibility.Hidden; return _upDownLayer4Visible; } set { _upDownLayer4Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer5Visible { get { if (_sliderValue >= 5) _upDownLayer5Visible = Visibility.Visible; else _upDownLayer5Visible = Visibility.Hidden; return _upDownLayer5Visible; } set { _upDownLayer5Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer6Visible { get { if (_sliderValue >= 6) _upDownLayer6Visible = Visibility.Visible; else _upDownLayer6Visible = Visibility.Hidden; return _upDownLayer6Visible; } set { _upDownLayer6Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer7Visible { get { if (_sliderValue >= 7) _upDownLayer7Visible = Visibility.Visible; else _upDownLayer7Visible = Visibility.Hidden; return _upDownLayer7Visible; } set { _upDownLayer7Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer8Visible { get { if (_sliderValue >= 8) _upDownLayer8Visible = Visibility.Visible; else _upDownLayer8Visible = Visibility.Hidden; return _upDownLayer8Visible; } set { _upDownLayer8Visible = value; OnPropertyChanged(); } }

        private uint _upDownLayer1Value = 16;
        private uint _upDownLayer2Value = 16;
        private uint _upDownLayer3Value = 16;
        private uint _upDownLayer4Value = 16;
        private uint _upDownLayer5Value = 16;
        private uint _upDownLayer6Value = 16;
        private uint _upDownLayer7Value = 16;
        private uint _upDownLayer8Value = 16;

        public uint UpDownLayer1Value { get { return _upDownLayer1Value; } set { _upDownLayer1Value = value; UpdateModel(); OnPropertyChanged(); } }
        public uint UpDownLayer2Value { get { return _upDownLayer2Value; } set { _upDownLayer2Value = value; UpdateModel(); OnPropertyChanged(); } }
        public uint UpDownLayer3Value { get { return _upDownLayer3Value; } set { _upDownLayer3Value = value; UpdateModel(); OnPropertyChanged(); } }
        public uint UpDownLayer4Value { get { return _upDownLayer4Value; } set { _upDownLayer4Value = value; UpdateModel(); OnPropertyChanged(); } }
        public uint UpDownLayer5Value { get { return _upDownLayer5Value; } set { _upDownLayer5Value = value; UpdateModel(); OnPropertyChanged(); } }
        public uint UpDownLayer6Value { get { return _upDownLayer6Value; } set { _upDownLayer6Value = value; UpdateModel(); OnPropertyChanged(); } }
        public uint UpDownLayer7Value { get { return _upDownLayer7Value; } set { _upDownLayer7Value = value; UpdateModel(); OnPropertyChanged(); } }
        public uint UpDownLayer8Value { get { return _upDownLayer8Value; } set { _upDownLayer8Value = value; UpdateModel(); OnPropertyChanged(); } }

        public string ActivationTypeToString(ActivationType value)
        {
            switch (value)
            {
                default:
                case ActivationType.Linear: return "Linear";
                case ActivationType.Sigmoid: return "Sigmoid";
                case ActivationType.HyperbolicTangent: return "TanH";
                case ActivationType.ArcusTangent: return "ArcTan";
                case ActivationType.ReLU: return "ReLU";
                case ActivationType.PReLU: return "PReLU";
                case ActivationType.ELU: return "ELU";
                case ActivationType.SoftPlus: return "SoftPlus";
            }
        }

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
                if (_selectedBlockSizeEntry.Equals("8x8 float"))
                    Model.MatrixPartitionBlockSize = BlockMatrixSize.block8x8;
                else
                    Model.MatrixPartitionBlockSize = BlockMatrixSize.block4x4;
            }
        }

        private void TriggerActivationChanged()
        {
            OnPropertyChanged("SelectedActivationEntryLayer1");
            OnPropertyChanged("SelectedActivationEntryLayer2");
            OnPropertyChanged("SelectedActivationEntryLayer3");
            OnPropertyChanged("SelectedActivationEntryLayer4");
            OnPropertyChanged("SelectedActivationEntryLayer5");
            OnPropertyChanged("SelectedActivationEntryLayer6");
            OnPropertyChanged("SelectedActivationEntryLayer7");
            OnPropertyChanged("SelectedActivationEntryLayer8");
            OnPropertyChanged("SelectedActivationEntryLayerOutput");
        }

        private void TriggerUpDownValueChanged()
        {
            OnPropertyChanged("UpDownLayer1Value");
            OnPropertyChanged("UpDownLayer2Value");
            OnPropertyChanged("UpDownLayer3Value");
            OnPropertyChanged("UpDownLayer4Value");
            OnPropertyChanged("UpDownLayer5Value");
            OnPropertyChanged("UpDownLayer6Value");
            OnPropertyChanged("UpDownLayer7Value");
            OnPropertyChanged("UpDownLayer8Value");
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
            OnPropertyChanged("SliderValue");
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
                UpdateModel();
            }
        }

        public void UpdateUI()
        {
            Application.Current.Dispatcher.Invoke(new Action(() =>
            {
                _selectedAlgorithmEntry = _algorithmEntries[(int)Model.SelectedAlgorithm].Name;

                _inputOutputSum = Model.NeuronCounts[0] + Model.NeuronCounts[Model.NeuronCounts.Count - 1];
                TriggerUpDownMaxValuePropertyChanged();
                UpDownLayerInputValue = Model.NeuronCounts[0];

                _sliderValue = (uint)Model.ActivationFunctions.Count - 2;

                if (Model.ActivationFunctions.Count - 2 >= 1) { _selectedActivationEntryLayer1 = ActivationTypeToString(Model.ActivationFunctions[1]); _upDownLayer1Value = Model.NeuronCounts[1]; }
                if (Model.ActivationFunctions.Count - 2 >= 2) { _selectedActivationEntryLayer2 = ActivationTypeToString(Model.ActivationFunctions[2]); _upDownLayer2Value = Model.NeuronCounts[2]; }
                if (Model.ActivationFunctions.Count - 2 >= 3) { _selectedActivationEntryLayer3 = ActivationTypeToString(Model.ActivationFunctions[3]); _upDownLayer3Value = Model.NeuronCounts[3]; }
                if (Model.ActivationFunctions.Count - 2 >= 4) { _selectedActivationEntryLayer4 = ActivationTypeToString(Model.ActivationFunctions[4]); _upDownLayer4Value = Model.NeuronCounts[4]; }
                if (Model.ActivationFunctions.Count - 2 >= 5) { _selectedActivationEntryLayer5 = ActivationTypeToString(Model.ActivationFunctions[5]); _upDownLayer5Value = Model.NeuronCounts[5]; }
                if (Model.ActivationFunctions.Count - 2 >= 6) { _selectedActivationEntryLayer6 = ActivationTypeToString(Model.ActivationFunctions[6]); _upDownLayer6Value = Model.NeuronCounts[6]; }
                if (Model.ActivationFunctions.Count - 2 >= 7) { _selectedActivationEntryLayer7 = ActivationTypeToString(Model.ActivationFunctions[7]); _upDownLayer7Value = Model.NeuronCounts[7]; }
                if (Model.ActivationFunctions.Count - 2 >= 8) { _selectedActivationEntryLayer8 = ActivationTypeToString(Model.ActivationFunctions[8]); _upDownLayer8Value = Model.NeuronCounts[8]; }
                _selectedActivationEntryLayerOutput = ActivationTypeToString(Model.ActivationFunctions[Model.ActivationFunctions.Count - 1]);
                TriggerUpDownVisiblePropertyChanged();
                TriggerActivationChanged();
                TriggerUpDownValueChanged();
            }));
        }

        public void UpdateModel()
        {
            Application.Current.Dispatcher.Invoke(new Action(() =>
            {
                Model.NeuronCounts = new List<uint>();
                Model.ActivationFunctions = new List<ActivationType>();
                Model.ActivationFunctions.Add(ActivationType.Linear);
                Model.NeuronCounts.Add((uint)UpDownLayerInputValue);
                Model.DataInputs = (uint)UpDownLayerInputValue;
                Model.DataOutputs = (uint)UpDownLayerOutputValue;
                if (UpDownLayer1Visible == Visibility.Visible) { Model.NeuronCounts.Add((uint)UpDownLayer1Value); Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayer1)); }
                if (UpDownLayer2Visible == Visibility.Visible) { Model.NeuronCounts.Add((uint)UpDownLayer2Value); Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayer2)); }
                if (UpDownLayer3Visible == Visibility.Visible) { Model.NeuronCounts.Add((uint)UpDownLayer3Value); Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayer3)); }
                if (UpDownLayer4Visible == Visibility.Visible) { Model.NeuronCounts.Add((uint)UpDownLayer4Value); Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayer4)); }
                if (UpDownLayer5Visible == Visibility.Visible) { Model.NeuronCounts.Add((uint)UpDownLayer5Value); Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayer5)); }
                if (UpDownLayer6Visible == Visibility.Visible) { Model.NeuronCounts.Add((uint)UpDownLayer6Value); Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayer6)); }
                if (UpDownLayer7Visible == Visibility.Visible) { Model.NeuronCounts.Add((uint)UpDownLayer7Value); Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayer7)); }
                if (UpDownLayer8Visible == Visibility.Visible) { Model.NeuronCounts.Add((uint)UpDownLayer8Value); Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayer8)); }
                Model.NeuronCounts.Add((uint)UpDownLayerOutputValue);
                Model.ActivationFunctions.Add(ToActivationType(SelectedActivationEntryLayerOutput));
            }));
        }

    }
}

