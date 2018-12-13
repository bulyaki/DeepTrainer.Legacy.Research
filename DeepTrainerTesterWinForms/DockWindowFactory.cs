//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTesterWinForms.Interfaces;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterWinForms
{
    public class DockWindowFactory
    {
        public static DataVisualizationBase Create(EDataType dataType, IDataProvider dataProvider)
        {
            switch (dataType)
            {
                default:
                case EDataType.TargetOutputRegression:
                    return new RegressionForm(dataProvider);
                case EDataType.ErrorHistory:
                    return new ErrorsForm(dataProvider);
            }
        }
    }
}
