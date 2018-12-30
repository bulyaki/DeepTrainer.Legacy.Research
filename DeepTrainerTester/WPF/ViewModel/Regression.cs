//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using DeepTrainer.Managed;
using DeepTrainerTester.Common;
using DeepTrainerTester.Interfaces;
using DeepTrainerTester.Model;
using OxyPlot;
using OxyPlot.Series;

namespace DeepTrainerTester.ViewModel
{
    public partial class Regression : DataVisualizationViewModelBase, IDataConsumer
    {

        #region Data shared from learn thread

        private List<List<ScatterPoint>> regressionPoints = new List<List<ScatterPoint>>();
        private NeuralNetworkParameters parameters = null;

        #endregion //Data shared from learn thread

        #region IDataConsumer implementation

        private EDataType dataType = EDataType.TargetOutputRegression;
        public EDataType DataType { get { return dataType; } }
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; } = new object();

        #endregion

        private uint selectedOutput = 0;
        public uint SelectedOutput { get { return selectedOutput; } set { selectedOutput = value; DataProvider?.ResetData(); OnPropertyChanged(); } }

        private uint outputCount = 0;
        public uint OutputCount { get { return outputCount; } set { outputCount = value; OnPropertyChanged(); } }

        private NeuralNetworkModel neuralNetworkModel;
        public NeuralNetworkModel NeuralNetworkModel { get { return neuralNetworkModel; } set { neuralNetworkModel = value; OnPropertyChanged(); } }

        public int HashCode { get { return (int)((object)this).GetHashCode(); } }
        public RegressionPlotModel RegressionPlotModel { get; set; }

        public Regression(IDataProvider dataProvider, NeuralNetworkModel model) : base()
        {
            this.DataProvider = dataProvider;
            neuralNetworkModel = model;
            RegressionPlotModel = new RegressionPlotModel();
            DataProvider?.ResetData();
        }


        public override void PeriodicUpdate(object sender, EventArgs e)
        {
            if (Monitor.TryEnter(DataProvider.SharedProviderMutex, 100))
            {
                try
                {
                    updateTimer.IsEnabled = false;

                    var data = DataProvider?.GetData(dataType);
                    if (data != null)
                    {
                        Tuple<List<List<ScatterPoint>>, NeuralNetworkParameters> tuple = data as Tuple<List<List<ScatterPoint>>, NeuralNetworkParameters>;
                        if (tuple != null)
                        {
                            regressionPoints = tuple.Item1;
                            parameters = tuple.Item2;
                            OutputCount = parameters.GetOutputCount() - 1;
                            UpdateWindow();
                        }
                    }
                }
                finally
                {
                    updateTimer.IsEnabled = true;
                    Monitor.Exit(DataProvider.SharedProviderMutex);
                }
            }
        }

        public override void UpdateWindow()
        {
            if (SelectedOutput < regressionPoints.Count)
            {
                RegressionPlotModel.scatterSeries.Points.Clear();
                RegressionPlotModel.scatterSeries.Points.AddRange(regressionPoints[(int)SelectedOutput]);
                RegressionPlotModel.plotModel.InvalidatePlot(true);
            }
        }
    }

    public class RegressionPlotModel
    {
        public RegressionPlotModel()
        {
            scatterSeries = new ScatterSeries() {
                Title = "Regression",
                MarkerType = MarkerType.Circle,
                MarkerSize = 0.5,
                MarkerStrokeThickness = 0,
                RenderInLegend = false,
            };
            this.plotModel = new PlotModel { Title = "Regression" };
            this.plotModel.Series.Add(scatterSeries);
        }

        public ScatterSeries scatterSeries { get; set; }
        public PlotModel plotModel { get; private set; }
    }

}
