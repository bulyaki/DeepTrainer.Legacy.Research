using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using DeepTrainer;
using System.Threading;
using System.Windows.Data;
using OxyPlot;
using OxyPlot.Series;

namespace DeepTrainerTesterWPF 
{
    public class NeuralNetworkModel : NotifyPropertyChangedBase
    {
        private static readonly object ItemsLock = new object();
        public NeuralNetworkModel()
        {
        }
        public List<uint> neuronCounts;
        public NeuralNetwork network;
        public NeuralNetworkParameters parameters;
        public ITrainingAlgorithm algorithm;
        public double MeanSquareError = 0;
        public uint iteration = 0;
        public uint Iterations = 10000;

        public DataFitModel DataFitModel { get; set; } = new DataFitModel();
        public ErrorsModel ErrorsModel { get; set; } = new ErrorsModel();

        public uint? OutputCount { get { return parameters?.GetOutputCount() + 1; } }
        private uint selectedOutput = 1;
        public uint SelectedOutput { get { return selectedOutput; } set { if (value < OutputCount.Value) { selectedOutput = value; OnPropertyChanged(); } } }
    }

    public class ErrorsModel
    {
        public ErrorsModel()
        {
            this.errorsModel = new PlotModel { Title = "Mean Squared Error" };
            this.errorsModel.Series.Add(new LineSeries() { MarkerType = MarkerType.Circle, MarkerSize = 1.0 });
        }

        public PlotModel errorsModel { get; private set; }
    }

    public class DataFitModel
    {
        public DataFitModel()
        {
            this.dataFitModel = new PlotModel { Title = "Regression" };
            this.dataFitModel.Series.Add(new ScatterSeries() { MarkerType = MarkerType.Circle, MarkerSize=1.0});
        }

        public PlotModel dataFitModel { get; private set; }
    }
}
