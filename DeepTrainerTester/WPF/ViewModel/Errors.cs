//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using DeepTrainerTester.Common;
using DeepTrainerTester.Interfaces;
using DeepTrainerTester.Model;
using OxyPlot;
using OxyPlot.Series;

namespace DeepTrainerTester.ViewModel
{
    public partial class Errors : DataVisualizationViewModelBase, IDataConsumer
    {
        public ErrorsPlotModel ErrorsPlotModel { get; set; }
        #region IDataConsumer implementation
        private EDataType dataType = EDataType.ErrorHistory;
        public EDataType DataType { get { return dataType; } }
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; } = new object();
        #endregion

        private NeuralNetworkModel neuralNetworkModel;
        public NeuralNetworkModel NeuralNetworkModel { get { return neuralNetworkModel; } set { neuralNetworkModel = value; OnPropertyChanged(); } }

        public Errors(IDataProvider dataProvider, NeuralNetworkModel model) : base()
        {
            this.DataProvider = dataProvider;
            neuralNetworkModel = model;
            ErrorsPlotModel = new ErrorsPlotModel();
            DataProvider.ResetData();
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
                        var tuple = data as Tuple<uint, double>;
                        if (tuple != null)
                        {
                            ErrorsPlotModel.lineSeries.Points.Add(new DataPoint(tuple.Item1, tuple.Item2));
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
            ErrorsPlotModel.plotModel.InvalidatePlot(true);
        }
    }

    public class ErrorsPlotModel
    {
        public ErrorsPlotModel()
        {
            lineSeries = new LineSeries() {
                Title = "Mean Squared Error",
                MarkerType = MarkerType.Diamond,
                MarkerSize = 0.5,
                MarkerStrokeThickness = 0,
                RenderInLegend = false,
            };
            this.plotModel = new PlotModel { Title = "Mean Squared Error" };
            this.plotModel.Series.Add(lineSeries);
        }
        public LineSeries lineSeries { get; set; }
        public PlotModel plotModel { get; private set; }
    }

}
