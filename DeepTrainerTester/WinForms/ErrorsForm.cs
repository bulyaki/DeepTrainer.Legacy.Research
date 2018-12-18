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
    public partial class ErrorsForm : DataVisualizationBase, IDataConsumer
    {
        private object mutex = new object();
        private uint currentOutput = 0;
        private NeuralNetworkParameters parameters = null;
        public int HashCode { get { return (int)((object)this).GetHashCode(); } }

        #region Data shared from learn thread
        List<double> errorList = new List<double>();
        List<uint> iterationList = new List<uint>();
        #endregion //Data shared from learn thread

        #region IDataConsumer implementation
        private EDataType dataType = EDataType.ErrorHistory;
        public EDataType DataType { get { return dataType; } }
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; } = new object();
        #endregion

        public override void Initialize()
        {
            base.Initialize();
            chart.Series.First().ChartType = SeriesChartType.FastLine;
            chart.Series.First().MarkerStyle = MarkerStyle.Circle;
            chart.Legends.Clear();
            Text = "Mean Squared Error";
            updateTimer.Start();
        }

        public ErrorsForm(IDataProvider dataProvider, NeuralNetworkParameters parameters)
        {
            InitializeComponent();
            Initialize();
            this.DataProvider = dataProvider;
            this.parameters = parameters;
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
                        Tuple<List<uint>, List<double>> tuple = data as Tuple<List<uint>, List<double>>; ;
                        if (data != null)
                        {
                            iterationList = tuple.Item1;
                            errorList = tuple.Item2;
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
            chart.Series.First().Points.DataBindXY(iterationList, errorList);
            chart.DataBind();
        }

    }
}
