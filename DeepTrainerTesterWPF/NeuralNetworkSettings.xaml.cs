using DeepTrainerTesterWPF.ViewModel.Network;
using Microsoft.Win32;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.IO;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace DeepTrainerTesterWPF
{
    /// <summary>
    /// Interaction logic for NeuralNetworkSettings.xaml
    /// </summary>
    public partial class NeuralNetworkSettings : Window, INotifyPropertyChanged
    {
        public NeuralNetworkSettings(NeuralNetworkParametersViewModel viewModel)
        {
            InitializeComponent();
            ViewModel = viewModel;
            this.DataContext = ViewModel;
        }

        public NeuralNetworkParametersViewModel ViewModel { get; set; }

        #region INotifyPropertyChanged
        public event PropertyChangedEventHandler PropertyChanged;
        public void OnPropertyChanged([CallerMemberName] String propertyName = "")
        {
            if (PropertyChanged != null)
            {
                PropertyChanged(this, new PropertyChangedEventArgs(propertyName));
            }
        }
        #endregion // INotifyPropertyChanged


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
                    ViewModel.FileName = dlg.FileName;
                }));
            }
        }

        private void btnCancel_Click(object sender, RoutedEventArgs e)
        {
            DialogResult = false;
        }

        private void btnApply_Click(object sender, RoutedEventArgs e)
        {
            if (File.Exists(ViewModel.FileName))
            {
                ViewModel.UpdateNetwork();
                DialogResult = true;
            }
        }
    }
}
