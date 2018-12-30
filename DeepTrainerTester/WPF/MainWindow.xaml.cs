//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Model;
using DeepTrainerTester.ViewModel;
using DevZest.Windows.Docking;
using System;
using System.Windows;

namespace DeepTrainerTester
{           
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        public MainWindow()
        {
            var model = new NeuralNetworkModel();
            var viewModel = new Main(model);
            DataContext = viewModel;
            InitializeComponent();
            viewModel.mainDockControl = dockControl;
        }

        private void SaveLayout_Click(object sender, RoutedEventArgs e)
        {

        }

        private void LoadLayout_Click(object sender, RoutedEventArgs e)
        {

        }

        private void Theme_Click(object sender, RoutedEventArgs e)
        {

        }

        private void OnActiveItemChanged(object sender, EventArgs e)
        {

        }

        private void OnDockItemStateChanged(object sender, DevZest.Windows.Docking.DockItemStateEventArgs e)
        {

        }

        private void OnDockItemStateChanging(object sender, DevZest.Windows.Docking.DockItemStateEventArgs e)
        {

        }

        private void OnFocusedItemChanged(object sender, EventArgs e)
        {

        }

        private void MenuItem_Click(object sender, RoutedEventArgs e)
        {

        }

        private void OnActiveDocumentChanged(object sender, EventArgs e)
        {

        }

        private void Window_Loaded(object sender, RoutedEventArgs e)
        {
            var model = new NeuralNetworkModel();
            (DataContext as ViewModel.Main).settingsView = new View.SettingsView((DataContext as ViewModel.Main).neuralNetworkModel);
            (DataContext as ViewModel.Main).settingsView.Show((DataContext as ViewModel.Main).mainDockControl, DockPosition.Top);
        }
    }
}
