using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using OxyPlot.Series;

namespace DeepTrainerTesterWPF
{
    public delegate void RegressionDataReadyEventHandler(object sender, RegressionDataReadyEventArgs e);
    public delegate void MeanSquaredErrorDataReadyEventHandler(object sender, MeanSquaredErrorDataReadyEventArgs e);
    public delegate void NextMeanSquaredErrorDataReadyEventHandler(object sender, NextMeanSquaredErrorDataReadyEventArgs e);
    public class RegressionDataReadyEventArgs : EventArgs
    {
        public RegressionDataReadyEventArgs(List<ScatterPoint> data)
            : base()
        {
            XYData = data;
        }
        public List<ScatterPoint> XYData;
    }

    public class MeanSquaredErrorDataReadyEventArgs : EventArgs
    {
        public MeanSquaredErrorDataReadyEventArgs(List<float> errors)
            : base()
        {
            ErrorData = errors;
        }
        public List<float> ErrorData;
    }

    public class NextMeanSquaredErrorDataReadyEventArgs : EventArgs
    {
        public NextMeanSquaredErrorDataReadyEventArgs(uint iteration, float error)
            : base()
        {
            ErrorData = error;
            Iteration = iteration;
        }
        public uint Iteration;
        public float ErrorData;
    }

}
