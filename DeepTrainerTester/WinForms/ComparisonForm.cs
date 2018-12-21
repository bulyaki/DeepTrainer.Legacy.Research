//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Linq;
using System.Threading;
using System.Windows.Forms;
using OxyPlot.WindowsForms;
using WeifenLuo.WinFormsUI.Docking;
using DeepTrainerTesterWinForms.Interfaces;
using DeepTrainer;
using OxyPlot.Series;
using OxyPlot;
using OxyPlot.Axes;
using DeepTrainerGui;

namespace DeepTrainerTesterWinForms
{
    public partial class ComparisonForm : DataVisualizationBase
    {
        private uint currentOutput = 0;
        public uint CurrentOutput { get { return currentOutput; } set { currentOutput = value; outputNumericUpDown.Value = value; } }
        private uint currentInput = 0;
        public uint CurrentInput { get { return currentInput; } set { currentInput = value; inputNumericUpDown.Value = value; } }
        public int HashCode { get { return (int)((object)this).GetHashCode(); } }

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

        private ScatterSeries scatterSeriesTarget = new ScatterSeries();
        private ScatterSeries scatterSeriesOutput = new ScatterSeries();
        private PlotModel comparisonModel = new PlotModel();
        private bool ResetOutputs = true;
        public override void Initialize()
        {
            base.Initialize();
            CurrentOutput = 0;
            outputNumericUpDown.Value = 0;
            inputNumericUpDown.Value = 0;
            Text = "Output-Target comparison";
            updateTimer.Start();
        }

        public ComparisonForm(IDataProvider dataProvider, NeuralNetworkParameters parameters)
        {
            InitializeComponent();
            //DeepTrainerGuiMainForm.DockPanelSuiteTheme.Apply(this.DockPanel);
            Initialize();
            this.DataProvider = dataProvider;
            this.parameters = parameters;
            var xAxis = new LinearAxis
            {
                Position = AxisPosition.Bottom,
                IntervalLength = 75,
                MajorGridlineStyle = LineStyle.Dot,
                MinorGridlineStyle = LineStyle.None,
            };

            var xAxis2 = new LinearAxis
            {
                Position = AxisPosition.Bottom,
                IntervalLength = 75,
                MajorGridlineStyle = LineStyle.Dot,
                MinorGridlineStyle = LineStyle.None,
            };

            var yAxis = new LinearAxis
            {
                Position = AxisPosition.Left,
                MajorGridlineStyle = LineStyle.Dot,
                MinorGridlineStyle = LineStyle.None
            };

            var yAxis2 = new LinearAxis
            {
                Position = AxisPosition.Left,
                MajorGridlineStyle = LineStyle.Dot,
                MinorGridlineStyle = LineStyle.None
            };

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
            this.comparisonModel = new PlotModel();
            //this.comparisonModel.Axes.Add(xAxis);
            //this.comparisonModel.Axes.Add(yAxis);
            this.comparisonModel.Series.Add(scatterSeriesTarget);
//            this.comparisonModel.Axes.Add(xAxis2);
//            this.comparisonModel.Axes.Add(yAxis2);
            this.comparisonModel.Series.Add(scatterSeriesOutput);
            this.plotView.Model = comparisonModel;

            DataProvider?.ResetData();
        }

        public override void PeriodicUpdate(object sender, EventArgs e)
        {
            if (Monitor.TryEnter(DataProvider.SharedProviderMutex, 100))
            {
                try
                {
                    updateTimer.Enabled = false;

                    var data = DataProvider?.GetData(dataType);
                    if (data != null)
                    {
                        Tuple<List<List<List<ScatterPoint>>>, NeuralNetworkParameters> tuple = data as Tuple<List<List<List<ScatterPoint>>>, NeuralNetworkParameters>;
                        if (tuple != null)
                        {
                            comparisonPoints = tuple.Item1;
                            parameters = tuple.Item2;
                            UpdateWindow();
                        }
                    }
                }
                finally
                {
                    updateTimer.Enabled = true;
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
                    scatterSeriesTarget.Points.Clear();
                    scatterSeriesOutput.Points.Clear();
                    int count = comparisonPoints[(int)CurrentInput][(int)CurrentOutput].Count / 2;
                    scatterSeriesTarget.Points.AddRange(comparisonPoints[(int)CurrentInput][(int)CurrentOutput].Take(count));
                    if (ResetOutputs)
                    {
                        scatterSeriesOutput.Points.AddRange(comparisonPoints[(int)CurrentInput][(int)CurrentOutput].Skip(count));
                    }
                    //this.comparisonModel.Series.Clear();
                    //this.comparisonModel.Series.Add(scatterSeriesTarget);
                    //this.comparisonModel.Series.Add(scatterSeriesOutput);
                    //plotView.Model = this.comparisonModel;
                    comparisonModel.InvalidatePlot(true);
                }
            }
        }

        private void outputNumericUpDown_ValueChanged(object sender, EventArgs e)
        {
            var maxOutputs = parameters.GetOutputCount();
            if (outputNumericUpDown.Value >= maxOutputs) outputNumericUpDown.Value = maxOutputs - 1;
            if (outputNumericUpDown.Value < 0) outputNumericUpDown.Value = 0;
            CurrentOutput = (uint)outputNumericUpDown.Value;
            DataProvider?.ResetData();
        }

        private void inputNumericUpDown_ValueChanged(object sender, EventArgs e)
        {
            var maxInputs = parameters.GetInputCount();
            if (inputNumericUpDown.Value >= maxInputs) inputNumericUpDown.Value = maxInputs - 1;
            if (inputNumericUpDown.Value < 0) inputNumericUpDown.Value = 0;
            CurrentInput = (uint)inputNumericUpDown.Value;
            ResetOutputs = true;
            DataProvider?.ResetData();
        }
    }
}
