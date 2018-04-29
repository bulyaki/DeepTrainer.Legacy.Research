using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.DataVisualization.Charting;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;

namespace NNTrainerTesterWPF
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window, INotifyPropertyChanged
    {
        public MainWindow()
        {
            InitializeComponent();
            LoadLineChartData();
        }

        #region INotifyPropertyChanged implementation
        public event PropertyChangedEventHandler PropertyChanged;
        ConcurrentBag<Task> taskList = new ConcurrentBag<Task>();
        public void OnPropertyChanged([CallerMemberName] String propertyName = "")
        {
            if (PropertyChanged != null)
            {
                PropertyChanged(this, new PropertyChangedEventArgs(propertyName));
            }
        }

        private void TriggerUpDownVisiblePropertyChanged()
        {
            OnPropertyChanged("UpDownLayer1Visible");
            OnPropertyChanged("UpDownLayer2Visible");
            OnPropertyChanged("UpDownLayer3Visible");
            OnPropertyChanged("UpDownLayer4Visible");
            OnPropertyChanged("UpDownLayer5Visible");
            OnPropertyChanged("UpDownLayer6Visible");
            OnPropertyChanged("UpDownLayer7Visible");
            OnPropertyChanged("UpDownLayer8Visible");
        }

        private void TriggerUpDownMaxValuePropertyChanged()
        {
            OnPropertyChanged("UpDownLayerInputMaxValue");
            OnPropertyChanged("UpDownLayerOutputMaxValue");
        }

        #endregion // INotifyPropertyChanged implementation

        private uint _sliderValue = 2;
        public uint SliderValue {
            get { return _sliderValue; }
            set
            {
                _sliderValue = value;
                OnPropertyChanged();
                TriggerUpDownVisiblePropertyChanged();
            }
        }
        private uint _inputOutputSum = 6;
        private Visibility _upDownLayer1Visible;
        private Visibility _upDownLayer2Visible;
        private Visibility _upDownLayer3Visible;
        private Visibility _upDownLayer4Visible;
        private Visibility _upDownLayer5Visible;
        private Visibility _upDownLayer6Visible;
        private Visibility _upDownLayer7Visible;
        private Visibility _upDownLayer8Visible;

        private uint _upDownLayerInputValue = 5;
        private uint _upDownLayerOutputValue = 1;
        
        public uint UpDownLayerInputValue { get { return _upDownLayerInputValue; } set { _upDownLayerInputValue = value; _upDownLayerOutputValue = _inputOutputSum - _upDownLayerInputValue; OnPropertyChanged(); OnPropertyChanged("UpDownLayerOutputValue"); TriggerUpDownMaxValuePropertyChanged(); } }
        public uint UpDownLayerOutputValue { get { return _upDownLayerOutputValue; } set { _upDownLayerOutputValue = value; _upDownLayerInputValue = _inputOutputSum - _upDownLayerOutputValue; OnPropertyChanged(); OnPropertyChanged("UpDownLayerInputValue"); TriggerUpDownMaxValuePropertyChanged(); } }

        public uint UpDownLayerOutputMaxValue { get { return _inputOutputSum - _upDownLayerInputValue; } }
        public uint UpDownLayerInputMaxValue { get { return _inputOutputSum - _upDownLayerOutputValue; } }

        public Visibility UpDownLayer1Visible { get { if (_sliderValue >= 1) _upDownLayer1Visible = Visibility.Visible; else _upDownLayer1Visible = Visibility.Hidden; return _upDownLayer1Visible; } set { _upDownLayer1Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer2Visible { get { if (_sliderValue >= 2) _upDownLayer2Visible = Visibility.Visible; else _upDownLayer2Visible = Visibility.Hidden; return _upDownLayer2Visible; } set { _upDownLayer2Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer3Visible { get { if (_sliderValue >= 3) _upDownLayer3Visible = Visibility.Visible; else _upDownLayer3Visible = Visibility.Hidden; return _upDownLayer3Visible; } set { _upDownLayer3Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer4Visible { get { if (_sliderValue >= 4) _upDownLayer4Visible = Visibility.Visible; else _upDownLayer4Visible = Visibility.Hidden; return _upDownLayer4Visible; } set { _upDownLayer4Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer5Visible { get { if (_sliderValue >= 5) _upDownLayer5Visible = Visibility.Visible; else _upDownLayer5Visible = Visibility.Hidden; return _upDownLayer5Visible; } set { _upDownLayer5Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer6Visible { get { if (_sliderValue >= 6) _upDownLayer6Visible = Visibility.Visible; else _upDownLayer6Visible = Visibility.Hidden; return _upDownLayer6Visible; } set { _upDownLayer6Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer7Visible { get { if (_sliderValue >= 7) _upDownLayer7Visible = Visibility.Visible; else _upDownLayer7Visible = Visibility.Hidden; return _upDownLayer7Visible; } set { _upDownLayer7Visible = value; OnPropertyChanged(); } }
        public Visibility UpDownLayer8Visible { get { if (_sliderValue >= 8) _upDownLayer8Visible = Visibility.Visible; else _upDownLayer8Visible = Visibility.Hidden; return _upDownLayer8Visible; } set { _upDownLayer8Visible = value; OnPropertyChanged(); } }

        private void LoadLineChartData()
        {
            ((LineSeries)errors.Series[0]).ItemsSource =
                new KeyValuePair<double, double>[]{
                new KeyValuePair<double, double>(0.1, 0.111),
                new KeyValuePair<double, double>(0.2, 0.444),
                new KeyValuePair<double, double>(0.3, 0.777),
                new KeyValuePair<double, double>(0.4, 0.2),
                new KeyValuePair<double, double>(0.5, 0.6) };
        }
    }
}
