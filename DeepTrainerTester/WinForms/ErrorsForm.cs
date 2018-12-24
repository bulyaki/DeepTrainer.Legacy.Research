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
using DeepTrainer.Disposable;
using OxyPlot.Annotations;
using OxyPlot.Axes;
using OxyPlot.Series;
using OxyPlot;
using DeepTrainerGui;

namespace DeepTrainerTesterWinForms
{
    public partial class ErrorsForm : DataVisualizationBase, IDataConsumer
    {
        private object mutex = new object();
        private uint currentOutput = 0;
        private NeuralNetworkParameters parameters = null;
        public int HashCode { get { return (int)((object)this).GetHashCode(); } }
        private LineSeries lineSeries = new LineSeries();
        private PlotModel errorsModel = new PlotModel();
        #region Data shared from learn thread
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
            Text = "Mean Squared Error";
            updateTimer.Start();
        }

        public ErrorsForm(IDataProvider dataProvider, NeuralNetworkParameters parameters)
        {
            InitializeComponent();
            Initialize();
            this.DataProvider = dataProvider;
            this.parameters = parameters;
            this.lineSeries = new LineSeries()
            {
                Title = "Mean Squared Error",
                MarkerType = MarkerType.Diamond,
                MarkerSize = 0.5,
                MarkerStrokeThickness = 0,
                RenderInLegend = false,
            };
            this.errorsModel = new PlotModel();
            this.errorsModel.Series.Add(lineSeries);
            this.plotView.Model = errorsModel;
            //DeepTrainerGuiMainForm.DockPanelSuiteTheme.Apply(this.DockPanel);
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
                        var tuple = data as Tuple<uint, double>;
                        if (tuple != null)
                        {
                            lineSeries.Points.Add(new DataPoint(tuple.Item1, tuple.Item2));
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
            errorsModel.InvalidatePlot(true);
        }
    }
}
