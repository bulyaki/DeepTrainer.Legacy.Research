//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Interfaces;
using DeepTrainer.StaticGraph.Disposable;

namespace DeepTrainerTester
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
