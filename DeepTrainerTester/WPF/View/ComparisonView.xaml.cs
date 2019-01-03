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
    partial class ComparisonView : DockItem
    {
        public ComparisonView(NeuralNetworkModel model)
        {
            InitializeComponent();
            DataContext = new Comparison(App.Current.MainWindow.DataContext as IDataProvider, model);
        }
    }
}
