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
using System.Windows.Forms.DataVisualization.Charting;
using WeifenLuo.WinFormsUI.Docking;
using DeepTrainerTesterWinForms.Interfaces;
using DeepTrainer;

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

        public override void Initialize()
        {
            base.Initialize();
            CurrentOutput = 0;
            numericUpDown1.Value = 0;
            chart1.Series.First().ChartType = SeriesChartType.FastPoint;
            chart1.Series.First().MarkerStyle = MarkerStyle.Circle;
            chart1.Series.First().LabelFormat = "{0.00}";
            chart1.ChartAreas[0].AxisX.LabelStyle.Format = "{0.00}";
            chart1.ChartAreas[0].AxisX.LabelAutoFitStyle = LabelAutoFitStyles.WordWrap | LabelAutoFitStyles.LabelsAngleStep45 | LabelAutoFitStyles.DecreaseFont;
            chart1.Legends.Clear();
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
                chart1.Series.First().Points.DataBindXY(targets[(int)CurrentOutput], outputs[(int)CurrentOutput]);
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
