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

        private void btnLoadCSV_Click(object sender, RoutedEventArgs e)
        {
            OpenFileDialog dlg = new OpenFileDialog();
            dlg.RestoreDirectory = true;
            dlg.Title = "Browse CSV Files";
            dlg.CheckFileExists = true;
            dlg.CheckPathExists = true;
            dlg.DefaultExt = "csv";
            dlg.Filter = "CSV files (*.csv)|*.csv|All files (*.*)|*.*";
            dlg.FilterIndex = 1;
            dlg.RestoreDirectory = true;
            dlg.ReadOnlyChecked = true;
            dlg.ShowReadOnly = true;
            if (dlg.ShowDialog() == true)
            {
                Application.Current.Dispatcher.Invoke(new Action(() =>
                {
                    //ViewModel.FileName = dlg.FileName;
                }));
            }
        }

        private void btnCancel_Click(object sender, RoutedEventArgs e)
        {
            //DialogResult = false;
        }

        private void btnApply_Click(object sender, RoutedEventArgs e)
        {
            //if (File.Exists(ViewModel.FileName))
            //{
            //    ViewModel.UpdateNetwork();
            //    DialogResult = true;
            //}
        }

    }
}
