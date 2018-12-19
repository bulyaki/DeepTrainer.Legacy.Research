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

namespace DeepTrainerTesterWinForms
{
    public partial class RegressionForm : DataVisualizationBase, IDataConsumer
    {
        private uint currentOutput = 0;
        public uint CurrentOutput { get { return currentOutput; } set { currentOutput = value; numericUpDown1.Value = value; } }
        public int HashCode { get { return (int)((object)this).GetHashCode(); } }

        #region Data shared from learn thread
        private List<List<double>> targets = new List<List<double>>();
        private List<List<double>> outputs = new List<List<double>>();
        private NeuralNetworkParameters parameters = null;
        #endregion //Data shared from learn thread

        #region IDataConsumer implementation
        private EDataType dataType = EDataType.TargetOutputRegression;
        public EDataType DataType { get { return dataType; } }
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; } = new object();
        #endregion

        private ScatterSeries scatterSeries = new ScatterSeries();
        private PlotModel regressionModel = new PlotModel();

        public override void Initialize()
        {
            base.Initialize();
            CurrentOutput = 0;
            numericUpDown1.Value = 0;
            Text = "Output-Target Regression";
            updateTimer.Start();
        }

        public RegressionForm(IDataProvider dataProvider, NeuralNetworkParameters parameters)
        {
            InitializeComponent();
            Initialize();
            this.DataProvider = dataProvider;
            this.parameters = parameters;
            DataProvider?.ResetData();
            this.scatterSeries = new ScatterSeries()
            {
                Title = "Regression",
                MarkerType = MarkerType.Circle,
                MarkerSize = 1,
                MarkerStrokeThickness = 0,
                RenderInLegend = false,
            };
            this.regressionModel = new PlotModel();
            this.regressionModel.Series.Add(scatterSeries);
            this.plotView.Model = regressionModel;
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
                        Tuple<List<List<double>>, List<List<double>>, NeuralNetworkParameters> tuple = data as Tuple<List<List<double>>, List<List<double>>, NeuralNetworkParameters>;
                        if (tuple != null)
                        {
                            targets = tuple.Item1;
                            outputs = tuple.Item2;
                            parameters = tuple.Item3;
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
            if (CurrentOutput < targets.Count && CurrentOutput < outputs.Count)
            {
                scatterSeries.Points.Clear();
                scatterSeries.Points.AddRange(targets[(int)CurrentOutput].Zip(outputs[(int)CurrentOutput], (a, b) => new ScatterPoint(a, b)));
                regressionModel.InvalidatePlot(true);
            }
        }

        private void numericUpDown1_ValueChanged(object sender, EventArgs e)
        {
            var maxOutputs = parameters.GetOutputCount();
            if (numericUpDown1.Value >= maxOutputs) numericUpDown1.Value = maxOutputs - 1;
            if (numericUpDown1.Value < 0) numericUpDown1.Value = 0;
            CurrentOutput = (uint)numericUpDown1.Value;
            DataProvider?.ResetData();
        }
    }
}
