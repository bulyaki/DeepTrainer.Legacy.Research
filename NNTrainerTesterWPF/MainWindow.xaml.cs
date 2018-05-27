using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.ComponentModel;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading;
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
using Microsoft.Win32;
using NNTrainerLib;

namespace NNTrainerTesterWPF
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window, INotifyPropertyChanged
    {
        public MainWindow()
        {
            ViewModel = new NeuralNetworkModel();
            InitializeComponent();
            synchronizationContext = SynchronizationContext.Current;
            neuralNetworkParametersModel = new NeuralNetworkParametersModel(ref Parameters, ref Network);
            this.DataContext = ViewModel;
        }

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

        CancellationTokenSource cancellationTokenSource = new CancellationTokenSource();
        public NeuralNetworkModel ViewModel { get; set; }
        public NeuralNetworkParametersModel neuralNetworkParametersModel { get; set; }

        private readonly SynchronizationContext synchronizationContext;
        private DateTime previousTime = DateTime.Now;
        private DateTime kcpsPreviousTime = DateTime.Now;
        private string FileName = string.Empty;
        private uint currentOutput = 0;
        object mutex = new object();
        object mutex2 = new object();
        private NeuralNetwork Network;
        private NeuralNetworkParameters Parameters;
        private readonly BackgroundWorker worker = new BackgroundWorker();

        DateTime trainStartTime = DateTime.Now;

        NNTrainerLib.Matrix tempTargets;
        NNTrainerLib.Matrix tempOutputs;

        ConcurrentBag<Task> taskList = new ConcurrentBag<Task>();

        private void button_Click(object sender, RoutedEventArgs e)
        {
        }

        public void UpdateTextBox()
        {
            synchronizationContext.Post(new SendOrPostCallback((o) =>
            {
                textBlock2.Text = "Iteration = " + ViewModel.iteration.ToString() + ", Error = " + ViewModel.MeanSquareError.ToString("R") + "\r\n";
            }), null);
        }

        public async void UpdateUI(CancellationToken ct)
        {
            if (ct.IsCancellationRequested)
            {
                return;
            }

            synchronizationContext.Post(new SendOrPostCallback((o) =>
            {
                lock (mutex2)
                {
                    //errors.Series[0].Points.DataBindXY(iterationList, errorList);
                    //chart1.Series[0].Points.DataBindXY(targets, outputs);
                }
            }), null);
        }

        public void Initialize()
        {
            ViewModel.iteration = 0;
        }

        double Learn()
        {
            double error = 0;
            lock (mutex)
            {
                error = ViewModel.algorithm.Learn();
            }
            return error;
        }

        private void Button_Click_1(object sender, RoutedEventArgs e)
        {
            NeuralNetworkSettings settingsWindow = new NeuralNetworkSettings(neuralNetworkParametersModel);
            if (settingsWindow.ShowDialog() == true)
            {
                Network = settingsWindow.ViewModel.Network;
                Parameters = settingsWindow.ViewModel.Parameters;
            }
        }

        private void btnStartLearning_Click(object sender, RoutedEventArgs e)
        {
            kcpsPreviousTime = DateTime.Now;
            //ViewModel.ErrorList = new ObservableCollection<KeyValuePair<uint, double>>();
            //ViewModel.DataFitList = new ObservableCollection<KeyValuePair<double, double>>();

            if (neuralNetworkParametersModel.IsValid())
            {
                uint hardwareThreadCount = 1;

                switch (neuralNetworkParametersModel.SelectedAlgorithmEntry)
                {
                    case "Backpropagation":
                        {
                            ViewModel.algorithm = new Backpropagation(Network);
                            break;
                        }
                    case "Batch Backpropagation":
                        {
                            ViewModel.algorithm = new BatchBackpropagation(Network);
                            break;
                        }
                    case "Distributed Batch Backpropagation":
                        {
                            ViewModel.algorithm = new DistributedBatchBackpropagation(Network);
                            hardwareThreadCount = (ViewModel.algorithm as DistributedBatchBackpropagation).GetHardwareThreadCount();
                            break;
                        }
                    case "Resilient Propagation":
                        {
                            ViewModel.algorithm = new ResilientPropagation(Network);
                            break;
                        }
                    case "Distributed Resilient Propagation":
                        {
                            ViewModel.algorithm = new DistributedResilientPropagation(Network);
                            hardwareThreadCount = (ViewModel.algorithm as DistributedResilientPropagation).GetHardwareThreadCount();
                            break;
                        }
                }

                CancellationToken cancellationToken = cancellationTokenSource.Token;

                worker.DoWork += worker_DoWork;
                worker.RunWorkerCompleted += worker_RunWorkerCompleted;
                worker.ProgressChanged += Worker_ProgressChanged;
                worker.RunWorkerAsync();
            }
        }

        private void Worker_ProgressChanged(object sender, ProgressChangedEventArgs e)
        {
            
        }

        private void worker_DoWork(object sender, DoWorkEventArgs e)
        {
            for (ViewModel.iteration = 0; ViewModel.iteration < 100000; ViewModel.iteration++)
            {
                var timeNow = DateTime.Now;
                List<Task> tasks = new List<Task>();

                ViewModel.MeanSquareError = Learn();

                if ((DateTime.Now - kcpsPreviousTime) >= TimeSpan.FromMilliseconds(2000))
                {
                    ulong connections = ViewModel.algorithm.GetConnections();
                    ulong kcps = (ulong)connections / (ulong)(DateTime.Now - trainStartTime).TotalMilliseconds;

                    synchronizationContext.Post(new SendOrPostCallback((o) =>
                    {
                        textBlock1.Text = "kCpS = " + kcps.ToString();
                    }), null);
                    kcpsPreviousTime = DateTime.Now;
                }

#if DEBUG                
                if (ViewModel.iteration % 2 == 0)
#else
                if (ViewModel.iteration % 5 == 0)
#endif
                {
                    tempTargets = Network.GetTargets(currentOutput);
                    tempOutputs = Network.GetOutputs(currentOutput);
                    var tempDataFitList = new List<KeyValuePair<double, double>>();
                    for (uint i = 0; i < tempTargets.Columns; i++)
                    {
                        if (i % 55 == 0)
                        {
                            tempDataFitList.Add(new KeyValuePair<double, double>(tempTargets[0, i], tempOutputs[0, i]));
                        }
                    }

                    dataFit.Dispatcher.Invoke(new Action(() => {
                        lock (mutex2)
                        {
                            ViewModel.ErrorList.Add(new KeyValuePair<uint, double>(ViewModel.iteration, ViewModel.MeanSquareError));

                            //ViewModel.DataFitList.Clear();
                            //ViewModel.DataFitList.ReplaceAll(tempDataFitList);
                            ((LineSeries)dataFit.Series[0]).ItemsSource = tempDataFitList.ToArray();
                            ((LineSeries)dataFit.Series[0]).Refresh();
                        }
                    }));

                }
            }
        }

        private void worker_RunWorkerCompleted(object sender, RunWorkerCompletedEventArgs e)
        {
            //update ui once worker complete his work
        }
    }
}
