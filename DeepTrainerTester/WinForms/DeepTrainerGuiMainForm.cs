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
        public event EventHandler<ProgressChangedEventArgs> ProgressEvent;

        #endregion

        #region private members
        // fields
        private CancellationTokenSource cancellationTokenSource = new CancellationTokenSource();
        private readonly SynchronizationContext synchronizationContext;
        private DateTime previousTime = DateTime.Now;
        private DateTime kcpsPreviousTime = DateTime.Now;
        private DateTime trainStartTime = DateTime.Now;
        private string fileName = "";
        private List<DataVisualizationBase> dockWindowCollection = new List<DataVisualizationBase>();
        private object mutex2 = new object();
        private SettingsForm settingsForm;
        private List<double> errorList = new List<double>();
        private List<List<ScatterPoint>> regressionPoints = new List<List<ScatterPoint>>();
        private List<List<List<ScatterPoint>>> comparisonPoints = new List<List<List<ScatterPoint>>>();
        private bool resetTargets = true;
        private NeuralNetwork displayedNetwork;
        private readonly Task<double?> cpuSpeed = Task.Run(() => HardwareInfo.GetCpuSpeedInGHz());
        private Matrix tempTargets;
        private Matrix tempOutputs;
        private Task worker = Task.CompletedTask;
        private volatile bool IsLearningPaused = false;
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
                            return displayedNetwork;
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

        private void NNTrainerGuiMainForm_Load(object sender, EventArgs e)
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

        private async Task Worker_DoWork(object sender, DoWorkEventArgs e)
        {
            try
            {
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
                    startIteration = Settings.CurrentIteration;
                }
                else
                {
                    Model = NeuralNetworkModel.Initialize(ref Settings, selectedAlgorithm);
                }

                var distributedBatchBackpropagation = Model.Algorithm as DistributedBatchBackpropagation;
                var distributedResilientPropagation = Model.Algorithm as DistributedResilientPropagation;
                if (distributedBatchBackpropagation != null) { hardwareThreadCount = (Model.Algorithm as DistributedBatchBackpropagation).GetHardwareThreadCount(); }
                else if (distributedResilientPropagation != null) { hardwareThreadCount = (Model.Algorithm as DistributedResilientPropagation).GetHardwareThreadCount(); }

                if (ct.IsCancellationRequested) return;
                var lastRefresh = DateTime.MinValue;
                int lastProgress = -1;
                CreateDockLayout(this, new AlgorithmInitializationEventArgs(Settings.Data, inputCount, outputCount));

                for (Settings.CurrentIteration = startIteration; Settings.CurrentIteration < Settings.NumberOfIterations; Settings.CurrentIteration++)
                {
                    while (IsLearningPaused && !ct.IsCancellationRequested && !e.Cancel)
                    {
                        await Task.Delay(50);
                    }
                    if (ct.IsCancellationRequested || e.Cancel) return;

                    // Make one learn iteration, do not continue with thread until finished
                    MeanSquareError = Model.Algorithm.Learn();
                    if (ct.IsCancellationRequested) return;

                    var completed = Settings.CurrentIteration + 1;
                    var total = Settings.NumberOfIterations;
                    if (Settings.SynchronizeViewsWithIteration || completed == total ||
                        (DateTime.Now - lastRefresh).TotalMilliseconds >= 100)
                    {
                        UpdateVisualizationData(ct);
                        lastRefresh = DateTime.Now;
                    }
                    var progress = (int)(100UL * completed / total);
                    if (progress != lastProgress)
                    {
                        ProgressEvent?.Invoke(this, new ProgressChangedEventArgs(progress, null));
                        lastProgress = progress;
                    }

                    if (completed == total || (DateTime.Now - kcpsPreviousTime) >= TimeSpan.FromSeconds(2))
                    {
                        kcpsPreviousTime = DateTime.Now;
                        UpdateStatusBar(ct);
                    }
                }
            }
            catch (Exception ex)
            {
                synchronizationContext.Post(_ => MessageBox.Show(ex.Message, "Training failed"), null);
            }
        }

        private void UpdateStatusBar(CancellationToken ct)
        {
            var elapsed = Math.Max(1, (DateTime.Now - trainStartTime).TotalMilliseconds);
            var kcps = Model.Algorithm.GetConnections() / elapsed;
            var iteration = Settings.CurrentIteration + 1;
            var error = MeanSquareError;
            var threads = hardwareThreadCount;
            var speed = cpuSpeed.Status == TaskStatus.RanToCompletion ? cpuSpeed.Result : null;
            var efficiency = speed > 0 && threads > 0
                ? (kcps / speed.Value / threads).ToString("F2") + " kCpS / GHz / Core"
                : "unavailable";
            synchronizationContext.Post(_ =>
            {
                if (ct.IsCancellationRequested || IsDisposed) return;
                statusThreadCount.Text = "Hardware threads: " + threads;
                statusIteration.Text = "Iteration = " + iteration;
                statusSpeed.Text = "Performance = " + kcps.ToString("F2") + " kCpS";
                statusEfficiency.Text = "Efficiency = " + efficiency;
                statusError.Text = "Error = " + error.ToString("R");
            }, null);
        }

        private void UpdateVisualizationData(CancellationToken ct)
        {
            if (Monitor.TryEnter(SharedProviderMutex))
            {
                try
                {
                    if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;

                    displayedNetwork = Model.Algorithm.GetNeuralNetwork();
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
                                var tempOutputs = displayedNetwork.GetOutputs((uint)j);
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
                            tempOutputs = displayedNetwork.GetOutputs((uint)j);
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

        public void CreateDockLayout(object sender, AlgorithmInitializationEventArgs args)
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

        async Task ContinueLearning()
        {
            if (Model == null) return;
            await StopTraining();
            InitializeWorker();
            EnableSettings(false);
            settingsForm.SetSettings(Model.Settings);

            Settings = Model.Settings;
            settingsForm.SetSettings(Settings);

            cancellationTokenSource?.Dispose();
            cancellationTokenSource = new CancellationTokenSource();
            CancellationToken cancellationToken = cancellationTokenSource.Token;

            kcpsPreviousTime = DateTime.Now;

            worker = Task.Run(() => Worker_DoWork(this, new DoWorkEventArgs(new List<object>
            {
                Settings.SelectedAlgorithm,
                cancellationToken,
                Settings.Data,
                Settings.SelectedFilename,
                Settings.NeuronCounts,
                Settings.ActivationFunctions,
                Model,
            })));
            await worker;
            if (!cancellationToken.IsCancellationRequested && !IsDisposed) EnableSettings(true);
        }

        async Task StartSample(string inputData, uint inputCount = 0, uint outputCount = 0)
        {
            await StopTraining();
            InitializeWorker();
            EnableSettings(false);

            IsLearningPaused = false;
            Model?.Dispose();
            Model = null;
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

            cancellationTokenSource?.Dispose();
            cancellationTokenSource = new CancellationTokenSource();
            CancellationToken cancellationToken = cancellationTokenSource.Token;

            kcpsPreviousTime = DateTime.Now;

            worker = Task.Run(() => Worker_DoWork(this, new DoWorkEventArgs(new List<object>
            {
                Settings.SelectedAlgorithm,
                cancellationToken,
                Settings.Data,
                Settings.SelectedFilename,
                Settings.NeuronCounts,
                Settings.ActivationFunctions,
                null,
            })));
            await worker;
            if (!cancellationToken.IsCancellationRequested && !IsDisposed) EnableSettings(true);
        }

        private async Task StopTraining()
        {
            cancellationTokenSource?.Cancel();
            await worker;
            Monitor.Enter(SharedProviderMutex);
            try
            {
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
                displayedNetwork = null;
                EnableSettings(true);
                foreach (var dockWindow in dockWindowCollection)
                {
                    dockWindow.Close();
                }
                dockWindowCollection.Clear();
            }
            finally
            {
                Monitor.Exit(SharedProviderMutex);
            }
        }

        private async void NNTrainerGuiMainForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            if (worker.IsCompleted)
            {
                Model?.Dispose();
                Model = null;
                return;
            }
            e.Cancel = true;
            await StopTraining();
            Close();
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

                await StartSample(inputString, 1, dataColumns - 1);
            }
        }

        private async void stopLearningToolStripMenuItem_Click(object sender, EventArgs e)
        {
            await StopTraining();
        }

        private async void quadraticCubicToolStripMenuItem_Click(object sender, EventArgs e)
        {
            await StartSample(DeepTrainerTester.Properties.Resources.sqr_sqrt_1500_rows, 1, 5);
        }

        private async void variousDegreePolynomials15000PatternsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            await StartSample(DeepTrainerTester.Properties.Resources.sqr_sqrt_15000_rows, 1, 5);
        }

        private async void sineWaveToolStripMenuItem_Click(object sender, EventArgs e)
        {
            await StartSample(DeepTrainerTester.Properties.Resources.sin, 1, 1);
        }

        private async void sinxx3600SamplesToolStripMenuItem_Click(object sender, EventArgs e)
        {
            await StartSample(DeepTrainerTester.Properties.Resources.SINX_per_X, 1, 1);
        }

        private async void spiralToolStripMenuItem_Click(object sender, EventArgs e)
        {
            await StartSample(DeepTrainerTester.Properties.Resources.Spiral.Replace(";\r", "\r").Replace(";\n", "\n").TrimEnd(';'), 1, 1);
        }

        private async void hotRollingProjectToolStripMenuItem_Click(object sender, EventArgs e)
        {
            await StartSample(DeepTrainerTester.Properties.Resources.I5.Replace(";;;;;0", ""), 4, 3);
        }

        private async void hotRollingProject30282x21DatasetToolStripMenuItem_Click(object sender, EventArgs e)
        {
            await StartSample(DeepTrainerTester.Properties.Resources.F5, 7, 14);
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

        private async void loadNeuralNetworkStateToolStripMenuItem_Click(object sender, EventArgs e)
        {
            IsLearningPaused = true;
            await StopTraining();
            var imported = NeuralNetworkModel.ImportXNNS(ref Settings);
            if (imported == null) return;
            Model?.Dispose();
            Model = imported;
            await ContinueLearning();
        }

        private async void saveNeuralNetworkStateToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (Model == null || Model.Algorithm == null || Model.NeuralNetwork == null || Model.NeuralNetworkParameters == null) return;
            IsLearningPaused = true;
            await Model.ExportXNNS();
        }
    }
}
