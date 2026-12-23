//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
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
            Closing += async (sender, args) =>
            {
                if (!viewModel.IsLearning) return;
                args.Cancel = true;
                await viewModel.StopTraining();
                await Dispatcher.InvokeAsync(Close);
            };
        }

        private void Window_Loaded(object sender, RoutedEventArgs e)
        {
            var main = (Main)DataContext;
            main.settingsView = new View.SettingsView(main.neuralNetworkModel);
            main.settingsView.Show(main.mainDockControl, DockPosition.Top);
        }
    }
}
