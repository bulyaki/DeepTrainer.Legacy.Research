//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTesterWinForms.Interfaces;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using DeepTrainer;
using WeifenLuo.WinFormsUI.Docking;
using System.Drawing;

namespace DeepTrainerTesterWinForms
{
    public class DockWindowFactory
    {
        public static DataVisualizationBase Create(EDataType dataType, IDataProvider dataProvider, NeuralNetworkParameters parameters, NeuralNetwork network)
        {
            switch (dataType)
            {
                default:
                case EDataType.TargetOutputRegression:
                    return new RegressionForm(dataProvider, parameters);
                case EDataType.InputOutputGraph:
                    return new ComparisonForm(dataProvider, parameters);
                case EDataType.ErrorHistory:
                    return new ErrorsForm(dataProvider, parameters);
                case EDataType.LayerParameterMatrix:
                    return new LayerParameterVisualizationForm(dataProvider, parameters, network);
            }
        }
    }
}
