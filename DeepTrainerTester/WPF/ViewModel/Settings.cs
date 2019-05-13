//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Managed;
using DeepTrainerTester.Common;
using DeepTrainerTester.Model;
using DeepTrainerTester.Utils;
using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.ComponentModel;
using System.IO;
using System.Runtime.CompilerServices;
using System.Threading.Tasks;
using System.Windows;

namespace DeepTrainerTester.ViewModel
{
    public partial class Settings : NotifyPropertyChangedBase
    {
        public Settings(NeuralNetworkModel model)
        {
            Model = model;

            AlgorithmEntries = new List<AlgorithmEntry>();
            AlgorithmEntries.Add(new AlgorithmEntry("Backpropagation"));
            AlgorithmEntries.Add(new AlgorithmEntry("Batch Backpropagation"));
            AlgorithmEntries.Add(new AlgorithmEntry("Distributed Batch Backpropagation"));
            AlgorithmEntries.Add(new AlgorithmEntry("Resilient Propagation"));
            AlgorithmEntries.Add(new AlgorithmEntry("Distributed Resilient Propagation"));
            _selectedAlgorithmEntry = AlgorithmEntries[(int)Model.SelectedAlgorithm].Name;

            _selectedBlockSizeEntry = "8x8 float";
            BlockSizeEntries = new List<BlockSizeEntry>();
            BlockSizeEntries.Add(new BlockSizeEntry("4x4 float"));
            BlockSizeEntries.Add(new BlockSizeEntry(_selectedBlockSizeEntry));


            _selectedActivationEntryLayerInput = Utility.ActivationTypeToString(ActivationType.Linear);
            _selectedActivationEntryLayerOutput = Utility.ActivationTypeToString(ActivationType.HyperbolicTangent);

            _layerItems = new ObservableCollection<LayerItem>();
            for (int i = 0; i < 8; i++)
            {
                _layerItems.Add(new LayerItem()
                {
                    Index = i + 1, // must be the same as the index in NeuronCounts
                    Value = 16,
                    IsVisible = (i<3)?Visibility.Visible:Visibility.Hidden,
                    SelectedActivation = new ActivationEntry(ActivationType.HyperbolicTangent),
                    GetModel = () => { return Model; }
                });
            }

            UpDownLayerInputOutputMaxValue = Model.NeuronCounts[0] + Model.NeuronCounts[Model.NeuronCounts.Count - 1];
            TriggerUpDownMaxValuePropertyChanged();

            _sliderValue = (uint)Model.ActivationFunctions.Count - 2;

            _selectedActivationEntryLayerInput = Utility.ActivationTypeToString(Model.ActivationFunctions[0]);
            for (int i = 0; i < 8; i++)
            {
                if (Model.ActivationFunctions.Count - 2 >= (i + 1))
                {
                    _layerItems[i].SelectedActivation = new ActivationEntry( Model.ActivationFunctions[i + 1]);
                    _layerItems[i].Value = Model.NeuronCounts[i + 1];
                }
            }
            _selectedActivationEntryLayerOutput = Utility.ActivationTypeToString(Model.ActivationFunctions[Model.ActivationFunctions.Count - 1]);

            UpDownLayerInputValue = 1;
            OnPropertyChanged("UpDownLayerInputValue");
           
        }

        public override void OnPropertyChanged([CallerMemberName] String propertyName = "")
        {
            base.OnPropertyChanged(propertyName);
            Task.Run(async () =>  { await UpdateModel(); } );
        }

        public bool IsFileLoaded
        {
            get { return File.Exists(FileName); }
        }

        public NeuralNetworkModel Model { get; set; }

        public List<uint> Neurons { get; set; }

        private String _selectedActivationEntryLayerInput = "Linear";
        private String _selectedActivationEntryLayerOutput = "TanH";

        public IList<AlgorithmEntry> AlgorithmEntries { get; }
        public IList<BlockSizeEntry> BlockSizeEntries { get; }

        public ObservableCollection<ActivationEntry> ActivationEntries { get; } = new ObservableCollection<ActivationEntry>
        {
            new ActivationEntry(ActivationType.Linear),
            new ActivationEntry(ActivationType.Sigmoid),
            new ActivationEntry(ActivationType.HyperbolicTangent),
            new ActivationEntry(ActivationType.ArcusTangent),
            new ActivationEntry(ActivationType.ReLU),
            new ActivationEntry(ActivationType.PReLU),
            new ActivationEntry(ActivationType.ELU),
            new ActivationEntry(ActivationType.SoftPlus)
        };

        public String SelectedActivationEntryLayerInput { get { return _selectedActivationEntryLayerInput; } set { if (_selectedActivationEntryLayerInput == value) return; _selectedActivationEntryLayerInput = value; OnPropertyChanged(); } }
        public String SelectedActivationEntryLayerOutput { get { return _selectedActivationEntryLayerOutput; } set { if (_selectedActivationEntryLayerOutput == value) return; _selectedActivationEntryLayerOutput = value; OnPropertyChanged(); } }

        private string _fileName;
        public string FileName
        {
            get { return _fileName; }
            set
            {
                _fileName = value;
                UpDownLayerInputOutputMaxValue = NeuralNetworkParameters.GetDataDimensionCount(_fileName);
                UpDownLayerInputValue = 1;
                UpDownLayerOutputValue = UpDownLayerInputOutputMaxValue - 1;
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


        private String _selectedAlgorithmEntry;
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

        private uint _upDownLayerInputValue = 5;
        private uint _upDownLayerOutputValue = 1;

        public uint UpDownLayerInputValue { get { return _upDownLayerInputValue; } set { Model.DataInputs = _upDownLayerInputValue = value; _upDownLayerOutputValue = UpDownLayerInputOutputMaxValue - _upDownLayerInputValue; OnPropertyChanged(); OnPropertyChanged("UpDownLayerOutputValue"); } }
        public uint UpDownLayerOutputValue { get { return _upDownLayerOutputValue; } set { Model.DataOutputs = _upDownLayerOutputValue = value; _upDownLayerInputValue = UpDownLayerInputOutputMaxValue - _upDownLayerOutputValue; OnPropertyChanged(); OnPropertyChanged("UpDownLayerInputValue"); } }

        public uint UpDownLayerInputOutputMaxValue { get; set; } = 6;

        private void SetUpDownVisibility()
        {
            for (int i = 0; i < 8; i++)
            {
                if (_sliderValue >= (i + 1))
                {
                    _layerItems[i].IsVisible = Visibility.Visible;
                }
                else
                {
                    _layerItems[i].IsVisible = Visibility.Hidden;
                }
            }
        }


        private ObservableCollection<LayerItem> _layerItems;
        public ObservableCollection<LayerItem> LayerItems { get { SetUpDownVisibility(); return _layerItems; } set { _layerItems = value; } }

        private uint _sliderValue = 3;
        public uint SliderValue
        {
            get { return _sliderValue; }
            set
            {
                _sliderValue = value;
                OnPropertyChanged();
            }
        }

        private String _selectedBlockSizeEntry;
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

        private void TriggerUpDownMaxValuePropertyChanged()
        {
            OnPropertyChanged("UpDownLayerInputOutputMaxValue");
        }

        public void UpdateUI()
        {
            Application.Current.Dispatcher.Invoke(new Action(() =>
            {
                _selectedAlgorithmEntry = AlgorithmEntries[(int)Model.SelectedAlgorithm].Name;

                UpDownLayerInputOutputMaxValue = Model.NeuronCounts[0] + Model.NeuronCounts[Model.NeuronCounts.Count - 1];
                TriggerUpDownMaxValuePropertyChanged();
                UpDownLayerInputValue = Model.NeuronCounts[0];

                _sliderValue = (uint)Model.ActivationFunctions.Count - 2;
                for (int i = 0; i < 8; i++)
                {
                    if (Model.ActivationFunctions.Count - 2 >= (i + 1))
                    {
                        _layerItems[i].SelectedActivation = new ActivationEntry(Model.ActivationFunctions[i + 1]);
                        _layerItems[i].Value = Model.NeuronCounts[i + 1];
                    }
                }
                _selectedActivationEntryLayerOutput = Utility.ActivationTypeToString(Model.ActivationFunctions[Model.ActivationFunctions.Count - 1]);
            }));
        }

        public async Task UpdateModel()
        {
            Application.Current.Dispatcher?.Invoke(new Action(() =>
            {
                Model.SuspendEvents();
                Model.NeuronCounts = new List<uint>();
                Model.ActivationFunctions = new List<ActivationType>();
                Model.DataInputs = (uint)UpDownLayerInputValue;
                Model.DataOutputs = (uint)UpDownLayerOutputValue;

                Model.NeuronCounts.Add((uint)UpDownLayerInputValue);
                Model.ActivationFunctions.Add(ActivationType.Linear);
                for (int i = 0; i < 8; i++)
                {
                    if (_layerItems[i].IsVisible == Visibility.Visible)
                    {
                        Model.NeuronCounts.Add((uint)LayerItems[i].Value);
                        Model.ActivationFunctions.Add(LayerItems[i].SelectedActivation.Type);
                    }
                }
                Model.NeuronCounts.Add((uint)UpDownLayerOutputValue);
                Model.ActivationFunctions.Add(Utility.ToActivationType(SelectedActivationEntryLayerOutput));
                Model.ResumeEvents();
            }));
        }

    }
}

