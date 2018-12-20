//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTesterWinForms.Interfaces;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using WeifenLuo.WinFormsUI.Docking;

namespace DeepTrainerTesterWinForms
{
    public class DataVisualizationBase : DockContent, IDataConsumer
    {
        public virtual void Initialize()
        {
            this.components = new System.ComponentModel.Container();
            updateTimer = new System.Windows.Forms.Timer(this.components);
            this.SuspendLayout();
            this.updateTimer.Tick += new System.EventHandler(this.PeriodicUpdate);
            this.ClientSize = new System.Drawing.Size(395, 174);
            this.Font = new System.Drawing.Font("Microsoft Sans Serif", 7F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.Name = "DataVisualizationBase";

            this.ResumeLayout(false);
            updateTimer.Interval = 100;
            DockPanel = new DockPanel();
            DockPanel.DocumentStyle = DocumentStyle.DockingMdi;
        }

        protected System.ComponentModel.IContainer components;
        protected System.Windows.Forms.Timer updateTimer;
        public Size DefaultSize { get; set; }

        public EDataType DataType { get; }
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; }

        public virtual void PeriodicUpdate(object sender, EventArgs e) { }
        public virtual void UpdateWindow() { }

        protected override void OnFormClosing(FormClosingEventArgs e)
        {
            updateTimer.Stop();
            base.OnFormClosing(e);
        }
    }
}
