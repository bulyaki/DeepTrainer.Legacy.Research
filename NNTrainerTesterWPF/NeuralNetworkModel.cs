using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using NNTrainerLib;
using System.Threading;
using System.Windows.Data;

namespace NNTrainerTesterWPF 
{
    public class NeuralNetworkModel : NotifyPropertyChangedBase
    {
        private static readonly object ItemsLock = new object();
        public NeuralNetworkModel()
        {
            BindingOperations.EnableCollectionSynchronization(DataFitList, ItemsLock);
        }
        public List<uint> neuronCounts;
        public NeuralNetwork network;
        public NeuralNetworkParameters parameters;
        public IAlgorithm algorithm;
        public double MeanSquareError = 0;
        public uint iteration = 0;
        private ObservableCollection<KeyValuePair<uint, double>> _errorList = new ObservableCollection<KeyValuePair<uint, double>>();
        public ObservableCollection<KeyValuePair<uint, double>> ErrorList { get { return _errorList; } set { if (_errorList == value) return; _errorList = value; OnPropertyChanged(); } }
        private ScatterPlotCollection _dataFitList = new ScatterPlotCollection();
        public ScatterPlotCollection DataFitList { get { return _dataFitList; } set { if (_dataFitList == value) return; _dataFitList = value; OnPropertyChanged(); } }
    }
}
