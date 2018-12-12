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
using System.Windows.Forms.DataVisualization.Charting;
using System.Runtime.InteropServices;
using System.Diagnostics;

namespace DeepTrainerGui
{
    using DeepTrainer;
    using System.Data.OleDb;
    using System.IO;

    public partial class NNTrainerGuiMainForm : Form
    {
        [DllImport("kernel32.dll")]
        static extern uint GetCurrentThreadId();
        CancellationTokenSource cancellationTokenSource = new CancellationTokenSource();

        private readonly SynchronizationContext synchronizationContext;
        private DateTime previousTime = DateTime.Now;
        private DateTime kcpsPreviousTime = DateTime.Now;
        private string FileName = string.Empty;
        private uint currentOutput = 0;
        private uint maxIterations = 100000;
        object mutex = new object();
        object mutex2 = new object();

        public List<uint> neuronCounts;
        public NeuralNetwork network;
        public NeuralNetworkParameters parameters;
        public ITrainingAlgorithm algorithm;

        public double MeanSquareError = 0;
        public uint iteration = 0;
        List<double> errorList = new List<double>();
        List<uint> iterationList = new List<uint>();
        List<double> targets = new List<double>();
        List<double> outputs = new List<double>();
        List<Task> runningTasks = new List<Task>();
        Matrix tempTargets;
        Matrix tempOutputs;
        Thread worker = null;
        public static event EventHandler<ProgressChangedEventArgs> ProgressEvent;
        private AutoResetEvent workerResetEvent = new AutoResetEvent(false);
        bool IsWorkerBusy = false;
        bool IsUIUpdating = false;
        public DataTable MatrixToDataTable(Matrix matrix)
        {
            DataTable ret = new DataTable();
            for(uint i = 0; i < matrix.Columns; ++i)
            {
                DataColumn column = ret.Columns.Add();
                
                for (uint j = 0; j < matrix.Rows; ++j)
                {
                    DataRow row = ret.Rows.Add();
                    ret.Rows[(int)j][(int)i] = matrix[j, i];
                }
            }
            return ret;
        }

        public NNTrainerGuiMainForm()
        {
            InitializeComponent();
            synchronizationContext = SynchronizationContext.Current;
            comboAlgorithm.SelectedIndex = 4;
            progressBar1.Value = 0;
            InitializeWorker();
        }

        public void InitializeWorker()
        {
            worker = null;
            IsWorkerBusy = false;
            targets.Clear();
            outputs.Clear();
            iterationList.Clear();
            errorList.Clear();
            numericUpDown1.Value = 0;
            chart1.Series.First().ChartType = SeriesChartType.FastPoint;
            chart1.Series.First().MarkerStyle = MarkerStyle.Circle;
            chart1.Series.First().Points.DataBindXY(targets, outputs);
            chart1.Legends.Clear();
            chart2.Series.First().ChartType = SeriesChartType.FastLine;
            chart2.Series.First().MarkerStyle = MarkerStyle.Circle;
            chart2.Series.First().Points.DataBindXY(iterationList, errorList);
            chart2.Legends.Clear();
            chart2.DataBind();
            comboAlgorithm.Enabled = true;
            textBoxKcps.Text = "";
            textBoxError.Text = "";
            ProgressEvent = null;
            ProgressEvent += (s, a) => { progressBar1.Value = a.ProgressPercentage; };
            progressBar1.Value = 0;
        }

        static EventHandler<ProgressChangedEventArgs> GetProgressEvent()
        {
            Thread.MemoryBarrier();
            var local = ProgressEvent;
            return local;
        }

        private void OnProgress(ProgressChangedEventArgs e)
        {
            progressBar1.Value = e.ProgressPercentage;
        }

        private void Worker_RunWorkerCompleted(object sender, RunWorkerCompletedEventArgs e)
        {
            progressBar1.Value = 100;
            IsWorkerBusy = false;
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
                if (args.Count != 5) return;
                uint selectedAlgorithm = (uint)args[0];
                CancellationToken ct = (CancellationToken)args[1];
                string input = (string)args[2];
                List<uint> neurons = (List<uint>)args[3];
                List<ActivationType> activations = (List<ActivationType>)args[4];

                var trainStartTime = DateTime.Now;
                if (string.IsNullOrEmpty(input))
                {

                    InitializeNetworkFromFilename(
                        FileName,
                        new List<uint> { 1, 64, 128, 64, 5 },
                        new List<ActivationType> {
                            ActivationType.Linear,
                            ActivationType.HyperbolicTangent,
                            ActivationType.HyperbolicTangent,
                            ActivationType.HyperbolicTangent,
                            ActivationType.HyperbolicTangent});
                }
                else
                {
                    InitializeNetworkFromString(input, neurons, activations);
                }

                InitializeAlgorithm(selectedAlgorithm);

                for (iteration = 0; iteration < maxIterations; iteration++)
                {
                    if (ct.IsCancellationRequested) return;
                    var timeNow = DateTime.Now;

                    MeanSquareError = algorithm.Learn();

                    if ((DateTime.Now - kcpsPreviousTime) >= TimeSpan.FromMilliseconds(2000))
                    {
                        ulong connections = algorithm.GetConnections();
                        ulong kcps = (ulong)connections / (ulong)(DateTime.Now - trainStartTime).TotalMilliseconds;

                        synchronizationContext.Post(new SendOrPostCallback((o) =>
                        {
                            textBoxKcps.Text = "kCpS = " + kcps.ToString();
                            textBoxError.Text = "Iteration = " + iteration.ToString() + ", Error = " + MeanSquareError.ToString("R") + "\r\n";
                        }), null);
                        kcpsPreviousTime = DateTime.Now;
                    }


#if DEBUG
                    if (iteration % 2 == 0 && !IsUIUpdating)
#else
                    if (iteration % 5 == 0 && !IsUIUpdating)
#endif
                    {
                        if (Monitor.TryEnter(mutex))
                        {
                            try
                            {
                                errorList.Add(MeanSquareError);
                                iterationList.Add(iteration);
                                tempTargets = network.GetTargets(currentOutput);
                                tempOutputs = network.GetOutputs(currentOutput);
                                targets.Clear();
                                for (uint i = 0; i < tempTargets.Columns; i++) targets.Add(tempTargets[0, i]);
                                outputs.Clear();
                                for (uint i = 0; i < tempOutputs.Columns; i++) outputs.Add(tempOutputs[0, i]);
                                synchronizationContext.Post(new SendOrPostCallback((o) =>
                                {
                                    UpdateUI(ct);
                                }), null);

                            }
                            finally
                            {
                                Monitor.Exit(mutex);
                            }
                        }
                    }
                    if (iteration % 1000 == 0)
                    {
                        localProgressEvent(this, new ProgressChangedEventArgs((int)(iteration / 1000), null));
                    }
                }
            }
            catch(ThreadAbortException tax)
            {
                //
            }
            finally
            {
                workerResetEvent.Set();
                IsWorkerBusy = false;
            }
        }

        void InitializeNetworkFromFilename(string filename, List<uint> neurons, List<ActivationType> activations)
        {
            DataTable data = LoadCsvFile(filename);

            parameters = new NeuralNetworkParameters(
                data,                                       // Path to CSV file containing Input & Target data
                new List<uint> { 1, 64, 128, 64, 5 },            // Neuron count in each layer. First is number of inputs, last is number of outputs
                new List<ActivationType> {                  // List of activation functions in each layer.
                    ActivationType.Linear,                  // First represents the input layer. No activation needed here. Always Linear.
                    ActivationType.PReLU,                   // Activation functions of hidden layers
                    ActivationType.PReLU,                   // Activation functions of hidden layers
                    ActivationType.PReLU,                   // Activation functions of hidden layers
//                    ActivationType.HyperbolicTangent,
//                    ActivationType.HyperbolicTangent,
//                    ActivationType.HyperbolicTangent,
                    ActivationType.HyperbolicTangent});     // Activation function of the output layer

            network = new NeuralNetwork(parameters);        // Initializing the network with parameters
        }

        void InitializeAlgorithm(uint selectedAlgorithm)
        {
            uint hardwareThreadCount = 1;
            switch (selectedAlgorithm)
            {
                case 0:
                    {
                        algorithm = new Backpropagation(network);
                        break;
                    }
                case 1:
                    {
                        algorithm = new BatchBackpropagation(network);
                        break;
                    }
                case 2:
                    {
                        algorithm = new DistributedBatchBackpropagation(network);
                        hardwareThreadCount = (algorithm as DistributedBatchBackpropagation).GetHardwareThreadCount();
                        break;
                    }
                case 3:
                    {
                        algorithm = new ResilientPropagation(network);
                        break;
                    }
                case 4:
                    {
                        algorithm = new DistributedResilientPropagation(network);
                        hardwareThreadCount = (algorithm as DistributedResilientPropagation).GetHardwareThreadCount();
                        break;
                    }
            }

            synchronizationContext.Post(new SendOrPostCallback((o) =>
            {
                comboAlgorithm.Enabled = false;
                label1.Text = "Hardware thread count = " + hardwareThreadCount.ToString();
            }), null);

        }
        void InitializeNetworkFromString(string inputData, List<uint> neurons, List<ActivationType> activations)
        {
            DataTable data = LoadCSVFromString(inputData);
            networkSetupControl1.DataColumns = (uint)(int)data.Columns.Count;
            parameters = new NeuralNetworkParameters(
                data,
                neurons,
                activations);

            network = new NeuralNetwork(parameters);
        }

        public static Stream StreamFromString(string s)
        {
            var stream = new MemoryStream();
            var writer = new StreamWriter(stream);
            writer.Write(s);
            writer.Flush();
            stream.Position = 0;
            return stream;
        }

        public DataTable LoadCSVFromString(String input)
        {
            DataTable dataTable = new DataTable();
            char separator = ';';
            using (Stream stream = StreamFromString(input))
            {
                using (StreamReader sr = new StreamReader(stream))
                {
                    string firstLine = sr.ReadLine();
                    int semiColonPos = firstLine.IndexOf(';');
                    if (semiColonPos < 0)
                    {
                        separator = ',';
                    }
                }
            }

            string[] rows = input.Split('\n');
            for (int i = 0; i < rows.Count() - 1; i++)
            {
                string[] rowValues = rows[i].Split(separator);
                {
                    if (i == 0)
                    {
                        for (int j = 0; j < rowValues.Count(); j++)
                        {
                            if (string.IsNullOrEmpty(rowValues[j].ToString())) break;
                            dataTable.Columns.Add(j.ToString());
                        }
                    }
                    DataRow dr = dataTable.NewRow();
                    for (int k = 0; k < rowValues.Count(); k++)
                    {
                        string tempStr = rowValues[k].ToString();
                        if (string.IsNullOrEmpty(tempStr)) break;
                        dr[k] = tempStr.Replace(',', '.');
                    }
                    dataTable.Rows.Add(dr);
                }
            }
            return dataTable;
        }

        public string LoadCsvFileToString(String fileName, out uint dataColumns)
        {
            string fulltext ="";
            char separator = ';';
            dataColumns = 2;
            if (File.Exists(fileName))
            {
                using (StreamReader sr = new StreamReader(fileName))
                {
                    string firstLine = sr.ReadLine();
                    int semiColonPos = firstLine.IndexOf(';');
                    if (semiColonPos < 0)
                    {
                        separator = ',';
                    }
                }
                using (StreamReader sr = new StreamReader(fileName))
                {
                    string firstLine = sr.ReadLine();
                    string[] columns = firstLine.Split(separator);
                    dataColumns = (uint)(int)columns.Count();
                }
                using (StreamReader sr = new StreamReader(fileName))
                {
                    fulltext = sr.ReadToEnd().ToString();
                }
            }
            return fulltext;
        }

        public DataTable LoadCsvFile(String fileName)
        {
            DataTable dataTable = new DataTable();
            string Fulltext;
            char separator = ';';
            if (File.Exists(fileName))
            {
                using (StreamReader sr = new StreamReader(fileName))
                {
                    string firstLine = sr.ReadLine();
                    int semiColonPos = firstLine.IndexOf(';');
                    if (semiColonPos < 0)
                    {
                        separator = ',';
                    }
                }
                using (StreamReader sr = new StreamReader(fileName))
                {
                    while (!sr.EndOfStream)
                    {
                        Fulltext = sr.ReadToEnd().ToString();
                        string[] rows = Fulltext.Split('\n');
                        for (int i = 0; i < rows.Count() - 1; i++)
                        {
                            string[] rowValues = rows[i].Split(separator);
                            {
                                if (i == 0)
                                {
                                    for (int j = 0; j < rowValues.Count(); j++)
                                    {
                                        if (string.IsNullOrEmpty(rowValues[j].ToString())) break;
                                        dataTable.Columns.Add(j.ToString());
                                    }
                                }
                                DataRow dr = dataTable.NewRow();
                                for (int k = 0; k < rowValues.Count(); k++)
                                {
                                    string tempStr = rowValues[k].ToString();
                                    if (string.IsNullOrEmpty(tempStr)) break;
                                    dr[k] = tempStr.Replace(',', '.');
                                }
                                dataTable.Rows.Add(dr);
                            }
                        }
                    }
                }
            }
            return dataTable;
        }

        public void Initialize()
        {
            iteration = 0;
        }

        private async void btnLoadCSV_Click(object sender, EventArgs e)
        {
            //DeepTrainerTesterWinForms.Properties.Resources.F5
            OpenFileDialog dlg = new OpenFileDialog();
            dlg.InitialDirectory = @"C:\";
            dlg.Title = "Browse CSV Files";
            dlg.CheckFileExists = true;
            dlg.CheckPathExists = true;
            dlg.DefaultExt = "csv";
            dlg.Filter = "CSV files (*.csv)|*.csv|All files (*.*)|*.*";
            dlg.FilterIndex = 1;
            dlg.RestoreDirectory = true;
            dlg.ReadOnlyChecked = true;
            dlg.ShowReadOnly = true;

            if (dlg.ShowDialog() == DialogResult.OK)
            {
                FileName = dlg.FileName;
                kcpsPreviousTime = DateTime.Now;
                errorList = new List<double>();
                iterationList = new List<uint>();

                CancellationToken cancellationToken = cancellationTokenSource.Token;
                uint selection = (uint)comboAlgorithm.SelectedIndex;

                uint dataColumns = 2;
                string inputString = LoadCsvFileToString(FileName, out dataColumns);
                networkSetupControl1.DataColumns = dataColumns;
                networkSetupControl1.DataInputs = 1;
            }
        }

        public void UpdateUI(CancellationToken ct)
        {
            if (ct.IsCancellationRequested)
            {
                return;
            }
            try
            {
                IsUIUpdating = true;
                lock (mutex2)
                {
                    chart2.Series.First().Points.DataBindXY(iterationList, errorList);
                    chart1.Series.First().Points.DataBindXY(targets, outputs);
                }
            }
            finally
            {
                IsUIUpdating = false;
            }
        }

        private void numericUpDown1_ValueChanged(object sender, EventArgs e)
        {
            var maxOutputs = parameters.GetOutputCount();
            if (numericUpDown1.Value >= maxOutputs) numericUpDown1.Value = maxOutputs - 1;
            if (numericUpDown1.Value < 0) numericUpDown1.Value = 0;
            currentOutput = (uint)numericUpDown1.Value;
        }

        void EnableSettings(bool enable)
        {
            networkSetupControl1.Enabled = enable;
            btnLoadCSV.Enabled = enable;
            btnStart.Enabled = enable;
            btnStop.Enabled = !enable;
        }

        void StartSample(string inputData, uint inputCount = 0, uint outputCount = 0)
        {
            StopTraining();
            InitializeWorker();

            EnableSettings(false);

            cancellationTokenSource = new CancellationTokenSource();
            CancellationToken cancellationToken = cancellationTokenSource.Token;

            uint selection = (uint)comboAlgorithm.SelectedIndex;
            kcpsPreviousTime = DateTime.Now;
            if (inputCount != 0 && outputCount != 0)
            {
                networkSetupControl1.DataColumns = inputCount + outputCount;
            }

            if (inputCount != 0)
            {
                networkSetupControl1.DataInputs = inputCount;
            }

            if (outputCount != 0)
            {
                networkSetupControl1.DataOutputs = outputCount;
            }

            worker = new Thread(() => Worker_DoWork(this, new DoWorkEventArgs(new List<object>
            {
                selection,
                cancellationToken,
                inputData,
                networkSetupControl1.GetNeurons(),
                networkSetupControl1.GetActivationFunctions()
            })));
            IsWorkerBusy = false;
            worker.Start();
        }

        private void btnSample1_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.sqr_sqrt_1500_rows, 1, 5);
        }

        private void btnSample2_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.sqr_sqrt_15000_rows, 1, 5);
        }

        private void btnSample3_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.sin, 1, 1);
        }

        private void btnSample4_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.I5, 4, 3);
        }

        private void btnSample5_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.F5, 7, 14);
        }

        private void btnSample6_Click(object sender, EventArgs e)
        {
            StartSample(DeepTrainerTesterWinForms.Properties.Resources.SINX_per_X, 1, 1);
        }

        private void StopTraining()
        {
            if (IsWorkerBusy)
            {
                cancellationTokenSource.Cancel();
                workerResetEvent.WaitOne();

                targets.Clear();
                outputs.Clear();
                iterationList.Clear();
                errorList.Clear();
                numericUpDown1.Value = 0;
                chart1.Series.First().ChartType = SeriesChartType.FastPoint;
                chart1.Series.First().MarkerStyle = MarkerStyle.Circle;
                chart1.Series.First().Points.DataBindXY(targets, outputs);
                chart1.Legends.Clear();
                chart2.Series.First().ChartType = SeriesChartType.FastLine;
                chart2.Series.First().MarkerStyle = MarkerStyle.Circle;
                chart2.Series.First().Points.DataBindXY(iterationList, errorList);
                chart2.Legends.Clear();
                chart2.DataBind();
                comboAlgorithm.Enabled = true;
                textBoxKcps.Text = "";
                textBoxError.Text = "";
                progressBar1.Value = 0;
                EnableSettings(true);
            }

        }

        private void btnStart_Click(object sender, EventArgs e)
        {
            uint dataColumns = 2;
            string inputString = LoadCsvFileToString(FileName, out dataColumns);
            StartSample(inputString, 1, dataColumns - 1);
        }

        private void btnStop_Click(object sender, EventArgs e)
        {
            StopTraining();
        }

        private void NNTrainerGuiMainForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            if (IsWorkerBusy)
            {
                cancellationTokenSource.Cancel();
                workerResetEvent.WaitOne();
            }
        }
    }
}
