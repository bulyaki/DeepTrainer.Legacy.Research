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
    public partial class Comparison : DataVisualizationViewModelBase, IDataConsumer
    {

        #region Data shared from learn thread

        private List<List<List<ScatterPoint>>> comparisonPoints = new List<List<List<ScatterPoint>>>();
        private NeuralNetworkParameters parameters = null;

        #endregion //Data shared from learn thread

        #region IDataConsumer implementation

        private EDataType dataType = EDataType.InputOutputGraph;
        public EDataType DataType { get { return dataType; } }
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; } = new object();

        #endregion

        private uint currentOutput = 0;
        public uint CurrentOutput { get { return currentOutput; } set { currentOutput = value; DataProvider?.ResetData(); OnPropertyChanged(); ResetOutputs = true; } }

        private uint currentInput = 0;
        public uint CurrentInput { get { return currentInput; } set { currentInput = value; DataProvider?.ResetData(); OnPropertyChanged(); } }

        private uint outputCount = 0;
        public uint MaxOutput { get { return outputCount; } set { outputCount = value; DataProvider?.ResetData(); OnPropertyChanged(); } }

        private uint inputCount = 0;
        public uint MaxInput { get { return inputCount; } set { inputCount = value; DataProvider?.ResetData(); OnPropertyChanged(); } }

        private NeuralNetworkModel neuralNetworkModel;
        public NeuralNetworkModel NeuralNetworkModel { get { return neuralNetworkModel; } set { neuralNetworkModel = value; OnPropertyChanged(); } }

        public int HashCode { get { return (int)((object)this).GetHashCode(); } }
        public ComparisonPlotModel ComparisonPlotModel { get; set; }

        private bool ResetOutputs = true;

        public Comparison(IDataProvider dataProvider, NeuralNetworkModel model) : base()
        {
            this.DataProvider = dataProvider;
            neuralNetworkModel = model;
            ComparisonPlotModel = new ComparisonPlotModel();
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
                        Tuple<List<List<List<ScatterPoint>>>, NeuralNetworkParameters> tuple = data as Tuple<List<List<List<ScatterPoint>>>, NeuralNetworkParameters>;
                        if (tuple != null)
                        {
                            comparisonPoints = tuple.Item1;
                            parameters = tuple.Item2;
                            var inputs = parameters.GetInputCount();
                            if (inputs - 1!= MaxInput) MaxInput = inputs - 1;
                            var outputs = parameters.GetOutputCount();
                            if (outputs - 1!= MaxOutput) MaxOutput = outputs - 1;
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
            if (CurrentInput < comparisonPoints.Count)
            {
                if (CurrentOutput < comparisonPoints[(int)CurrentInput].Count)
                {
                    ComparisonPlotModel.scatterSeriesTarget.Points.Clear();
                    ComparisonPlotModel.scatterSeriesOutput.Points.Clear();
                    int count = comparisonPoints[(int)CurrentInput][(int)CurrentOutput].Count / 2;
                    ComparisonPlotModel.scatterSeriesTarget.Points.AddRange(comparisonPoints[(int)CurrentInput][(int)CurrentOutput].Take(count));
                    if (ResetOutputs)
                    {
                        ComparisonPlotModel.scatterSeriesOutput.Points.AddRange(comparisonPoints[(int)CurrentInput][(int)CurrentOutput].Skip(count));
                        //ResetOutputs = false;
                    }
                    ComparisonPlotModel.comparisonModel.InvalidatePlot(true);
                }
            }
        }
    }

    public class ComparisonPlotModel
    {
        public ComparisonPlotModel()
        {
            this.scatterSeriesTarget = new ScatterSeries()
            {
                MarkerType = MarkerType.Cross,
                MarkerSize = 1,
                MarkerStrokeThickness = 0.5,
                MarkerStroke = OxyColors.LightGreen,
                MarkerFill = OxyColors.LightGreen,
                RenderInLegend = false,
            };
            this.scatterSeriesOutput = new ScatterSeries()
            {
                MarkerType = MarkerType.Circle,
                MarkerSize = 1,
                MarkerStrokeThickness = 0.5,
                MarkerStroke = OxyColors.Blue,
                MarkerFill = OxyColors.Blue,
                RenderInLegend = false,
            };

            this.comparisonModel = new PlotModel { Title = "Comparison" };
            this.comparisonModel.Series.Add(scatterSeriesTarget);
            this.comparisonModel.Series.Add(scatterSeriesOutput);
        }

        public ScatterSeries scatterSeriesTarget { get; set; }
        public ScatterSeries scatterSeriesOutput { get; set; }
        public PlotModel comparisonModel { get; private set; }
    }

}
