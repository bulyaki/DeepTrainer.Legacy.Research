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
        object mutex = new object();
        object mutex2 = new object();

        public List<uint> neuronCounts;
        public NeuralNetwork network;
        public NeuralNetworkParameters parameters;
        public IAlgorithm algorithm;

        public DataTable Weight;
        public DataTable WeightGradient;
        public DataTable WeightUpdate;
        public DataTable Bias;
        public DataTable BiasGradient;
        public DataTable BiasUpdate;
        public DataTable PreviousWeightGradient;
        public DataTable PreviousWeightUpdate;
        public DataTable MetaWeightGradient;
        public DataTable PreviousBiasGradient;
        public DataTable PreviousBiasUpdate;
        public DataTable MetaBiasGradient;
        public DataTable NeuronInputs;
        public DataTable NeuronOutputs;
        public DataTable Error;
        public double MeanSquareError = 0;
        public uint iteration = 0;
        List<double> errorList = new List<double>();
        List<uint> iterationList = new List<uint>();
        List<double> targets = new List<double>();
        List<double> outputs = new List<double>();

        Matrix tempTargets;
        Matrix tempOutputs;

        MatrixInternalsForm matrixInternalsForm = new MatrixInternalsForm();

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
            comboBox2.SelectedIndex = 0;
            comboBox1.SelectedIndex = 0;
        }

        void InitializeNetwork(string filename)
        {
            ActivationType activation = ActivationType.Sigmoid;
            synchronizationContext.Send(new SendOrPostCallback((o) =>
            {
                activation = (ActivationType)comboBox2.SelectedIndex;
            }), null);
            //parameters = new NeuralNetworkParameters(filename, new List<uint> { 13, 64, 64, 8 }, activation);
            //parameters = new NeuralNetworkParameters(filename, new List<uint> { 2, 20, 20, 5 }, activation);
            /*
            parameters = new NeuralNetworkParameters(
                filename, 
                new List<uint> { 13, 64, 64, 8 },
                new List<ActivationType> { ActivationType.Linear, ActivationType.PReLU, ActivationType.PReLU, ActivationType.HyperbolicTangent });
                */

            DataTable data = LoadCsvFile(filename);

            /*
            parameters = new NeuralNetworkParameters(
                data,                                       // Path to CSV file containing Input & Target data
                new List<uint> { 13, 16, 32, 32, 16, 8 },   // Neuron count in each layer. First is number of inputs, last is number of outputs
                new List<ActivationType> {                  // List of activation functions in each layer.
                    ActivationType.Linear,                  // First represents the input layer. No activation needed here. Always Linear.
                    ActivationType.PReLU,                    // Activation functions of hidden layers
                    ActivationType.PReLU,                    // Activation functions of hidden layers
                    ActivationType.PReLU,                    // Activation functions of hidden layers
                    ActivationType.PReLU,                   // Activation functions of hidden layers
                    ActivationType.HyperbolicTangent});     // Activation function of the output layer
            */
            parameters = new NeuralNetworkParameters(
                data,                                   // Path to CSV file containing Input & Target data
                new List<uint> { 1, 8, 16, 32, 5 },        // Neuron count in each layer. First is number of inputs, last is number of outputs
                new List<ActivationType> {                  // List of activation functions in each layer.
                    ActivationType.Linear,                  // First represents the input layer. No activation needed here. Always Linear.
                    ActivationType.PReLU,                   // Activation functions of hidden layers
                    ActivationType.PReLU,                   // Activation functions of hidden layers
                    ActivationType.PReLU,                   // Activation functions of hidden layers
                    ActivationType.HyperbolicTangent});     // Activation function of the output layer
            network = new NeuralNetwork(parameters);        // Initializing the network with parameters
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

            matrixInternalsForm.textBox1.Text  = "Weight";
            matrixInternalsForm.textBox2.Text  = "WeightGradient";
            matrixInternalsForm.textBox3.Text  = "WeightUpdate";
            matrixInternalsForm.textBox4.Text  = "Bias";
            matrixInternalsForm.textBox5.Text  = "BiasGradient";
            matrixInternalsForm.textBox6.Text  = "BiasUpdate";
            matrixInternalsForm.textBox7.Text  = "PreviousWeightGradient";
            matrixInternalsForm.textBox8.Text  = "PreviousWeightUpdate";
            matrixInternalsForm.textBox9.Text  = "MetaWeightGradient";
            matrixInternalsForm.textBox10.Text = "PreviousBiasGradient";
            matrixInternalsForm.textBox11.Text = "PreviousBiasUpdate";
            matrixInternalsForm.textBox12.Text = "MetaBiasGradient";
            matrixInternalsForm.textBox13.Text = "NeuronInputs";
            matrixInternalsForm.textBox14.Text = "NeuronOutputs";
            matrixInternalsForm.textBox15.Text = "Error";
        }

        async Task<double> Learn(CancellationToken ct)
        {
            if (ct.IsCancellationRequested)
            {
                return 0;
            }
            return await Task.Run(() =>
            {
                double error = 0;
                lock (mutex)
                {
                    error = algorithm.Learn();
                }
                return error;
            }, ct);
        }

        async Task GetMatrices()
        {
            lock(mutex)
            {
                Weight = MatrixToDataTable(network.GetWeight(1));
                WeightGradient = MatrixToDataTable(network.GetWeightGradient(1));
                WeightUpdate = MatrixToDataTable(network.GetWeightUpdate(1));
                Bias = MatrixToDataTable(network.GetBias(1));
                BiasGradient = MatrixToDataTable(network.GetBiasGradient(1));
                BiasUpdate = MatrixToDataTable(network.GetBiasUpdate(1));
                PreviousWeightGradient = MatrixToDataTable(network.GetPreviousWeightGradient(1));
                PreviousWeightUpdate = MatrixToDataTable(network.GetPreviousWeightUpdate(1));
                MetaWeightGradient = MatrixToDataTable(network.GetMetaWeightGradient(1));
                PreviousBiasGradient = MatrixToDataTable(network.GetPreviousBiasGradient(1));
                PreviousBiasUpdate = MatrixToDataTable(network.GetPreviousBiasUpdate(1));
                MetaBiasGradient = MatrixToDataTable(network.GetMetaBiasGradient(1));
                NeuronInputs = MatrixToDataTable(network.GetNeuronInputs(1));
                NeuronOutputs = MatrixToDataTable(network.GetNeuronOutputs(1));
                Error = MatrixToDataTable(network.GetError(1));
            }
        }

        void FillTables(uint iteration)
        {
            var timeNow = DateTime.Now;

            if ((DateTime.Now - previousTime).Milliseconds <= 50) return;

            synchronizationContext.Post(new SendOrPostCallback((o) =>
            {
                if (matrixInternalsForm.Visible)
                {
                    matrixInternalsForm.dataGridView1.Columns.Clear();
                    matrixInternalsForm.dataGridView2.Columns.Clear();
                    matrixInternalsForm.dataGridView3.Columns.Clear();
                    matrixInternalsForm.dataGridView4.Columns.Clear();
                    matrixInternalsForm.dataGridView5.Columns.Clear();
                    matrixInternalsForm.dataGridView6.Columns.Clear();
                    matrixInternalsForm.dataGridView7.Columns.Clear();
                    matrixInternalsForm.dataGridView8.Columns.Clear();
                    matrixInternalsForm.dataGridView9.Columns.Clear();
                    matrixInternalsForm.dataGridView10.Columns.Clear();
                    matrixInternalsForm.dataGridView11.Columns.Clear();
                    matrixInternalsForm.dataGridView12.Columns.Clear();
                    matrixInternalsForm.dataGridView13.Columns.Clear();
                    matrixInternalsForm.dataGridView14.Columns.Clear();
                    matrixInternalsForm.dataGridView15.Columns.Clear();

                    lock (mutex)
                    {
                        matrixInternalsForm.dataGridView1.DataSource = new BindingSource() { DataSource = Weight };
                        matrixInternalsForm.dataGridView2.DataSource = new BindingSource() { DataSource = WeightGradient };
                        matrixInternalsForm.dataGridView3.DataSource = new BindingSource() { DataSource = WeightUpdate };
                        matrixInternalsForm.dataGridView4.DataSource = new BindingSource() { DataSource = Bias };
                        matrixInternalsForm.dataGridView5.DataSource = new BindingSource() { DataSource = BiasGradient };
                        matrixInternalsForm.dataGridView6.DataSource = new BindingSource() { DataSource = BiasUpdate };
                        matrixInternalsForm.dataGridView7.DataSource = new BindingSource() { DataSource = PreviousWeightGradient };
                        matrixInternalsForm.dataGridView8.DataSource = new BindingSource() { DataSource = PreviousWeightUpdate };
                        matrixInternalsForm.dataGridView9.DataSource = new BindingSource() { DataSource = MetaWeightGradient };
                        matrixInternalsForm.dataGridView10.DataSource = new BindingSource() { DataSource = PreviousBiasGradient };
                        matrixInternalsForm.dataGridView11.DataSource = new BindingSource() { DataSource = PreviousBiasUpdate };
                        matrixInternalsForm.dataGridView12.DataSource = new BindingSource() { DataSource = MetaBiasGradient };
                        matrixInternalsForm.dataGridView13.DataSource = new BindingSource() { DataSource = NeuronInputs };
                        matrixInternalsForm.dataGridView14.DataSource = new BindingSource() { DataSource = NeuronOutputs };
                        matrixInternalsForm.dataGridView15.DataSource = new BindingSource() { DataSource = Error };

                        matrixInternalsForm.dataGridView1.Refresh();
                        matrixInternalsForm.dataGridView2.Refresh();
                        matrixInternalsForm.dataGridView3.Refresh();
                        matrixInternalsForm.dataGridView4.Refresh();
                        matrixInternalsForm.dataGridView5.Refresh();
                        matrixInternalsForm.dataGridView6.Refresh();
                        matrixInternalsForm.dataGridView7.Refresh();
                        matrixInternalsForm.dataGridView8.Refresh();
                        matrixInternalsForm.dataGridView9.Refresh();
                        matrixInternalsForm.dataGridView10.Refresh();
                        matrixInternalsForm.dataGridView11.Refresh();
                        matrixInternalsForm.dataGridView12.Refresh();
                        matrixInternalsForm.dataGridView13.Refresh();
                        matrixInternalsForm.dataGridView14.Refresh();
                        matrixInternalsForm.dataGridView15.Refresh();
                    }
                }
            }), null);

            previousTime = timeNow;
        }

        private async void btnLoadCSV_Click(object sender, EventArgs e)
        {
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

                chart1.Series.First().ChartType = SeriesChartType.FastPoint;
                chart1.Series.First().MarkerStyle = MarkerStyle.Circle;
                chart1.Series.First().Points.DataBindXY(targets, outputs);
                chart1.Legends.Clear();
                chart2.Series.First().ChartType = SeriesChartType.FastLine;
                chart2.Series.First().MarkerStyle = MarkerStyle.Circle;
                chart2.Series.First().Points.DataBindXY(iterationList, errorList);
                chart2.Legends.Clear();
                chart2.DataBind();

                CancellationToken cancellationToken = cancellationTokenSource.Token;
                uint selection = (uint)comboBox1.SelectedIndex;
                Task.Run(() =>
                {
                    Start(selection, cancellationToken);
                }, cancellationToken);
            }
        }

        public async void Start(uint selectedAlgorithm, CancellationToken ct)
        {
            if (ct.IsCancellationRequested)
            {
                return;
            }

            var trainStartTime = DateTime.Now;
            InitializeNetwork(FileName);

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
                comboBox1.Enabled = false;
                comboBox2.Enabled = false;
                label1.Text = "Hardware thread count = " + hardwareThreadCount.ToString();
            }), null);

            for (iteration = 0; iteration < 100000; iteration++)
            {
                var timeNow = DateTime.Now;
                List<Task> tasks = new List<Task>();
                
                var task2 = Learn(ct).ContinueWith((r) => 
                {
                    MeanSquareError = r.Result;
                });
                tasks.Add(task2);

                Task.WaitAll(tasks.ToArray());


                if ((DateTime.Now - kcpsPreviousTime) >= TimeSpan.FromMilliseconds(2000))
                {
                    ulong connections = algorithm.GetConnections();
                    ulong kcps = (ulong)connections / (ulong)(DateTime.Now - trainStartTime).TotalMilliseconds;

                    synchronizationContext.Post(new SendOrPostCallback((o) =>
                    {
                        textBox1.Text = "kCpS = " + kcps.ToString();
                        textBox17.Text = "Iteration = " + iteration.ToString() + ", Error = " + MeanSquareError.ToString("R") + "\r\n";
                    }), null);
                    kcpsPreviousTime = DateTime.Now;
                }

#if DEBUG                
                if (iteration % 2 == 0)
#else
                if (iteration % 5 == 0)
#endif
                {
                    lock (mutex2)
                    {
                        errorList.Add(MeanSquareError);
                        iterationList.Add(iteration);
                        tempTargets = network.GetTargets(currentOutput);
                        tempOutputs = network.GetOutputs(currentOutput);
                        targets.Clear();
                        for (uint i = 0; i < tempTargets.Columns; i++) targets.Add(tempTargets[0, i]);
                        outputs.Clear();
                        for (uint i = 0; i < tempOutputs.Columns; i++) outputs.Add(tempOutputs[0, i]);
                    }
                    synchronizationContext.Post(new SendOrPostCallback((o) =>
                    {
                        UpdateUI(ct);
                    }), null);
                }
            }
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
                    chart2.Series.First().Points.DataBindXY(iterationList, errorList);
                    chart1.Series.First().Points.DataBindXY(targets, outputs);
                }
            }), null);
            if (matrixInternalsForm.Visible)
            {
                await GetMatrices();
                FillTables(iteration);
            }
        }

        private void chkShowInternals_CheckedChanged(object sender, EventArgs e)
        {
            if (chkShowInternals.Checked)
            {
                matrixInternalsForm.Show();
            } else
            {
                matrixInternalsForm.Hide();
            }
        }

        private void NNTrainerGuiMainForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            cancellationTokenSource.Cancel();
        }

        private void numericUpDown1_ValueChanged(object sender, EventArgs e)
        {
            var maxOutputs = parameters.GetOutputCount();
            if (numericUpDown1.Value >= maxOutputs) numericUpDown1.Value = maxOutputs - 1;
            if (numericUpDown1.Value < 0) numericUpDown1.Value = 0;
            currentOutput = (uint)numericUpDown1.Value;
        }
    }

}
