using Microsoft.Win32;
using System;
using System.Collections.Generic;
using System.ComponentModel;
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
            ViewModel = viewModel;
            InitializeComponent();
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

        private void button_Click(object sender, RoutedEventArgs e)
        {
            Application.Current.Dispatcher.Invoke(new Action(() =>
            {
                var neurons = new List<uint>();
                neurons.Add((uint)UpDownLayerInput.Value.Value);
                if (UpDownLayer1.Visibility == Visibility.Visible) neurons.Add((uint)UpDownLayer1.Value.Value);
                if (UpDownLayer2.Visibility == Visibility.Visible) neurons.Add((uint)UpDownLayer2.Value.Value);
                if (UpDownLayer3.Visibility == Visibility.Visible) neurons.Add((uint)UpDownLayer3.Value.Value);
                if (UpDownLayer4.Visibility == Visibility.Visible) neurons.Add((uint)UpDownLayer4.Value.Value);
                if (UpDownLayer5.Visibility == Visibility.Visible) neurons.Add((uint)UpDownLayer5.Value.Value);
                if (UpDownLayer6.Visibility == Visibility.Visible) neurons.Add((uint)UpDownLayer6.Value.Value);
                if (UpDownLayer7.Visibility == Visibility.Visible) neurons.Add((uint)UpDownLayer7.Value.Value);
                if (UpDownLayer8.Visibility == Visibility.Visible) neurons.Add((uint)UpDownLayer8.Value.Value);
                neurons.Add((uint)UpDownLayerOutput.Value.Value);
                ViewModel.InitializeNetwork(neurons);
            }));

            DialogResult = true;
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
                    ViewModel.FileName = dlg.FileName;
                }));
            }
        }

    }
}
