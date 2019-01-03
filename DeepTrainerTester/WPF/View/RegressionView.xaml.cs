//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Windows;
using System.Windows.Controls;
using DeepTrainerTester.Interfaces;
using DeepTrainerTester.Model;
using DeepTrainerTester.ViewModel;
using DevZest.Windows.Docking;

namespace DeepTrainerTester.View
{
    /// <summary>
    /// Interaction logic for ErrorsView.xaml
    /// </summary>
    partial class RegressionView : DockItem
    {
        public RegressionView(NeuralNetworkModel model)
        {
            InitializeComponent();
            DataContext = new Regression(App.Current.MainWindow.DataContext as IDataProvider, model);
        }
    }
}
