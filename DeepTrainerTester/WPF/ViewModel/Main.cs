//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Model;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Media;
using DeepTrainer.StaticGraph.Managed;
using System.ComponentModel;
using OxyPlot.Series;
using Matrix = DeepTrainer.StaticGraph.Managed.Matrix;
using DeepTrainerTester.View;
using DeepTrainerTester.Common;
using System.IO;
using DevZest.Windows.Docking;
using System.Data;
using DeepTrainerTester.Utils;
using System.Windows.Input;
using DeepTrainerTester.Commands;
using DeepTrainerTester.Interfaces;

namespace DeepTrainerTester.ViewModel
{
    public class Main : NotifyPropertyChangedBase, IDataProvider
    {
        #region public members
        // fields
        public double MeanSquareError = 0;
        public DockControl mainDockControl { get; set; }
        // events
        public static event EventHandler<ProgressChangedEventArgs> ProgressEvent;

        #endregion

        #region private members
        // fields
        private CancellationTokenSource cancellationTokenSource = new CancellationTokenSource();
        private readonly SynchronizationContext synchronizationContext;
        private DateTime previousTime = DateTime.Now;
        private DateTime kcpsPreviousTime = DateTime.Now;
        private uint currentOutput = 0;
        private List<DockItem> dockWindowCollection = new List<DockItem>();
        private object mutex2 = new object();
        public SettingsView settingsView { get; set; }
        private List<double> errorList = new List<double>();
        private List<List<ScatterPoint>> regressionPoints = new List<List<ScatterPoint>>();
        private List<List<List<ScatterPoint>>> comparisonPoints = new List<List<List<ScatterPoint>>>();
        private bool resetTargets = true;
        private List<Task> runningTasks = new List<Task>();
        private Matrix tempTargets;
        private Matrix tempOutputs;
        private Thread worker = null;
        private AutoResetEvent workerResetEvent = new AutoResetEvent(false);
        private bool IsWorkerBusy = false;
        private bool IsLearningPaused = false;
        private DateTime trainStartTime = DateTime.Now;
        public NeuralNetworkModel neuralNetworkModel { get; set; } = new NeuralNetworkModel();

        private string startLearningToolStripButtonText;
        public string StartLearningToolStripButtonText { get { return startLearningToolStripButtonText; } set { startLearningToolStripButtonText = value; OnPropertyChanged(); } }

        private string statusThreadCountText;
        public string StatusThreadCountText { get { return statusThreadCountText; } set { statusThreadCountText = value; OnPropertyChanged(); } }

        private string statusIterationText;
        public string StatusIterationText { get { return statusIterationText; } set { statusIterationText = value; OnPropertyChanged(); } }

        private string statusSpeedText;
        public string StatusSpeedText { get { return statusSpeedText; } set { statusSpeedText = value; OnPropertyChanged(); } }

        private string statusPerformanceText;
        public string StatusEfficiencyText { get { return statusPerformanceText; } set { statusPerformanceText = value; OnPropertyChanged(); } }

        private string statusErrorText;
        public string StatusErrorText { get { return statusErrorText; } set { statusErrorText = value; OnPropertyChanged(); } }

        private uint progressBarValue;
        public uint ProgressBarValue { get { return progressBarValue; } set { progressBarValue = value; OnPropertyChanged(); } }

        private DelegateCommand<ButtonCommand> _clickCommand { get; set; }
        #endregion

        #region Constructor
        public Main(NeuralNetworkModel model)
        {
            synchronizationContext = SynchronizationContext.Current;
            ProgressEvent = null;
            ProgressEvent += (s, a) => { synchronizationContext.Post(new SendOrPostCallback((o) => { ProgressBarValue = (uint)a.ProgressPercentage; }), null); };
            InitCommands();
            neuralNetworkModel = model;
        }
        #endregion // Constructor

        #region Commands

        public void InitCommands()
        {
            _clickCommand = new DelegateCommand<ButtonCommand>(
                   async (s) => {
                       switch (s)
                       {
                           case ButtonCommand.LoadCSV:                  await LoadCSV(); break;
                           case ButtonCommand.LoadNNS:                  await LoadNNS(); break;
                           case ButtonCommand.SaveNNS:                  await SaveNNS(); break;
                           case ButtonCommand.StartLearning:            StartTraining(); break;
                           case ButtonCommand.PauseLearning:            IsLearningPaused = !IsLearningPaused; break;
                           case ButtonCommand.StopLearning:             StopTraining(); break;
                           case ButtonCommand.ShowRegression:           ShowRegression(); break;
                           case ButtonCommand.ShowErrors:               ShowErrors();  break;
                           case ButtonCommand.ShowComparison:           ShowComparison(); break;
                           case ButtonCommand.ShowParameterMatrix:      ShowParameterMatrix(); break;
                           case ButtonCommand.ShowNetworkView:          ShowNetworkView(); break;
                           case ButtonCommand.StartPoly1500:            StartSample(Properties.Resources.sqr_sqrt_1500_rows, false, 1, 5); break;
                           case ButtonCommand.StartPoly15000:           StartSample(Properties.Resources.sqr_sqrt_15000_rows, false, 1, 5); break;
                           case ButtonCommand.StartSin3600:             StartSample(Properties.Resources.sin, false, 1, 1); break;
                           case ButtonCommand.StartSinx_per_x3600:      StartSample(Properties.Resources.SINX_per_X, false, 1, 1); break;
                           case ButtonCommand.StartSpiral2200:          StartSample(Properties.Resources.Spiral.Replace(";\r", "\r").Replace(";\n", "\n").TrimEnd(';'), false, 1, 1); break;
                           case ButtonCommand.StartHotRolling7:         StartSample(Properties.Resources.I5.Replace(";;;;;0", ""), false, 4, 3); break;
                           case ButtonCommand.StartHotRolling21:        StartSample(Properties.Resources.F5, false, 7, 14); break;
                       }
                   },
                   (s) => {
                       switch (s)
                       {
                           default:
                           case ButtonCommand.LoadCSV:                  return true;
                           case ButtonCommand.LoadNNS:                  return true;
                           case ButtonCommand.SaveNNS:                  return true;
                           case ButtonCommand.StartLearning:            return !_isLearning;
                           case ButtonCommand.PauseLearning:            return _isLearning;
                           case ButtonCommand.StopLearning:             return _isLearning;
                           case ButtonCommand.ShowRegression:           return _isLearning;
                           case ButtonCommand.ShowErrors:               return _isLearning;
                           case ButtonCommand.ShowComparison:           return _isLearning;
                           case ButtonCommand.ShowParameterMatrix:      return _isLearning;
                           case ButtonCommand.ShowNetworkView:          return true;
                           case ButtonCommand.StartPoly1500:            return true;
                           case ButtonCommand.StartPoly15000:           return true;
                           case ButtonCommand.StartSin3600:             return true;
                           case ButtonCommand.StartSinx_per_x3600:      return true;
                           case ButtonCommand.StartSpiral2200:          return true;
                           case ButtonCommand.StartHotRolling7:         return true;
                           case ButtonCommand.StartHotRolling21:        return true;
                       }
                   }
                   );
        }

        public DelegateCommand<ButtonCommand> ButtonClickCommand
        {
            get { return _clickCommand; }
        }

        private bool _isLearning = false;
        public bool IsLearning
        {
            get { return _isLearning; }
            set
            {
                _isLearning = value;
                _clickCommand.RaiseCanExecuteChanged();
            }
        }

        #endregion // Commands

        #region IDataProvider implementation

        public object SharedProviderMutex { get; set; } = new object();

        public object GetData(EDataType dataType)
        {
            if (Monitor.TryEnter(SharedProviderMutex, 100))
            {
                try
                {
                    if (neuralNetworkModel.Algorithm == null || neuralNetworkModel.NeuralNetworkParameters == null) return null;
                    switch (dataType)
                    {
                        case EDataType.TargetOutputRegression:
                            return Tuple.Create<List<List<ScatterPoint>>, NeuralNetworkParameters>(regressionPoints, neuralNetworkModel.NeuralNetworkParameters);
                        case EDataType.ErrorHistory:
                            return Tuple.Create<uint, double>(neuralNetworkModel.CurrentIteration, errorList.LastOrDefault());
                        case EDataType.LayerParameterMatrix:
                            return neuralNetworkModel.Algorithm.GetNeuralNetwork();
                        case EDataType.InputOutputGraph:
                            return Tuple.Create<List<List<List<ScatterPoint>>>, NeuralNetworkParameters>(comparisonPoints, neuralNetworkModel.NeuralNetworkParameters);
                        default:
                            return null;
                    }
                }
                finally
                {
                    Monitor.Exit(SharedProviderMutex);
                }
            }
            return null;
        }

        public void ResetData()
        {
            if (Monitor.TryEnter(SharedProviderMutex))
            {
                resetTargets = true;
                Monitor.Exit(SharedProviderMutex);
            }
        }

        #endregion //IDataProvider

        static EventHandler<ProgressChangedEventArgs> GetProgressEvent()
        {
            Thread.MemoryBarrier();
            var local = ProgressEvent;
            return local;
        }

        private void OnProgress(ProgressChangedEventArgs e)
        {
            //progressBar.Value = e.ProgressPercentage;
        }

        private async Task<double?> Learn()
        {
            return await Task.Run(() => { return neuralNetworkModel.Algorithm?.Learn(); });
        }

        private async void Worker_DoWork(object sender, DoWorkEventArgs e)
        {
            var localProgressEvent = GetProgressEvent();
            while (localProgressEvent == null)
            {
                localProgressEvent = GetProgressEvent();
            }

            try
            {
                IsWorkerBusy = true;
                _isLearning = true;
                List<object> args = e.Argument as List<object>;
                if (args.Count != 7) return;
                uint selectedAlgorithm = (uint)args[0];
                CancellationToken ct = (CancellationToken)args[1];
                string input = (string)args[2];
                string fileName = (string)args[3];
                List<uint> neurons = (List<uint>)args[4];
                List<ActivationType> activations = (List<ActivationType>)args[5];
                bool isContinued = (bool)args[6];
                uint dataColumns = 2;
                uint inputCount = neurons[0];
                uint outputCount = neurons[neurons.Count - 1];

                if (string.IsNullOrEmpty(input))
                {
                    var tuple = await Utility.LoadCsvFileToString(fileName);
                    input = tuple.Item1;
                    dataColumns = tuple.Item2;
                    outputCount = neurons[neurons.Count - 1] = dataColumns - inputCount;
                }

                trainStartTime = DateTime.Now;
                uint startIteration = 0;
                if (isContinued)
                {
                    startIteration = neuralNetworkModel.CurrentIteration;
                }
                else
                {
                    neuralNetworkModel.Initialize(input, selectedAlgorithm, neurons, activations);
                }

                await CreateDockLayout(this, new AlgorithmInitializationEventArgs(input, inputCount, outputCount));

                for (neuralNetworkModel.CurrentIteration = startIteration; neuralNetworkModel.CurrentIteration < neuralNetworkModel.NumberOfIterations; neuralNetworkModel.CurrentIteration++)
                {
                    while (IsLearningPaused && !ct.IsCancellationRequested && !e.Cancel)
                    {
                        Thread.Sleep(500);
                    }
                    if (ct.IsCancellationRequested || e.Cancel) return;
                    var timeNow = DateTime.Now;

                    MeanSquareError = (await Learn()).Value;

#if DEBUG
                    if (neuralNetworkModel.CurrentIteration % 2 == 0)
#else
                    if (neuralNetworkModel.CurrentIteration % 2 == 0)
#endif
                    {
                        if (neuralNetworkModel.SynchronizeViewsWithIteration)
                        {
                            // Update visualization data, do not continue thread until finished
                            await Task.Run(() => UpdateVisualizationData(ct));
                        }
                        else
                        {
                            // Update visualization data, continue with thread in parallel
                            Task.Run(() => UpdateVisualizationData(ct));
                        }
                    }

                    if (neuralNetworkModel.CurrentIteration % (neuralNetworkModel.NumberOfIterations / 100) == 0)
                    {
                        localProgressEvent(this, new ProgressChangedEventArgs((int)(neuralNetworkModel.CurrentIteration / (neuralNetworkModel.NumberOfIterations / 100)), null));
                    }

                    if ((DateTime.Now - kcpsPreviousTime) >= TimeSpan.FromMilliseconds(2000))
                    {
                        //UpdateStatusBar(ct);
                        kcpsPreviousTime = DateTime.Now;
                        Task.Run(() => UpdateStatusBar(ct));
                    }
                }
            }
            catch (ThreadAbortException tax)
            {
                //
            }
            catch (Exception ex)
            {
                Console.WriteLine(ex.Message);
            }
            finally
            {
                workerResetEvent.Set();
                IsWorkerBusy = false;
                _isLearning = false;
            }
        }

        private async void UpdateStatusBar(CancellationToken ct)
        {
            ulong connections = neuralNetworkModel.Algorithm.GetConnections();
            ulong kcps = (ulong)connections / (ulong)(DateTime.Now - trainStartTime).TotalMilliseconds;

            StatusThreadCountText = "Hardware thread count: " + neuralNetworkModel.HardwareThreadCount.ToString();
            StatusIterationText = "Iteration = " + neuralNetworkModel.CurrentIteration.ToString();
            StatusSpeedText = "Performance = " + kcps.ToString() + "kCpS";
            float efficiency = (float)kcps / (float)HardwareInfo.GetCpuSpeedInGHz() / (float)neuralNetworkModel.HardwareThreadCount;
            StatusEfficiencyText = "Efficiency = " + efficiency.ToString() + "kCpS / GHz / Core";
            StatusErrorText = "Error = " + MeanSquareError.ToString("R");
        }

        private async void UpdateVisualizationData(CancellationToken ct)
        {
            if (Monitor.TryEnter(SharedProviderMutex))
            {
                try
                {
                    if (neuralNetworkModel.Algorithm == null || neuralNetworkModel.NeuralNetwork == null || neuralNetworkModel.NeuralNetworkParameters == null) return;

                    bool isInputOutputGraphNeeded = dockWindowCollection.Find(v => (v as ComparisonView) != null) != null;
                    bool isTargetOutputRegressionNeeded = dockWindowCollection.Find(v => (v as RegressionView) != null) != null;
                    var inputCount = neuralNetworkModel.NeuralNetworkParameters.GetInputCount();
                    errorList.Add(MeanSquareError);
                    var outputCount = neuralNetworkModel.NeuralNetworkParameters.GetOutputCount();
                    if (resetTargets)
                    {
                        if (isInputOutputGraphNeeded)
                        {
                            comparisonPoints = new List<List<List<ScatterPoint>>>();
                            for (uint i = 0; i < inputCount; ++i)
                            {
                                comparisonPoints.Add(new List<List<ScatterPoint>>());
                                var tempInputs = neuralNetworkModel.NeuralNetwork.GetInputs(i);
                                for (uint j = 0; j < outputCount; ++j)
                                {
                                    var tempTargets = neuralNetworkModel.NeuralNetwork.GetTargets(j);
                                    comparisonPoints[(int)i].Add(new List<ScatterPoint>());
                                    for (uint k = 0; k < tempTargets.Columns; k++)
                                    {
                                        if (ct.IsCancellationRequested) return;
                                        comparisonPoints[(int)i][(int)j].Add(new ScatterPoint(tempInputs[0, k], tempTargets[0, k]));
                                    }
                                }
                            }
                        }

                        if (isTargetOutputRegressionNeeded)
                        {
                            regressionPoints = new List<List<ScatterPoint>>();
                            for (uint j = 0; j < outputCount; ++j)
                            {
                                tempTargets = neuralNetworkModel.NeuralNetwork.GetTargets(j);
                                regressionPoints.Add(new List<ScatterPoint>());
                                for (uint i = 0; i < tempTargets.Columns; i++)
                                {
                                    if (ct.IsCancellationRequested) return;
                                    regressionPoints[(int)j].Add(new ScatterPoint(tempTargets[0, i], 0.0));
                                }
                            }
                        }
                        resetTargets = false;
                    }

                    if (isInputOutputGraphNeeded)
                    {
                        for (uint i = 0; i < inputCount; ++i)
                        {
                            var tempInputs = neuralNetworkModel.NeuralNetwork.GetInputs(i);
                            for (uint j = 0; j < outputCount; ++j)
                            {
                                var tempOutputs = neuralNetworkModel.NeuralNetwork.GetOutputs(j);
                                if (comparisonPoints[(int)i][(int)j].Count > tempOutputs.Columns)
                                {
                                    comparisonPoints[(int)i][(int)j].RemoveRange((int)tempOutputs.Columns, (int)tempOutputs.Columns);
                                }
                                for (uint k = 0; k < tempOutputs.Columns; k++)
                                {
                                    if (ct.IsCancellationRequested) return;
                                    comparisonPoints[(int)i][(int)j].Add(new ScatterPoint(tempInputs[0, k], tempOutputs[0, k]));
                                }
                            }
                        }
                    }

                    if (isTargetOutputRegressionNeeded)
                    {
                        for (uint j = 0; j < outputCount; ++j)
                        {
                            tempOutputs = neuralNetworkModel.NeuralNetwork.GetOutputs(j);
                            for (uint i = 0; i < tempOutputs.Columns; i++)
                            {
                                if (ct.IsCancellationRequested) return;
                                double x = regressionPoints[(int)j][(int)i].X;
                                double y = tempOutputs[0, i];
                                regressionPoints[(int)j][(int)i] = new ScatterPoint(x, y);
                            }
                        }
                    }
                }
                catch (Exception ex)
                {
                    Console.WriteLine(ex.Message);
                }
                finally
                {
                    Monitor.Exit(SharedProviderMutex);
                }
            }
        }

        void ShowRegression()
        {
            RegressionView view = new RegressionView(neuralNetworkModel);
            view.Show(mainDockControl);
            dockWindowCollection.Add(view);
        }

        void ShowErrors()
        {
            ErrorsView view = new ErrorsView(neuralNetworkModel);
            view.Show(mainDockControl);
            dockWindowCollection.Add(view);
        }

        void ShowComparison()
        {
            ComparisonView view = new ComparisonView(neuralNetworkModel);
            view.Show(mainDockControl);
            dockWindowCollection.Add(view);
        }

        void ShowParameterMatrix()
        {
            ParameterGLView view = new ParameterGLView(neuralNetworkModel);
            view.Show(mainDockControl);
            dockWindowCollection.Add(view);
        }

        void ShowNetworkView()
        {
            NetworkView view = new NetworkView(neuralNetworkModel);
            view.Show(mainDockControl);
            dockWindowCollection.Add(view);
        }

        public async Task CreateDockLayout(object sender, AlgorithmInitializationEventArgs args)
        {
            synchronizationContext.Send(new SendOrPostCallback((o) => {
                var outputCount = args.OutputCount;
                if (neuralNetworkModel.Algorithm == null || neuralNetworkModel.NeuralNetwork == null || neuralNetworkModel.NeuralNetworkParameters == null) return;
                if (neuralNetworkModel.AutoGenerateViews)
                {
                    uint maxPanes = outputCount <= 5 ? outputCount : 5;
                    var dockWindow = new ErrorsView(neuralNetworkModel);
                    dockWindowCollection.Add(dockWindow);
                    dockWindow.Show(mainDockControl, DockPosition.Document);

                    if (neuralNetworkModel.AutoGenerate3DParameterViews)
                    {
                        var topDockWindow = new ParameterGLView(neuralNetworkModel);
                        dockWindowCollection.Add(topDockWindow);
                        topDockWindow.Show(dockWindow.FirstPane,
                            false,
                            System.Windows.Controls.Dock.Top,
                            new DevZest.Windows.SplitterDistance(0.4, DevZest.Windows.SplitterUnitType.Star),
                            false,
                            DockItemShowMethod.Activate);
                        (topDockWindow.DataContext as ParameterGL).SelectedOutput = 2;
                        (topDockWindow.DataContext as ParameterGL).ComboSelectedIndex = 0;

                        var topDockWindow2 = new ParameterGLView(neuralNetworkModel);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.FirstPane,
                            false,
                            System.Windows.Controls.Dock.Right,
                            new DevZest.Windows.SplitterDistance(1.0 / 4.0, DevZest.Windows.SplitterUnitType.Star),
                            false,
                            DockItemShowMethod.Activate);
                        (topDockWindow2.DataContext as ParameterGL).SelectedOutput = 2;
                        (topDockWindow2.DataContext as ParameterGL).ComboSelectedIndex = 1;

                        topDockWindow2 = new ParameterGLView(neuralNetworkModel);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.FirstPane,
                            false,
                            System.Windows.Controls.Dock.Right,
                            new DevZest.Windows.SplitterDistance(1.0 / 3.0, DevZest.Windows.SplitterUnitType.Star),
                            false,
                            DockItemShowMethod.Activate);
                        (topDockWindow2.DataContext as ParameterGL).SelectedOutput = 2;
                        (topDockWindow2.DataContext as ParameterGL).ComboSelectedIndex = 2;

                        topDockWindow2 = new ParameterGLView(neuralNetworkModel);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.FirstPane,
                            false,
                            System.Windows.Controls.Dock.Right,
                            new DevZest.Windows.SplitterDistance(1.0 / 2.0, DevZest.Windows.SplitterUnitType.Star),
                            false,
                            DockItemShowMethod.Activate);
                        (topDockWindow2.DataContext as ParameterGL).SelectedOutput = 2;
                        (topDockWindow2.DataContext as ParameterGL).ComboSelectedIndex = 3;
                    }

                    if (maxPanes == 1)
                    {
                        var dockWindow2 = new RegressionView(neuralNetworkModel);
                        dockWindowCollection.Add(dockWindow2);
                        dockWindow2.Show(dockWindow.FirstPane, 
                            false, 
                            System.Windows.Controls.Dock.Right,
                            new DevZest.Windows.SplitterDistance(0.75, DevZest.Windows.SplitterUnitType.Star),
                            false, 
                            DockItemShowMethod.Activate);
                        (dockWindow2 as RegressionView).UpDownOutput.Value = 0;

                        var comparisonDockWindow = new ComparisonView(neuralNetworkModel);
                        dockWindowCollection.Add(comparisonDockWindow);
                        comparisonDockWindow.Show(dockWindow2.FirstPane,
                            false,
                            System.Windows.Controls.Dock.Bottom,
                            new DevZest.Windows.SplitterDistance(0.75, DevZest.Windows.SplitterUnitType.Star),
                            false,
                            DockItemShowMethod.Activate);
                        
                        (comparisonDockWindow as ComparisonView).UpDownInput.Value = 0;
                        (comparisonDockWindow as ComparisonView).UpDownOutput.Value = 0;
                    }
                    else
                    {
                        List<RegressionView> regressionViews = new List<RegressionView>();
                        var dockWindow2 = new RegressionView(neuralNetworkModel);
                        dockWindowCollection.Add(dockWindow2);
                        dockWindow2.Show(dockWindow.FirstPane,
                            false,
                            System.Windows.Controls.Dock.Bottom,
                            new DevZest.Windows.SplitterDistance(0.95, DevZest.Windows.SplitterUnitType.Star),
                            false,
                            DockItemShowMethod.Activate);

                        regressionViews.Add(dockWindow2);
                        (dockWindow2 as RegressionView).UpDownOutput.Value = 0;

                        DockPane previousPane = dockWindow2.FirstPane;
                        for (int i = 1; i < maxPanes; ++i)
                        {
                            dockWindow2 = new RegressionView(neuralNetworkModel);
                            dockWindowCollection.Add(dockWindow2);
                            dockWindow2.Show(previousPane,
                                false,
                                System.Windows.Controls.Dock.Right,
                                new DevZest.Windows.SplitterDistance(1.0 / ((double)maxPanes - i), DevZest.Windows.SplitterUnitType.Star),
                                false,
                                DockItemShowMethod.Activate);

                            regressionViews.Insert(1, dockWindow2 as RegressionView);
                            (dockWindow2 as RegressionView).UpDownOutput.Value = (int)(maxPanes - (uint)i);
                        }

                        uint index = 0;
                        foreach (var view in regressionViews)
                        {
                            var comparisonDockWindow = new ComparisonView(neuralNetworkModel);
                            dockWindowCollection.Add(comparisonDockWindow);
                            comparisonDockWindow.Show(view.FirstPane, 
                                false,
                                System.Windows.Controls.Dock.Bottom,
                                new DevZest.Windows.SplitterDistance(0.75, DevZest.Windows.SplitterUnitType.Star),
                                false,
                                DockItemShowMethod.Activate);

                            (comparisonDockWindow as ComparisonView).UpDownInput.Value = 0;
                            (comparisonDockWindow as ComparisonView).UpDownOutput.Value = (int)index++;
                        }

                        regressionViews.Clear();
                    }
                }
            }), null);
        }

        async void StartTraining()
        {
            if (!string.IsNullOrEmpty(neuralNetworkModel.SelectedFilename))
            {
                var tuple = await Utility.LoadCsvFileToString(neuralNetworkModel.SelectedFilename);
                StartSample(tuple.Item1, false, neuralNetworkModel.DataInputs, neuralNetworkModel.DataOutputs);
            }
        }

        async void ContinueTraining()
        {
            IsLearningPaused = true;
            if (!string.IsNullOrEmpty(neuralNetworkModel.SelectedFilename))
            {
                var tuple = await Utility.LoadCsvFileToString(neuralNetworkModel.SelectedFilename);
                StartSample(tuple.Item1, true, 0, 0);
            }
        }

        void StartSample(string inputData, bool isContinued = false, uint inputCount = 0, uint outputCount = 0)
        {
            StopTraining();
            if (!isContinued)
            {
                neuralNetworkModel.CurrentIteration = 0;
            }

            if (inputCount != 0 && outputCount != 0)
            {
                neuralNetworkModel.DataInputs = inputCount;
                neuralNetworkModel.DataOutputs = outputCount;
                neuralNetworkModel.DataColumns = inputCount + outputCount;
                neuralNetworkModel.NeuronCounts[0] = inputCount;
                neuralNetworkModel.NeuronCounts[(int)neuralNetworkModel.NeuronCounts.Count - 1] = outputCount;
                (settingsView.DataContext as Settings).UpDownLayerInputOutputMaxValue = inputCount + outputCount;
                (settingsView.DataContext as Settings).UpDownLayerInputValue = inputCount;
                (settingsView.DataContext as Settings).UpDownLayerOutputValue = outputCount;
            }
            neuralNetworkModel.Data = inputData;

            cancellationTokenSource = new CancellationTokenSource();
            CancellationToken cancellationToken = cancellationTokenSource.Token;

            kcpsPreviousTime = DateTime.Now;

            worker = new Thread(() => Worker_DoWork(this, new DoWorkEventArgs(new List<object>
            {
                neuralNetworkModel.SelectedAlgorithm,
                cancellationToken,
                neuralNetworkModel.Data,
                neuralNetworkModel.SelectedFilename,
                neuralNetworkModel.NeuronCounts,
                neuralNetworkModel.ActivationFunctions,
                isContinued
            })));

            worker.Start();
        }

        private void StopTraining()
        {
            Monitor.Enter(SharedProviderMutex);
            try
            {
                if (IsWorkerBusy)
                {
                    cancellationTokenSource.Cancel();
                    workerResetEvent.WaitOne();
                }

                regressionPoints.Clear();
                comparisonPoints.Clear();
                errorList.Clear();
                resetTargets = true;
                foreach (var dockWindow in dockWindowCollection)
                {
                    dockWindow.Close();
                }
            }
            finally
            {
                Monitor.Exit(SharedProviderMutex);
            }
        }

        NeuralNetworkParameters InitializeParameters(string inputData, List<uint> neurons, List<ActivationType> activations)
        {
            DataTable data = DeepTrainer.Data.NumericCsv.Parse(inputData);
            neuralNetworkModel.DataColumns = (uint)(int)data.Columns.Count;
            var parameters = new NeuralNetworkParameters(
                data,
                neurons,
                activations);
            parameters.NormalizationLowerBound = neuralNetworkModel.NormalizationLowerBound;
            parameters.NormalizationUpperBound = neuralNetworkModel.NormalizationUpperBound;
            return parameters;
        }

        NeuralNetwork InitializeNetwork(NeuralNetworkParameters parameters)
        {
            return new NeuralNetwork(parameters);
        }

        ITrainingAlgorithm InitializeAlgorithm(uint selectedAlgorithm, NeuralNetwork network)
        {
            uint hardwareThreadCount = 1;
            ITrainingAlgorithm algorithm = null;
            switch (selectedAlgorithm)
            {
                default:
                case 0: algorithm = new Backpropagation(network); break;
                case 1: algorithm = new BatchBackpropagation(network); break;
                case 2: algorithm = new DistributedBatchBackpropagation(network); break;
                case 3: algorithm = new ResilientPropagation(network); break;
                case 4: algorithm = new DistributedResilientPropagation(network); break;
            }

            StatusThreadCountText = "Hardware thread count: " + hardwareThreadCount.ToString();

            return algorithm;
        }

        async private Task LoadCSV()
        {
            await neuralNetworkModel.LoadCSV();
            (settingsView.DataContext as Settings).UpdateUI();
        }

        async private Task SaveNNS()
        {
            IsLearningPaused = true;
            await neuralNetworkModel.ExportXNNS();
            var result = MessageBox.Show("Neural network is saved, learning will be paused. Press OK to continue training, or Cancel to keep paused.", "File saved successfully.", MessageBoxButton.OKCancel);
            if (result == MessageBoxResult.OK)
            {
                IsLearningPaused = false;
            }
        }

        async private Task LoadNNS()
        {
            IsLearningPaused = true;
            await neuralNetworkModel.ImportXNNS();
            (settingsView.DataContext as Settings).UpdateUI();
            var result = MessageBox.Show("Neural network is initialized, learning will be paused. Press OK to continue training.", "File loaded successfully.", MessageBoxButton.OKCancel);
            if (result == MessageBoxResult.OK)
            {
                ContinueTraining();
            } else
            {
                StopTraining();
            }
        }
    }
}
