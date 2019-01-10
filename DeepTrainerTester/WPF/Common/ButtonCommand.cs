//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTester.Common
{
    public enum ButtonCommand : byte
    {
        LoadCSV,
        LoadNNS,
        SaveNNS,
        StartLearning,
        PauseLearning,
        StopLearning,
        ShowRegression,
        ShowErrors,
        ShowComparison,
        ShowParameterMatrix,
        ShowNetworkView,
        StartPoly1500,
        StartPoly15000,
        StartSin3600,
        StartSinx_per_x3600,
        StartSpiral2200,
        StartHotRolling7,
        StartHotRolling21
    }
}
