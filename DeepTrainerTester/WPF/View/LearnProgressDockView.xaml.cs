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
using OxyPlot.Series;
using DeepTrainer;
using DeepTrainerTesterWPF.ViewModel;
using DeepTrainerTesterWPF.ViewModel.Network;

namespace DeepTrainerTesterWPF.View
{
    /// <summary>
    /// Interaction logic for SampleDockWindowView.xaml
    /// </summary>
    public partial class LearnProgressDockView : UserControl, INotifyPropertyChanged
    {
        public LearnProgressDockView()
        {
            ViewModel = new NeuralNetworkModel();
            InitializeComponent();
            synchronizationContext = SynchronizationContext.Current;
            neuralNetworkParametersModel = new NeuralNetworkParametersViewModel(ref Parameters, ref Network);
            this.DataContext = ViewModel;
        }

        RegressionDockView RegressionView;
        ErrorsDockView ErrorView;
        CancellationTokenSource cancellationTokenSource = new CancellationTokenSource();
        public NeuralNetworkModel ViewModel { get; set; }
        public NeuralNetworkParametersViewModel neuralNetworkParametersModel { get; set; }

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
        private readonly Guid _projectId = Guid.NewGuid();
        public Guid ProjectId { get { return _projectId; } }

        DateTime trainStartTime = DateTime.Now;

        DeepTrainer.Matrix tempTargets;
        DeepTrainer.Matrix tempOutputs;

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

        double Learn()
        {
            double error = 0;
            lock (mutex)
            {
                error = ViewModel.algorithm.Learn();
            }
            return error;
        }

        public void Initialize()
        {
            ViewModel.iteration = 0;
        }

        private void Button_Click_1(object sender, RoutedEventArgs e)
        {
            NeuralNetworkSettings settingsWindow = new NeuralNetworkSettings(neuralNetworkParametersModel);
            
            if (settingsWindow.ShowDialog() == true)
            {
                ViewModel.network = settingsWindow.ViewModel.NeuralNetwork;
                ViewModel.parameters = settingsWindow.ViewModel.Parameters;
                ViewModel.neuronCounts = settingsWindow.ViewModel.Neurons;

                Network = settingsWindow.ViewModel.NeuralNetwork;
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
                worker.WorkerReportsProgress = true;
                worker.DoWork += worker_DoWork;
                worker.RunWorkerCompleted += worker_RunWorkerCompleted;
                worker.ProgressChanged += Worker_ProgressChanged;
                worker.RunWorkerAsync();
            }
        }

        private void Worker_ProgressChanged(object sender, ProgressChangedEventArgs e)
        {
            ProgressPercent = e.ProgressPercentage;
        }

        private double _progressPercent = 0.0;
        public double ProgressPercent { get { return _progressPercent; } set { _progressPercent = value; OnPropertyChanged(); } }

        private void worker_DoWork(object sender, DoWorkEventArgs e)
        {
            for (ViewModel.iteration = 0; ViewModel.iteration < ViewModel.Iterations; ViewModel.iteration++)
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
                    tempTargets = Network.GetTargets(ViewModel.SelectedOutput - 1);
                    tempOutputs = Network.GetOutputs(ViewModel.SelectedOutput - 1);

                    var tempDataFitList = new List<ScatterPoint>();
                    for (uint i = 0; i < tempTargets.Columns; i++)
                    {
                        tempDataFitList.Add(new OxyPlot.Series.ScatterPoint(tempTargets[0, i], tempOutputs[0, i]));
                    }

                    this.Dispatcher.Invoke(new Action(() => {
                        lock (mutex2)
                        {
                            OnRegressionDataReady(tempDataFitList);
                            ((OxyPlot.Series.LineSeries)ViewModel.ErrorsModel.errorsModel.Series[0]).Points.Add(new OxyPlot.DataPoint(ViewModel.iteration, ViewModel.MeanSquareError));
                            ViewModel.ErrorsModel.errorsModel.InvalidatePlot(true);

                            //OnMeanSquaredErrorDataReady(ViewModel.ErrorList.Select(a => (float)a.Value).ToList());
                            //OnNextMeanSquaredErrorDataReady(ViewModel.iteration, (float)ViewModel.MeanSquareError);

                            ((OxyPlot.Series.ScatterSeries)ViewModel.DataFitModel.dataFitModel.Series[0]).Points.Clear();
                            ((OxyPlot.Series.ScatterSeries)ViewModel.DataFitModel.dataFitModel.Series[0]).Points.AddRange(tempDataFitList);
                            ViewModel.DataFitModel.dataFitModel.InvalidatePlot(true);
                            //ViewModel.DataFitModel.dataFitModel.InvalidatePlot(true);
                            //((ScatterSeries)dataFit.Series[0]).ItemsSource = tempDataFitList.ToArray();
                            //((ScatterSeries)dataFit.Series[0]).Refresh();
                        }
                    }));
                }

                worker.ReportProgress((int)(ViewModel.iteration / ViewModel.Iterations));
            }
        }

        public event RegressionDataReadyEventHandler RegressionDataReady;

        private void OnRegressionDataReady(List<ScatterPoint> data)
        {
            if (RegressionDataReady != null)
            {
                RegressionDataReady(this, new RegressionDataReadyEventArgs(data));
            }
        }

        public event MeanSquaredErrorDataReadyEventHandler MeanSquaredErrorDataReady;

        private void OnMeanSquaredErrorDataReady(List<float> errors)
        {
            if (MeanSquaredErrorDataReady != null)
            {
                MeanSquaredErrorDataReady(this, new MeanSquaredErrorDataReadyEventArgs(errors));
            }
        }

        public event NextMeanSquaredErrorDataReadyEventHandler NextMeanSquaredErrorDataReady;

        private void OnNextMeanSquaredErrorDataReady(uint iteration, float error)
        {
            if (NextMeanSquaredErrorDataReady != null)
            {
                NextMeanSquaredErrorDataReady(this, new NextMeanSquaredErrorDataReadyEventArgs(iteration, error));
            }
        }

        private void worker_RunWorkerCompleted(object sender, RunWorkerCompletedEventArgs e)
        {
            //update ui once worker complete his work
        }

        private void Button_Click_2(object sender, RoutedEventArgs e)
        {
            ((App)Application.Current).ViewModel.DockManagerViewModel.Documents.Add(new RegressionViewModel(ViewModel) { Title = "Regression" });
        }

        private void btnShowErrors_Click(object sender, RoutedEventArgs e)
        {
            ((App)Application.Current).ViewModel.DockManagerViewModel.Documents.Add(new ErrorsViewModel(ViewModel) { Title = "Mean Squared Error" });
        }

        private void btnShowNetwork_Click(object sender, RoutedEventArgs e)
        {
            var vm = new NetworkDockViewModel(ViewModel) { Title = "Graph View" };
            ((App)Application.Current).ViewModel.DockManagerViewModel.Documents.Add(vm);
            //vm.SetViewModel(ViewModel);
        }
    }
}
