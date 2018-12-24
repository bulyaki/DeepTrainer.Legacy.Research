//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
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

namespace DeepTrainerGui
{
    using DeepTrainerTesterWinForms.Interfaces;
    using DeepTrainer.Disposable;
    using System.IO;
    using DeepTrainerTesterWinForms;
    using WeifenLuo.WinFormsUI.Docking;
    using OxyPlot.Series;
    using DeepTrainerTesterWinForms.Properties;

    public partial class DeepTrainerGuiMainForm : Form, IDataProvider
    {
        [DllImport("kernel32.dll")]
        static extern uint GetCurrentThreadId();
        CancellationTokenSource cancellationTokenSource = new CancellationTokenSource();
        internal static DeepTrainerTheme DockPanelSuiteTheme;
        private readonly SynchronizationContext synchronizationContext;
        private DateTime previousTime = DateTime.Now;
        private DateTime kcpsPreviousTime = DateTime.Now;
        private string fileName = "";
        private string FileName { get { return fileName; } set { if (!string.IsNullOrEmpty(value) && File.Exists(value)) { startLearningToolStripButton.Enabled = startLearningToolStripMenuItem.Enabled = true; fileName = value; } else { startLearningToolStripButton.Enabled = startLearningToolStripMenuItem.Enabled = false; }    } }
        private uint currentOutput = 0;
        private uint maxIterations = 100000;
        object mutex2 = new object();
        SettingsForm settingsForm;
        public List<uint> neuronCounts;
        public NeuralNetwork currentNetwork;
        public NeuralNetworkParameters currentParameters;
        public ITrainingAlgorithm currentAlgorithm;
        private List<DataVisualizationBase> dockWindowCollection = new List<DataVisualizationBase>();
        public double MeanSquareError = 0;
        public uint iteration = 0;
        List<double> errorList = new List<double>();
        List<List<ScatterPoint>> regressionPoints = new List<List<ScatterPoint>>();
        private List<List<List<ScatterPoint>>> comparisonPoints = new List<List<List<ScatterPoint>>>();
        bool resetTargets = true;
        List<Task> runningTasks = new List<Task>();
        Matrix tempTargets;
        Matrix tempOutputs;
        Thread worker = null;
        bool IsLearningPaused = false;
        public uint DataColumnCount { get; set; } = 2;
        public List<uint> NeuronCount { get; set; } = new List<uint>();
        public List<ActivationType> ActivationFunctions { get; set; } = new List<ActivationType>();
        public String SelectedFilename { get; set; } = "";
        public uint SelectedAlgorithm { get; set; }
        public uint NumberOfIterations { get; set; } = 10000;

        public static event EventHandler<ProgressChangedEventArgs> ProgressEvent;
        delegate void InitializationReadyEventHandler(AlgorithmInitializationEventArgs args);
        event InitializationReadyEventHandler OnInitializationReady;

        private AutoResetEvent workerResetEvent = new AutoResetEvent(false);
        bool IsWorkerBusy = false;

        #region IDataProvider implementation

        public object SharedProviderMutex { get; set; } = new object();

        public object GetData(EDataType dataType)
        {
            if (Monitor.TryEnter(SharedProviderMutex, 100))
            {
                try
                {
                    if (currentAlgorithm == null || currentParameters == null) return null;
                    switch (dataType)
                    {
                        case EDataType.TargetOutputRegression:
                            return Tuple.Create<List<List<ScatterPoint>>, NeuralNetworkParameters>(regressionPoints, currentParameters);
                        case EDataType.ErrorHistory:
                            return Tuple.Create<uint, double>(iteration, errorList.LastOrDefault());
                        case EDataType.LayerParameterMatrix:
                            return currentAlgorithm.GetNeuralNetwork();
                        case EDataType.InputOutputGraph:
                            return Tuple.Create<List<List<List<ScatterPoint>>>, NeuralNetworkParameters>(comparisonPoints, currentParameters);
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

        public DeepTrainerGuiMainForm()
        {
            InitializeComponent();
            synchronizationContext = SynchronizationContext.Current;
            startLearningToolStripButton.Enabled = startLearningToolStripMenuItem.Enabled = false;
            DockPanelSuiteTheme = new DeepTrainerTheme(Utility.Decompress(Resources.vs2015light_vstheme));
            DockPanelSuiteTheme.Apply(this.dockPanel);
            OnInitializationReady += AlgorithmInitializationReady;
        }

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
            });
            
            settingsForm.Show(this.dockPanel, DockState.DockTop, settingsForm.Bounds);
            settingsForm.SetBounds(settingsForm.Bounds.X, settingsForm.Bounds.Y, settingsForm.Bounds.Width, 250);
            settingsForm.DockPanel.DockTopPortion = 250;
            settingsForm.AutoHidePortion = 250;

            // Initialize the settings form
            SelectedAlgorithm = 4;
            settingsForm.comboAlgorithm.SelectedIndex = (int)SelectedAlgorithm;
            settingsForm.SelectedAlgorithm = SelectedAlgorithm;
            settingsForm.networkSetupControl1.DataInputs = 1;
            settingsForm.networkSetupControl1.DataOutputs = 1;
            settingsForm.networkSetupControl1.DataColumns = 2;
            settingsForm.NeuronCount = NeuronCount = new List<uint> { 1, 32, 32, 32, 1 };
            settingsForm.ActivationFunctions = ActivationFunctions = new List<ActivationType> { ActivationType.Linear, ActivationType.PReLU, ActivationType.PReLU, ActivationType.PReLU, ActivationType.HyperbolicTangent };
            settingsForm.NumberOfIterations = NumberOfIterations = 10000;

            settingsForm.NormalizationLowerBound = -0.9f;
            settingsForm.NormalizationUpperBound = 0.9f;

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

        private void Worker_DoWork(object sender, DoWorkEventArgs e)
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
                if (args.Count != 6) return;
                uint selectedAlgorithm = (uint)args[0];
                CancellationToken ct = (CancellationToken)args[1];
                string input = (string)args[2];
                string fileName = (string)args[3];
                List<uint> neurons = (List<uint>)args[4];
                List<ActivationType> activations = (List<ActivationType>)args[5];
                uint dataColumns = 2;
                uint inputCount = neurons[0];
                uint outputCount = neurons[neurons.Count - 1];

                if (string.IsNullOrEmpty(input))
                {
                    input = Utility.LoadCsvFileToString(fileName, out dataColumns);
                    outputCount = neurons[neurons.Count - 1] = dataColumns - inputCount;
                }

                var trainStartTime = DateTime.Now;
                using (var parameters = InitializeParameters(input, neurons, activations))
                {
                    currentParameters = parameters;
                    using (var network = InitializeNetwork(parameters))
                    {
                        currentNetwork = network;
                        using (ITrainingAlgorithm algorithm = InitializeAlgorithm(selectedAlgorithm, network))
                        {
                            currentAlgorithm = algorithm;
                            if (OnInitializationReady != null)
                            {
                                OnInitializationReady(new AlgorithmInitializationEventArgs(input, inputCount, outputCount));
                            }
                            for (iteration = 0; iteration < maxIterations; iteration++)
                            {
                                while (IsLearningPaused && !ct.IsCancellationRequested && !e.Cancel)
                                {
                                    Thread.Sleep(500);
                                }
                                if (ct.IsCancellationRequested || e.Cancel) return;
                                var timeNow = DateTime.Now;

                                MeanSquareError = algorithm.Learn();

                                if ((DateTime.Now - kcpsPreviousTime) >= TimeSpan.FromMilliseconds(2000))
                                {
                                    ulong connections = algorithm.GetConnections();
                                    ulong kcps = (ulong)connections / (ulong)(DateTime.Now - trainStartTime).TotalMilliseconds;

                                    synchronizationContext.Post(new SendOrPostCallback((o) =>
                                    {
                                        statusIteration.Text = "| Iteration = " + iteration.ToString();
                                        statusSpeed.Text = "| Speed = " + kcps.ToString() + "kCpS";
                                        statusError.Text = "| Error = " + MeanSquareError.ToString("R");
                                    }), null);
                                    kcpsPreviousTime = DateTime.Now;
                                }

#if DEBUG
                                if (iteration % 2 == 0)
#else
                                if (iteration % 5 == 0)
#endif
                                {
                                    Task.Run(() =>
                                    {
                                        UpdateVisualizationData(ct);
                                    });
                                }

                                if (iteration % (maxIterations / 100) == 0)
                                {
                                    localProgressEvent(this, new ProgressChangedEventArgs((int)(iteration / 1000), null));
                                }
                            }
                            currentAlgorithm = null;
                        }
                        currentNetwork = null;
                    }
                    currentParameters = null;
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
            }
        }

        NeuralNetworkParameters InitializeParameters(string inputData, List<uint> neurons, List<ActivationType> activations)
        {
            DataTable data = Utility.LoadCSVFromString(inputData);
            settingsForm.networkSetupControl1.DataColumns = DataColumnCount = (uint)(int)data.Columns.Count;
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
                backpropAlgorithm.LearnRate = (float)settingsForm.counterLearnRate.Value;
                backpropAlgorithm.Momentum = (float)settingsForm.counterMomentum.Value;
                backpropAlgorithm.L2Lambda = (float)settingsForm.counterL2Lambda.Value;
            }
            else if (rpropAlgorithm != null)
            {
                rpropAlgorithm.UpdateIncrement = (float)settingsForm.counterUpdateIncrement.Value;
                rpropAlgorithm.UpdateDecrement = (float)settingsForm.counterUpdateDecrement.Value;
                rpropAlgorithm.UpdateMinimum = (float)settingsForm.counterUpdateMin.Value;
                rpropAlgorithm.UpdateMaximum = (float)settingsForm.counterUpdateMax.Value;
            }

            synchronizationContext.Post(new SendOrPostCallback((o) =>
            {
                statusThreadCount.Text = "Hardware threads in use: " + hardwareThreadCount.ToString();
            }), null);
            return algorithm;
        }

        private void UpdateVisualizationData(CancellationToken ct)
        {
            if (Monitor.TryEnter(SharedProviderMutex))
            {
                try
                {
                    if (currentAlgorithm == null || currentNetwork == null || currentParameters == null) return;

                    bool isInputOutputGraphNeeded = dockWindowCollection.Find(v => (v as ComparisonForm) != null) != null;
                    bool isTargetOutputRegressionNeeded = dockWindowCollection.Find(v => (v as RegressionForm) != null) != null;
                    var inputCount = currentParameters.GetInputCount();
                    errorList.Add(MeanSquareError);
                    var outputCount = currentParameters.GetOutputCount();
                    if (resetTargets)
                    {
                        if (isInputOutputGraphNeeded)
                        {
                            comparisonPoints = new List<List<List<ScatterPoint>>>();
                            for (uint i = 0; i < inputCount; ++i)
                            {
                                comparisonPoints.Add(new List<List<ScatterPoint>>());
                                var tempInputs = currentNetwork.GetInputs(i);
                                for (uint j = 0; j < outputCount; ++j)
                                {
                                    var tempTargets = currentNetwork.GetTargets(j);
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
                                tempTargets = currentNetwork.GetTargets(j);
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
                            var tempInputs = currentNetwork.GetInputs(i);
                            for (uint j = 0; j < outputCount; ++j)
                            {
                                var tempOutputs = currentNetwork.GetOutputs(j);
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
                            tempOutputs = currentNetwork.GetOutputs(j);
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
        public void Initialize()
        {
            iteration = 0;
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
            settingsForm.btnLoadCSV.Enabled = enable;
            loadCSVToolStripMenuItem.Enabled = enable;
            stopLearningToolStripButton.Enabled = stopLearningToolStripMenuItem.Enabled = !enable;
            pauseLearningToolStripButton.Enabled = pauseLearningToolStripMenuItem.Enabled = !enable;
        }

        public void AlgorithmInitializationReady(AlgorithmInitializationEventArgs args)
        {
            synchronizationContext.Post(new SendOrPostCallback((o) => {
                var outputCount = args.OutputCount;
                if (currentAlgorithm == null || currentNetwork == null || currentParameters == null) return;

                if (settingsForm.chkAutoGenerateViews.Checked)
                {
                    uint maxPanes = outputCount <= 5 ? outputCount : 5;
                    var dockWindow = DockWindowFactory.Create(EDataType.ErrorHistory, this, currentParameters, currentNetwork);
                    dockWindowCollection.Add(dockWindow);
                    dockWindow.Show(this.dockPanel, DockState.Document);

                    if (settingsForm.chkAutoGenerate3DParameterViews.Enabled && settingsForm.chkAutoGenerate3DParameterViews.Checked)
                    {
                        var topDockWindow = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, currentParameters, currentNetwork);
                        dockWindowCollection.Add(topDockWindow);
                        topDockWindow.Show(dockWindow.Pane, DockAlignment.Top, 0.2f);
                        (topDockWindow as LayerParameterVisualizationForm).layersUpDown.Value = 2;
                        (topDockWindow as LayerParameterVisualizationForm).comboParameter.SelectedIndex = 0;

                        var topDockWindow2 = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, currentParameters, currentNetwork);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.Pane, DockAlignment.Right, 1.0 / 4.0);
                        (topDockWindow2 as LayerParameterVisualizationForm).layersUpDown.Value = 2;
                        (topDockWindow2 as LayerParameterVisualizationForm).comboParameter.SelectedIndex = 1;

                        topDockWindow2 = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, currentParameters, currentNetwork);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.Pane, DockAlignment.Right, 1.0 / 3.0);
                        (topDockWindow2 as LayerParameterVisualizationForm).layersUpDown.Value = 2;
                        (topDockWindow2 as LayerParameterVisualizationForm).comboParameter.SelectedIndex = 2;

                        topDockWindow2 = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, currentParameters, currentNetwork);
                        dockWindowCollection.Add(topDockWindow2);
                        topDockWindow2.Show(topDockWindow.Pane, DockAlignment.Right, 1.0 / 2.0);
                        (topDockWindow2 as LayerParameterVisualizationForm).layersUpDown.Value = 2;
                        (topDockWindow2 as LayerParameterVisualizationForm).comboParameter.SelectedIndex = 3;
                    }

                    if (maxPanes == 1)
                    {
                        var dockWindow2 = DockWindowFactory.Create(EDataType.TargetOutputRegression, this, currentParameters, currentNetwork);
                        dockWindowCollection.Add(dockWindow2);
                        dockWindow2.Show(dockWindow.Pane, DockAlignment.Right, 0.5);
                        (dockWindow2 as RegressionForm).CurrentOutput = 0;

                        var comparisonDockWindow = DockWindowFactory.Create(EDataType.InputOutputGraph, this, currentParameters, currentNetwork);
                        dockWindowCollection.Add(comparisonDockWindow);
                        comparisonDockWindow.Show(dockWindow2.Pane, DockAlignment.Bottom, 0.5);
                        (comparisonDockWindow as ComparisonForm).CurrentInput = 0;
                        (comparisonDockWindow as ComparisonForm).CurrentOutput = 0;

                    }
                    else
                    {
                        List<RegressionForm> regressionForms = new List<RegressionForm>();
                        var dockWindow2 = DockWindowFactory.Create(EDataType.TargetOutputRegression, this, currentParameters, currentNetwork);
                        dockWindowCollection.Add(dockWindow2);
                        dockWindow2.Show(dockWindow.Pane, DockAlignment.Bottom, 0.66);
                        regressionForms.Add(dockWindow2 as RegressionForm);
                        (dockWindow2 as RegressionForm).CurrentOutput = 0;

                        DockPane previousPane = dockWindow2.Pane;
                        for (int i = 1; i < maxPanes; ++i)
                        {
                            dockWindow2 = DockWindowFactory.Create(EDataType.TargetOutputRegression, this, currentParameters, currentNetwork);
                            dockWindowCollection.Add(dockWindow2);
                            dockWindow2.Show(previousPane, DockAlignment.Right, 1.0 / ((double)maxPanes - (i - 1)));
                            regressionForms.Insert(1, dockWindow2 as RegressionForm);
                            (dockWindow2 as RegressionForm).CurrentOutput = maxPanes - (uint)i;
                            //previousPane = dockWindow2.Pane;
                        }

                        uint index = 0;
                        foreach (var form in regressionForms)
                        {
                            var comparisonDockWindow = DockWindowFactory.Create(EDataType.InputOutputGraph, this, currentParameters, currentNetwork);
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

        void StartSample(string inputData, uint inputCount = 0, uint outputCount = 0)
        {
            StopTraining();
            DockState restoreSettingsFormState = DockState.Unknown;
            if (settingsForm.DockState == DockState.DockBottomAutoHide || settingsForm.DockState == DockState.DockTopAutoHide)
            {
                restoreSettingsFormState = settingsForm.DockState;
                if (settingsForm.DockState == DockState.DockBottomAutoHide)
                {
                    settingsForm.DockState = DockState.DockBottom;
                }
                else if (settingsForm.DockState == DockState.DockTopAutoHide)
                {
                    settingsForm.DockState = DockState.DockTop;
                }
            }
            InitializeWorker();

            EnableSettings(false);

            cancellationTokenSource = new CancellationTokenSource();
            CancellationToken cancellationToken = cancellationTokenSource.Token;

            uint selectedAlgorithm = (uint)settingsForm.comboAlgorithm.SelectedIndex;
            kcpsPreviousTime = DateTime.Now;

            if (inputCount != 0 && outputCount != 0)
            {
                settingsForm.networkSetupControl1.DataColumns = inputCount + outputCount;
            }

            if (inputCount != 0)
            {
                settingsForm.networkSetupControl1.DataInputs = inputCount;
            }

            if (outputCount != 0)
            {
                settingsForm.networkSetupControl1.DataOutputs = outputCount;
            }

           
            worker = new Thread(() => Worker_DoWork(this, new DoWorkEventArgs(new List<object>
            {
                selectedAlgorithm,
                cancellationToken,
                inputData,
                FileName,
                settingsForm.networkSetupControl1.GetNeurons(),
                settingsForm.networkSetupControl1.GetActivationFunctions()
            })));

            worker.Start();

            if (restoreSettingsFormState != DockState.Unknown)
            {
                settingsForm.DockState = restoreSettingsFormState;
            }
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

                iteration = 0;
                regressionPoints.Clear();
                comparisonPoints.Clear();
                errorList.Clear();
                statusIteration.Text = " ";
                statusThreadCount.Text = " ";
                statusSpeed.Text = " ";
                statusError.Text = " ";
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
                currentNetwork = null;
                currentParameters = null;
                currentAlgorithm = null;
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
            if (currentAlgorithm == null || currentNetwork == null || currentParameters == null) return;
            var dockWindow = DockWindowFactory.Create(EDataType.TargetOutputRegression, this, currentParameters, currentNetwork);
            dockWindow.Show(this.dockPanel, WeifenLuo.WinFormsUI.Docking.DockState.Float);
            dockWindowCollection.Add(dockWindow);
        }

        private void addErrorsChartToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (currentAlgorithm == null || currentNetwork == null || currentParameters == null) return;
            var dockWindow = DockWindowFactory.Create(EDataType.ErrorHistory, this, currentParameters, currentNetwork);
            dockWindow.Show(this.dockPanel, WeifenLuo.WinFormsUI.Docking.DockState.Float);
            dockWindowCollection.Add(dockWindow);
        }

        private void startLearningToolStripMenuItem_Click(object sender, EventArgs e)
        {
            if (!string.IsNullOrEmpty(FileName) && File.Exists(FileName))
            {
                uint dataColumns = 2;
                string inputString = Utility.LoadCsvFileToString(FileName, out dataColumns);
                StartSample(inputString, 1, dataColumns - 1);
            }
        }

        private void stopLearningToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StopTraining();
        }

        private void quadraticCubicToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.sqr_sqrt_1500_rows, 1, 5);
        }

        private void variousDegreePolynomials15000PatternsToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.sqr_sqrt_15000_rows, 1, 5);
        }

        private void sineWaveToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.sin, 1, 1);
        }

        private void sinxx3600SamplesToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.SINX_per_X, 1, 1);
        }

        private void spiralToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.Spiral, 1, 1);
        }

        private void hotRollingProjectToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.I5, 4, 3);
        }

        private void hotRollingProject30282x21DatasetToolStripMenuItem_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.F5, 7, 14);
        }

        private void statusStrip_Resize(object sender, EventArgs e)
        {
            progressBar.Width = statusStrip.Width - (statusError.Width + statusIteration.Width + statusSpeed.Width + statusThreadCount.Width + 20);
        }

        private void controlToolStripMenuItem_DropDownOpening(object sender, EventArgs e)
        {
            if (!string.IsNullOrEmpty(settingsForm.SelectedFilename) && File.Exists(settingsForm.SelectedFilename))
            {
                FileName = settingsForm.SelectedFilename;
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
            settingsForm?.btnLoadCSV_Click(sender, e);
        }

        private void toolStripButton1_Click(object sender, EventArgs e)
        {
            if (currentAlgorithm == null || currentNetwork == null || currentParameters == null) return;
            var dockWindow = DockWindowFactory.Create(EDataType.LayerParameterMatrix, this, currentParameters, currentNetwork);
            dockWindow.Show(this.dockPanel, WeifenLuo.WinFormsUI.Docking.DockState.Float);
            dockWindowCollection.Add(dockWindow);
        }

        private void toolStripButton2_Click(object sender, EventArgs e)
        {
            if (currentAlgorithm == null || currentNetwork == null || currentParameters == null) return;
            var dockWindow = DockWindowFactory.Create(EDataType.InputOutputGraph, this, currentParameters, currentNetwork);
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
    }
}
