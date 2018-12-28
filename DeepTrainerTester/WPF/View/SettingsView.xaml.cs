using System;
using System.Windows;
using System.Windows.Controls;
using DevZest.Windows.Docking;
using Microsoft.Win32;

namespace DeepTrainerTester.View
{
    /// <summary>
    /// Interaction logic for ErrorsView.xaml
    /// </summary>
    partial class SettingsView
    {
        public SettingsView()
        {
            InitializeComponent();
            DataContext = new ViewModel.Settings(new Model.NeuralNetworkModel());
        }
    }
}
