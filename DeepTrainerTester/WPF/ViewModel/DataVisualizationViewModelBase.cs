//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Common;
using DeepTrainerTester.Interfaces;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Threading;

namespace DeepTrainerTester.ViewModel
{
    public class DataVisualizationViewModelBase : NotifyPropertyChangedBase
    {
        public DataVisualizationViewModelBase()
        {
            this.components = new System.ComponentModel.Container();
            updateTimer = new DispatcherTimer();
            this.updateTimer.Tick += new System.EventHandler(this.PeriodicUpdate);
            updateTimer.Interval = TimeSpan.FromMilliseconds(50);
            updateTimer.Start();
        }

        protected System.ComponentModel.IContainer components;
        protected DispatcherTimer updateTimer;
        public Size DefaultSize { get; set; }

        public virtual EDataType DataType { get; }
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; } = new object();

        public virtual void PeriodicUpdate(object sender, EventArgs e) { }
        public virtual void UpdateWindow() { }
    }
}
