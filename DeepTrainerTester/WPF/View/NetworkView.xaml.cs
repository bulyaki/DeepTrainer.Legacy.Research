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
    partial class NetworkView : DockItem
    {
        public NetworkView(NeuralNetworkModel model)
        {
            InitializeComponent();
            DataContext = new Errors(App.Current.MainWindow.DataContext as IDataProvider, model);
        }
    }
}
