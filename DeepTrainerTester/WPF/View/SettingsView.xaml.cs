//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Windows;
using System.Windows.Controls;
using DeepTrainerTester.Model;
using DevZest.Windows.Docking;
using Microsoft.Win32;

namespace DeepTrainerTester.View
{
    /// <summary>
    /// Interaction logic for ErrorsView.xaml
    /// </summary>
    partial class SettingsView
    {
        public SettingsView(NeuralNetworkModel model)
        {
            InitializeComponent();
            DataContext = new ViewModel.Settings(model);
        }

        private void DockItem_Closing(object sender, System.ComponentModel.CancelEventArgs e)
        {
            e.Cancel = true;
        }
    }
}
