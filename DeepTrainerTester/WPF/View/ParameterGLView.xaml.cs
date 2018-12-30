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
    partial class ParameterGLView : DockItem
    {
        public ParameterGLView(NeuralNetworkModel model)
        {
            InitializeComponent();
            DataContext = new ParameterGL(App.Current.MainWindow.DataContext as IDataProvider, this.openGLControl, model);
        }
    }
}
