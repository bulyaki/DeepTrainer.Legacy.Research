//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Threading;
using OxyPlot.WindowsForms;
using System.Runtime.InteropServices;
using System.Diagnostics;

namespace DeepTrainerTester
{
    using DeepTrainerTester.Interfaces;
    using DeepTrainer.StaticGraph.Disposable;
    using System.IO;
    using DeepTrainerTester;
    using WeifenLuo.WinFormsUI.Docking;
    using OxyPlot.Series;
    using DeepTrainerTester.Properties;

    public partial class DeepTrainerGuiMainForm : Form, IDataProvider
    {

        #region public members
        // fields
        internal static DeepTrainerTheme DockPanelSuiteTheme;
        public double MeanSquareError = 0;

        // events
        public static event EventHandler<ProgressChangedEventArgs> ProgressEvent;

        #endregion

        #region private members
        // fields
        private CancellationTokenSource cancellationTokenSource = new CancellationTokenSource();
        private readonly SynchronizationContext synchronizationContext;
        private DateTime previousTime = DateTime.Now;
        private DateTime kcpsPreviousTime = DateTime.Now;
        private DateTime trainStartTime = DateTime.Now;
        private string fileName = "";
        private uint currentOutput = 0;
        private List<DataVisualizationBase> dockWindowCollection = new List<DataVisualizationBase>();
        private object mutex2 = new object();
        private SettingsForm settingsForm;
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
        private NeuralNetworkModel Model { get; set; } = null;
        private NeuralNetworkSettings Settings = new NeuralNetworkSettings();
        private uint hardwareThreadCount = 1;

        // properties
        private string FileName { get { return fileName; } set { if (!string.IsNullOrEmpty(value) && File.Exists(value)) { startLearningToolStripButton.Enabled = startLearningToolStripMenuItem.Enabled = true; fileName = value; } else { startLearningToolStripButton.Enabled = startLearningToolStripMenuItem.Enabled = false; } } }

        #endregion

        #region IDataProvider implementation

        public object SharedProviderMutex { get; set; } = new object();

        public object GetData(EDataType dataType)
        {
            if (Monitor.TryEnter(SharedProviderMutex, 100))
            {
                try
                {
                    if (Model == null || Model.Algorithm == null || Model.Algorithm  == null) return null;
                    switch (dataType)
                    {
                        case EDataType.TargetOutputRegression:
                            return Tuple.Create<List<List<ScatterPoint>>, NeuralNetworkParameters>(regressionPoints, Model.NeuralNetworkParameters);
                        case EDataType.ErrorHistory:
                            return Tuple.Create<uint, double>(Settings.CurrentIteration, errorList.LastOrDefault());
                        case EDataType.LayerParameterMatrix:
                            return Model.Algorithm.GetNeuralNetwork();
                        case EDataType.InputOutputGraph:
                            return Tuple.Create<List<List<List<ScatterPoint>>>, NeuralNetworkParameters>(comparisonPoints, Model.NeuralNetworkParameters);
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

        #region Constructor

        public DeepTrainerGuiMainForm()
        {
            InitializeComponent();
            synchronizationContext = SynchronizationContext.Current;
            startLearningToolStripButton.Enabled = startLearningToolStripMenuItem.Enabled = false;

            DockPanelSuiteTheme = new DeepTrainerTheme(Utility.Decompress(Resources.vs2015light_vstheme).Result);
            DockPanelSuiteTheme.Apply(this.dockPanel);
        }

        #endregion

        private void RepaintWidgets(bool suspendLayout = true)
        {
            if (suspendLayout) dockPanel.SuspendLayout();
            foreach (var c in dockPanel.Contents)
            {
                var panel = (c as DockContent);
                if (panel != null)
                {
                    if (suspendLayout) panel.SuspendLayout();
                    panel.SetBounds(panel.Bounds.X, panel.Bounds.Y, panel.Bounds.Width + 1, panel.Bounds.Height - 1);
                    panel.SetBounds(panel.Bounds.X, panel.Bounds.Y, panel.Bounds.Width - 1, panel.Bounds.Height + 1);
                    if (suspendLayout) panel.ResumeLayout();
                }
            }
            if (suspendLayout) dockPanel.ResumeLayout();
        }

        private async void NNTrainerGuiMainForm_Load(object sender, EventArgs e)
        {
            settingsForm = new SettingsForm((string filename) => {
                FileName = filename;
                EnableSettings(true);
            }, Settings);
            
            settingsForm.Show(this.dockPanel, DockState.DockTop, settingsForm.Bounds);
            settingsForm.SetBounds(settingsForm.Bounds.X, settingsForm.Bounds.Y, settingsForm.Bounds.Width, 270);
            settingsForm.DockPanel.DockTopPortion = 270;
            settingsForm.AutoHidePortion = 270;

            progressBar.Value = 0;
            InitializeWorker();
        }

        public void InitializeWorker()
        {
            worker = null;
            regressionPoints.Clear();
            comparisonPoints.Clear();
            errorList.Clear();
            statusIteration.Text = " ";
            statusThreadCount.Text = " ";
            statusSpeed.Text = " ";
            statusEfficiency.Text = " ";
            statusError.Text = " ";
            resetTargets = true;
            ProgressEvent = null;
            ProgressEvent += (s, a) => { synchronizationContext.Post(new SendOrPostCallback((o) => { progressBar.Value = a.ProgressPercentage; }), null); };
            progressBar.Value = 0;
        }

        static EventHandler<ProgressChangedEventArgs> GetProgressEvent()
        {
            Thread.MemoryBarrier();
            var local = ProgressEvent;
            return local;
        }

        private void OnProgress(ProgressChangedEventArgs e)
        {
            progressBar.Value = e.ProgressPercentage;
        }

        private async Task<double?> Learn()
        {
            return await Task.Run(() => { return Model.Algorithm?.Learn(); });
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
                List<object> args = e.Argument as List<object>;
                if (args.Count != 7) return;
                uint selectedAlgorithm = (uint)args[0];
                CancellationToken ct = (CancellationToken)args[1];
                Settings.Data = (string)args[2];
                string fileName = (string)args[3];
                Settings.NeuronCounts = (List<uint>)args[4];
                Settings.ActivationFunctions = (List<ActivationType>)args[5];
                NeuralNetworkModel initializedModel = (NeuralNetworkModel)args[6];
                uint dataColumns = 2;
                uint inputCount = Settings.NeuronCounts[0];
                uint outputCount = Settings.NeuronCounts[Settings.NeuronCounts.Count - 1];
                hardwareThreadCount = 1;

                if (string.IsNullOrEmpty(Settings.Data))
                {
                    var tuple = await Utility.LoadCsvFileToString(fileName);
                    Settings.Data = tuple.Item1;
                    dataColumns = tuple.Item2;
                    outputCount = Settings.NeuronCounts[Settings.NeuronCounts.Count - 1] = dataColumns - inputCount;
                }

                DeepTrainer.StaticGraph.Disposable.Globals.SetMatrixPartitionSize((int)Settings.MatrixPartitionBlockSize);

                trainStartTime = DateTime.Now;
                uint startIteration = 0;
                if (initializedModel != null)
                {
                    Model = initializedModel;
                }
                else
                {
                    startIteration = Settings.CurrentIteration;
                    Model = NeuralNetworkModel.Initialize(ref Settings, selectedAlgorithm);
                }

                var distributedBatchBackpropagation = Model.Algorithm as DistributedBatchBackpropagation;
                var distributedResilientPropagation = Model.Algorithm as DistributedResilientPropagation;
                if (distributedBatchBackpropagation != null) { hardwareThreadCount = (Model.Algorithm as DistributedBatchBackpropagation).GetHardwareThreadCount(); }
                else if (distributedResilientPropagation != null) { hardwareThreadCount = (Model.Algorithm as DistributedResilientPropagation).GetHardwareThreadCount(); }

                // Create all dock windows, do not continue with thread until finished
                await CreateDockLayout(this, new AlgorithmInitializationEventArgs(Settings.Data, inputCount, outputCount));

                using (Model)
                {
                    for (Settings.CurrentIteration = startIteration; Settings.CurrentIteration < Settings.NumberOfIterations; Settings.CurrentIteration++)
                    {
                        while (IsLearningPaused && !ct.IsCancellationRequested && !e.Cancel)
                        {
                            Thread.Sleep(500);
                        }
                        if (ct.IsCancellationRequested || e.Cancel) return;
                        var timeNow = DateTime.Now;

                        // Make one learn iteration, do not continue with thread until finished
                        MeanSquareError = (await Learn()).Value;

#if DEBUG
                    if (Settings.CurrentIteration % 2 == 0)
#else
                        if (Settings.CurrentIteration % 5 == 0)
#endif
                        {
                            if (Settings.SynchronizeViewsWithIteration)
                            {
                                // Update visualization data, do not continue thread until finished
                                await Task.Run(() => UpdateVisualizationData(ct) );
                            }
                            else
                            {
                                // Update visualization data, continue with thread in parallel
                                Task.Run(() => UpdateVisualizationData(ct) );
                            }
                        }

                        if (Settings.CurrentIteration % (Settings.NumberOfIterations / 100) == 0)
                        {
                            localProgressEvent(this, new ProgressChangedEventArgs((int)(Settings.CurrentIteration / (Settings.NumberOfIterations / 100)), null));
                        }

                        if ((DateTime.Now - kcpsPreviousTime) >= TimeSpan.FromMilliseconds(2000))
                        {
                            //UpdateStatusBar(ct);
                            kcpsPreviousTime = DateTime.Now;
                            Task.Run(() => UpdateStatusBar(ct) );
                        }
                    }
                }
                Model = null;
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
                Model = null;
                workerResetEvent.Set();
                IsWorkerBusy = false;
            }
        }

        private async void UpdateStatusBar(CancellationToken ct)
        {
            ulong connections = Model.Algorithm.GetConnections();
            ulong kcps = (ulong)connections / (ulong)(DateTime.Now - trainStartTime).TotalMilliseconds;

            statusThreadCount.Text = "Hardware threads in use: " + hardwareThreadCount.ToString();
            statusIteration.Text = "| Iteration = " + Settings.CurrentIteration.ToString();
            statusError.Text = "| Error = " + MeanSquareError.ToString("R");
            statusSpeed.Text = "| Performance = " + kcps.ToString() + "kCpS";
            float efficiency = kcps / (float)HardwareInfo.GetCpuSpeedInGHz() / (float)hardwareThreadCount;
            statusEfficiency.Text = "| Efficiency = " + efficiency.ToString() + "kCpS / GHz / Core";
        }

        NeuralNetworkParameters InitializeParameters(string inputData, List<uint> neurons, List<ActivationType> activations)
        {
            DataTable data = DeepTrainer.Data.NumericCsv.Parse(inputData);
            Settings.DataColumns = (uint)(int)data.Columns.Count;
            var parameters = new NeuralNetworkParameters(
                data,
                neurons,
                activations);
            parameters.NormalizationLowerBound = settingsForm.NormalizationLowerBound;
            parameters.NormalizationUpperBound = settingsForm.NormalizationUpperBound;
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

            var distributedBatchBackpropagation = algorithm as DistributedBatchBackpropagation;
            var distributedResilientPropagation = algorithm as DistributedResilientPropagation;
            var backpropAlgorithm = algorithm as IBackpropagationAlgorithm;
            var rpropAlgorithm = algorithm as IResilientPropagationAlgorithm;

            if (distributedBatchBackpropagation != null) { hardwareThreadCount = (algorithm as DistributedBatchBackpropagation).GetHardwareThreadCount(); }
            else if (distributedResilientPropagation != null) { hardwareThreadCount = (algorithm as DistributedResilientPropagation).GetHardwareThreadCount(); }
            else if (backpropAlgorithm != null)
            {
                backpropAlgorithm.LearnRate = (float)Settings.LearnRate;
                backpropAlgorithm.Momentum = (float)Settings.Momentum;
                backpropAlgorithm.L2Lambda = (float)Settings.L2Lambda;
            }
            else if (rpropAlgorithm != null)
            {
                rpropAlgorithm.UpdateIncrement = (float)Settings.UpdateIncrement;
                rpropAlgorithm.UpdateDecrement = (float)Settings.UpdateDecrement;
                rpropAlgorithm.UpdateMinimum = (float)Settings.UpdateMinimum;
                rpropAlgorithm.UpdateMaximum = (float)Settings.UpdateMaximum;
            }

            synchronizationContext.Post(new SendOrPostCallback((o) =>
            {
                statusThreadCount.Text = "Hardware threads in use: " + hardwareThreadCount.ToString();
            }), null);
            return algorithm;
        }

        private async void UpdateVisualizationData(CancellationToken ct)
        {
            if (Monitor.TryEnter(SharedProviderMutex))
            {
                try
                {
                    if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;

                    bool isInputOutputGraphNeeded = dockWindowCollection.Find(v => (v as ComparisonForm) != null) != null;
                    bool isTargetOutputRegressionNeeded = dockWindowCollection.Find(v => (v as RegressionForm) != null) != null;
                    var inputCount = Model.NeuralNetworkParameters.GetInputCount();
                    errorList.Add(MeanSquareError);
                    var outputCount = Model.NeuralNetworkParameters.GetOutputCount();
                    if (resetTargets)
                    {
                        if (isInputOutputGraphNeeded)
                        {
                            comparisonPoints = new List<List<List<ScatterPoint>>>();
                            for (int i = 0; i < inputCount; ++i)
                            {
                                comparisonPoints.Add(new List<List<ScatterPoint>>());
                                var tempInputs = Model.NeuralNetwork.GetInputs((uint)i);
                                for (int j = 0; j < outputCount; ++j)
                                {
                                    var tempTargets = Model.NeuralNetwork.GetTargets((uint)j);
                                    comparisonPoints[i].Add(new List<ScatterPoint>());
                                    for (int k = 0; k < tempTargets.Columns; k++)
                                    {
                                        if (ct.IsCancellationRequested) return;
                                        comparisonPoints[i][j].Add(new ScatterPoint(tempInputs[0, (uint)k], tempTargets[0, (uint)k]));
                                    }
                                }
                            }
                        }

                        if (isTargetOutputRegressionNeeded)
                        {
                            regressionPoints = new List<List<ScatterPoint>>();
                            for (int j = 0; j < outputCount; ++j)
                            {
                                tempTargets = Model.NeuralNetwork.GetTargets((uint)j);
                                regressionPoints.Add(new List<ScatterPoint>());
                                for (int i = 0; i < tempTargets.Columns; i++)
                                {
                                    if (ct.IsCancellationRequested) return;
                                    regressionPoints[j].Add(new ScatterPoint(tempTargets[0, (uint)i], 0.0));
                                }
                            }
                        }
                        resetTargets = false;
                    }

                    if (isInputOutputGraphNeeded)
                    {
                        for (int i = 0; i < inputCount; ++i)
                        {
                            var tempInputs = Model.NeuralNetwork.GetInputs((uint)i);
                            for (int j = 0; j < outputCount; ++j)
                            {
                                var tempOutputs = Model.NeuralNetwork.GetOutputs((uint)j);
                                if (comparisonPoints[i][j].Count > tempOutputs.Columns)
                                {
                                    comparisonPoints[i][j].RemoveRange((int)tempOutputs.Columns, (int)tempOutputs.Columns);
                                }
                                for (uint k = 0; k < tempOutputs.Columns; k++)
                                {
                                    if (ct.IsCancellationRequested) return;
                                    comparisonPoints[i][j].Add(new ScatterPoint(tempInputs[0, k], tempOutputs[0, k]));
                                }
                            }
                        }
                    }

                    if (isTargetOutputRegressionNeeded)
                    {
                        for (int j = 0; j < outputCount; ++j)
                        {
                            tempOutputs = Model.NeuralNetwork.GetOutputs((uint)j);
                            for (int i = 0; i < tempOutputs.Columns; i++)
                            {
                                if (ct.IsCancellationRequested) return;
                                double x = regressionPoints[j][i].X;
                                double y = tempOutputs[0, (uint)i];
                                regressionPoints[j][i] = new ScatterPoint(x, y);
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

        public void Initialize()
        {
            Settings.CurrentIteration = 0;
        }

        void EnableSettings(bool enable)
        {
            if (!string.IsNullOrEmpty(FileName) && File.Exists(FileName) && enable)
            {
                startLearningToolStripButton.Enabled = startLearningToolStripMenuItem.Enabled = true;
            }
            else
            {
                startLearningToolStripButton.Enabled = startLearningToolStripMenuItem.Enabled = false;
            }
            var state = BeginChangeSettings();
            settingsForm.btnLoadCSV.Enabled = enable;
            loadCSVToolStripMenuItem.Enabled = enable;
            stopLearningToolStripButton.Enabled = stopLearningToolStripMenuItem.Enabled = !enable;
            pauseLearningToolStripButton.Enabled = pauseLearningToolStripMenuItem.Enabled = !enable;
            EndChangeSettings(state);
        }

        public async Task CreateDockLayout(object sender, AlgorithmInitializationEventArgs args)
        {
            synchronizationContext.Send(new SendOrPostCallback((o) => {
                var outputCount = args.OutputCount;
                if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;
                if (Settings.AutoGenerateViews)
                {
                    uint maxPanes = outputCount <= 5 ? outputCount : 5;
                    var dockWindow = DockWindowFactory.Create(EDataType.ErrorHistory, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                    dockWindowCollection.Add(dockWindow);
                    dockWindow.Show(this.dockPanel, DockState.Document);

                    if (Settings.AutoGenerate3DParameterViews && Settings.AutoGenerate3DParameterViews)
                    {
                        var topDockWindow = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                        dockWindowCollection.Add(topDockWindow);
                        topDockWindow.Show(dockWindow.Pane, DockAlignment.Top, 0.2f);
                        (topDockWindow as LayerParameterVisualizationForm).layersUpDown.Value = 2;
                        (topDockWindow as LayerParameterVisualizationForm).comboParameter.SelectedIndex = 0;

                        var topDockWindow2 = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.Pane, DockAlignment.Right, 1.0 / 4.0);
                        (topDockWindow2 as LayerParameterVisualizationForm).layersUpDown.Value = 2;
                        (topDockWindow2 as LayerParameterVisualizationForm).comboParameter.SelectedIndex = 1;

                        topDockWindow2 = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.Pane, DockAlignment.Right, 1.0 / 3.0);
                        (topDockWindow2 as LayerParameterVisualizationForm).layersUpDown.Value = 2;
                        (topDockWindow2 as LayerParameterVisualizationForm).comboParameter.SelectedIndex = 2;

                        topDockWindow2 = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.Pane, DockAlignment.Right, 1.0 / 2.0);
                        (topDockWindow2 as LayerParameterVisualizationForm).layersUpDown.Value = 2;
                        (topDockWindow2 as LayerParameterVisualizationForm).comboParameter.SelectedIndex = 3;
                    }

                    if (maxPanes == 1)
                    {
                        var dockWindow2 = DockWindowFactory.Create(EDataType.TargetOutputRegression, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                        dockWindowCollection.Add(dockWindow2);
                        dockWindow2.Show(dockWindow.Pane, DockAlignment.Right, 0.5);
                        (dockWindow2 as RegressionForm).CurrentOutput = 0;

                        var comparisonDockWindow = DockWindowFactory.Create(EDataType.InputOutputGraph, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                        dockWindowCollection.Add(comparisonDockWindow);
                        comparisonDockWindow.Show(dockWindow2.Pane, DockAlignment.Bottom, 0.5);
                        (comparisonDockWindow as ComparisonForm).CurrentInput = 0;
                        (comparisonDockWindow as ComparisonForm).CurrentOutput = 0;

                    }
                    else
                    {
                        List<RegressionForm> regressionForms = new List<RegressionForm>();
                        var dockWindow2 = DockWindowFactory.Create(EDataType.TargetOutputRegression, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                        dockWindowCollection.Add(dockWindow2);
                        dockWindow2.Show(dockWindow.Pane, DockAlignment.Bottom, 0.66);
                        regressionForms.Add(dockWindow2 as RegressionForm);
                        (dockWindow2 as RegressionForm).CurrentOutput = 0;

                        DockPane previousPane = dockWindow2.Pane;
                        for (int i = 1; i < maxPanes; ++i)
                        {
                            dockWindow2 = DockWindowFactory.Create(EDataType.TargetOutputRegression, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                            dockWindowCollection.Add(dockWindow2);
                            dockWindow2.Show(previousPane, DockAlignment.Right, 1.0 / ((double)maxPanes - (i - 1)));
                            regressionForms.Insert(1, dockWindow2 as RegressionForm);
                            (dockWindow2 as RegressionForm).CurrentOutput = maxPanes - (uint)i;
                            //previousPane = dockWindow2.Pane;
                        }

                        uint index = 0;
                        foreach (var form in regressionForms)
                        {
                            var comparisonDockWindow = DockWindowFactory.Create(EDataType.InputOutputGraph, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
                            dockWindowCollection.Add(comparisonDockWindow);
                            comparisonDockWindow.Show(form.Pane, DockAlignment.Bottom, 0.5);
                            (comparisonDockWindow as ComparisonForm).CurrentInput = 0;
                            (comparisonDockWindow as ComparisonForm).CurrentOutput = index++;
                        }

                        regressionForms.Clear();
                    }
                }
            }), null);
        }

        private DockState BeginChangeSettings()
        {
            var RestoreSettingsFormState = DockState.Unknown;
            if (settingsForm.DockState == DockState.DockBottomAutoHide || settingsForm.DockState == DockState.DockTopAutoHide)
            {
                RestoreSettingsFormState = settingsForm.DockState;
                if (settingsForm.DockState == DockState.DockBottomAutoHide)
                {
                    settingsForm.DockState = DockState.DockBottom;
                }
                else if (settingsForm.DockState == DockState.DockTopAutoHide)
                {
                    settingsForm.DockState = DockState.DockTop;
                }
            }
            return RestoreSettingsFormState;
        }

        private void EndChangeSettings(DockState state)
        {
            if (state != DockState.Unknown)
            {
                settingsForm.DockState = state;
            }
        }

        void ContinueLearning()
        {
            if (Model == null) return;
            StopTraining();
            InitializeWorker();
            EnableSettings(false);
            settingsForm.SetSettings(Model.Settings);

            Settings = Model.Settings;
            settingsForm.SetSettings(Settings);

            cancellationTokenSource = new CancellationTokenSource();
            CancellationToken cancellationToken = cancellationTokenSource.Token;

            kcpsPreviousTime = DateTime.Now;

            worker = new Thread(() => Worker_DoWork(this, new DoWorkEventArgs(new List<object>
            {
                Settings.SelectedAlgorithm,
                cancellationToken,
                Settings.Data,
                Settings.SelectedFilename,
                Settings.NeuronCounts,
                Settings.ActivationFunctions,
                Model,
            })));

            worker.Start();
        }

        void StartSample(string inputData, uint inputCount = 0, uint outputCount = 0)
        {
            StopTraining();
            InitializeWorker();
            EnableSettings(false);

            Settings = settingsForm.GetSettings();
            if (inputCount != 0 && outputCount != 0)
            {
                Settings.DataInputs = inputCount;
                Settings.DataOutputs = outputCount;
                Settings.DataColumns = inputCount + outputCount;
                Settings.NeuronCounts[0] = inputCount;
                Settings.NeuronCounts[(int)Settings.NeuronCounts.Count - 1] = outputCount;
            }
            Settings.Data = inputData;
            settingsForm.SetSettings(Settings);

            cancellationTokenSource = new CancellationTokenSource();
            CancellationToken cancellationToken = cancellationTokenSource.Token;

            kcpsPreviousTime = DateTime.Now;

            worker = new Thread(() => Worker_DoWork(this, new DoWorkEventArgs(new List<object>
            {
                Settings.SelectedAlgorithm,
                cancellationToken,
                Settings.Data,
                Settings.SelectedFilename,
                Settings.NeuronCounts,
                Settings.ActivationFunctions,
                null,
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
                statusIteration.Text = " ";
                statusThreadCount.Text = " ";
                statusSpeed.Text = " ";
                statusError.Text = " ";
                statusEfficiency.Text = " ";
                progressBar.Value = 0;
                resetTargets = true;
                EnableSettings(true);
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

        private void NNTrainerGuiMainForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            if (IsWorkerBusy)
            {
                cancellationTokenSource.Cancel();
                workerResetEvent.WaitOne();
            }
        }

        private void addTargetOutputRegressionToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;
            var dockWindow = DockWindowFactory.Create(EDataType.TargetOutputRegression, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
            dockWindow.Show(this.dockPanel, WeifenLuo.WinFormsUI.Docking.DockState.Float);
            dockWindowCollection.Add(dockWindow);
        }

        private void addErrorsChartToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;
            var dockWindow = DockWindowFactory.Create(EDataType.ErrorHistory, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
            dockWindow.Show(this.dockPanel, WeifenLuo.WinFormsUI.Docking.DockState.Float);
            dockWindowCollection.Add(dockWindow);
        }

        private async void startLearningToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (!string.IsNullOrEmpty(FileName) && File.Exists(FileName))
            {
                uint dataColumns = 2;

                var tuple = await Utility.LoadCsvFileToString(FileName);
                string inputString = tuple.Item1;
                dataColumns = tuple.Item2;

                StartSample(inputString, 1, dataColumns - 1);
            }
        }

        private void stopLearningToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StopTraining();
        }

        private void quadraticCubicToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTester.Properties.Resources.sqr_sqrt_1500_rows, 1, 5);
        }

        private void variousDegreePolynomials15000PatternsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTester.Properties.Resources.sqr_sqrt_15000_rows, 1, 5);
        }

        private void sineWaveToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTester.Properties.Resources.sin, 1, 1);
        }

        private void sinxx3600SamplesToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTester.Properties.Resources.SINX_per_X, 1, 1);
        }

        private void spiralToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTester.Properties.Resources.Spiral.Replace(";\r", "\r").Replace(";\n", "\n").TrimEnd(';'), 1, 1);
        }

        private void hotRollingProjectToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTester.Properties.Resources.I5.Replace(";;;;;0", ""), 4, 3);
        }

        private void hotRollingProject30282x21DatasetToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTester.Properties.Resources.F5, 7, 14);
        }

        private void statusStrip_Resize(object sender, EventArgs e)
        {
            progressBar.Width = statusStrip.Width - (statusError.Width + statusIteration.Width + statusSpeed.Width + statusEfficiency.Width + statusThreadCount.Width + 25);
        }

        private void controlToolStripMenuItem_DropDownOpening(object sender, EventArgs e)
        {
            if (!string.IsNullOrEmpty(Settings.SelectedFilename) && File.Exists(Settings.SelectedFilename))
            {
                FileName = Settings.SelectedFilename;
            }
        }

        private void controlToolStripMenuItem_Click(object sender, EventArgs e)
        {

        }

        private void toolStripMenuItem1_Click(object sender, EventArgs e)
        {

        }

        private void loadCSVToolStripMenuItem_Click(object sender, EventArgs e)
        {
            var state = BeginChangeSettings();
            settingsForm?.btnLoadCSV_Click(sender, e);
            EndChangeSettings(state);
        }

        private void showParameterMatrixToolStripButton_Click(object sender, EventArgs e)
        {
            if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;
            var dockWindow = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
            dockWindow.Show(this.dockPanel, WeifenLuo.WinFormsUI.Docking.DockState.Float);
            dockWindowCollection.Add(dockWindow);
        }

        private void showComparisonViewToolStripButton_Click(object sender, EventArgs e)
        {
            if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;
            var dockWindow = DockWindowFactory.Create(EDataType.InputOutputGraph, this, Model.NeuralNetworkParameters, Model.NeuralNetwork);
            dockWindow.Show(this.dockPanel, WeifenLuo.WinFormsUI.Docking.DockState.Float);
            dockWindowCollection.Add(dockWindow);
        }

        private void pauseLearningToolStripMenuItem_Click(object sender, EventArgs e)
        {
            IsLearningPaused = !IsLearningPaused;
        }

        private void menuToggleDockPanelCaptions_Click(object sender, EventArgs e)
        {
            DeepTrainerDockPaneCaption.DisableCaption = !menuToggleDockPanelCaptions.Checked;
            RepaintWidgets();
        }

        private void loadNeuralNetworkStateToolStripMenuItem_Click(object sender, EventArgs e)
        {
            IsLearningPaused = true;
            Model = NeuralNetworkModel.ImportXNNS(ref Settings);
            ContinueLearning();
        }

        private async void saveNeuralNetworkStateToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;
            IsLearningPaused = true;
            await Model.ExportXNNS();
        }
    }
}
