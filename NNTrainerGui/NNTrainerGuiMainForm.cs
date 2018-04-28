using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using NNTrainerLib;
using System.Threading;
using System.Windows.Forms.DataVisualization.Charting;

namespace NNTrainerGui
{
    public partial class NNTrainerGuiMainForm : Form
    {
        private readonly SynchronizationContext synchronizationContext;
        private DateTime previousTime = DateTime.Now;
        private DateTime kcpsPreviousTime = DateTime.Now;
        private string FileName = string.Empty;
        object mutex = new object();
        object mutex2 = new object();


        public List<uint> neuronCounts = new List<uint> { 1, 10, 10, 10, 5 };
        public NeuralNetwork networkRProp;
        public NeuralNetwork networkBackprop;
        public NeuralNetworkParameters parametersRProp;
        public NeuralNetworkParameters parametersBackprop;
        public ResilientPropagation resilientPropagation;
        public BatchBackpropagation backpropagation;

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
        public double MeanSquareErrorRProp = 0;
        public double MeanSquareErrorBackprop = 0;
        public uint iteration = 0;
        List<double> errorListRProp = new List<double>();
        List<double> errorListBackprop = new List<double>();
        List<uint> iterationListRProp = new List<uint>();
        List<uint> iterationListBackprop = new List<uint>();
        List<double> targetsRProp = new List<double>();
        List<double> outputsRProp = new List<double>();
        List<double> targetsBackprop = new List<double>();
        List<double> outputsBackprop = new List<double>();

        Matrix tempTargetsRProp;
        Matrix tempOutputsRProp;
        Matrix tempTargetsBackprop;
        Matrix tempOutputsBackprop;

        MatrixInternalsForm matrixInternalsForm = new MatrixInternalsForm();
        RegressionForm regressionFormRProp = new RegressionForm();
        RegressionForm regressionFormBackprop = new RegressionForm();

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
            regressionFormRProp.Show();
            regressionFormBackprop.Show();
        }

        void InitializeNetwork(string filename)
        {
            parametersRProp = new NeuralNetworkParameters(filename, new List<uint> { 1, 10, 10, 10, 5 });
            networkRProp = new NeuralNetwork(parametersRProp);
            resilientPropagation = new ResilientPropagation(networkRProp);
            resilientPropagation.RPropUpdateIncrement = 1.2;
		    resilientPropagation.RPropUpdateDecrement = 0.5;
            resilientPropagation.RPropMaxUpdate = 50.0;
            resilientPropagation.RPropMinUpdate = 0.000001;


            parametersBackprop = new NeuralNetworkParameters(filename, new List<uint> { 1, 10, 10, 10, 5 });
            networkBackprop = new NeuralNetwork(parametersBackprop);
            backpropagation = new BatchBackpropagation(networkBackprop);
            backpropagation.LearnRate = 0.1;
            backpropagation.Momentum = 0.7;
            backpropagation.BatchSize = 50;
        }

        public void Initialize()
        {
            iteration = 0;

            matrixInternalsForm.textBox1.Text = "Weight";
            matrixInternalsForm.textBox2.Text = "WeightGradient";
            matrixInternalsForm.textBox3.Text = "WeightUpdate";
            matrixInternalsForm.textBox4.Text = "Bias";
            matrixInternalsForm.textBox5.Text = "BiasGradient";
            matrixInternalsForm.textBox6.Text = "BiasUpdate";
            matrixInternalsForm.textBox7.Text = "PreviousWeightGradient";
            matrixInternalsForm.textBox8.Text = "PreviousWeightUpdate";
            matrixInternalsForm.textBox9.Text = "MetaWeightGradient";
            matrixInternalsForm.textBox10.Text = "PreviousBiasGradient";
            matrixInternalsForm.textBox11.Text = "PreviousBiasUpdate";
            matrixInternalsForm.textBox12.Text = "MetaBiasGradient";
            matrixInternalsForm.textBox13.Text = "NeuronInputs";
            matrixInternalsForm.textBox14.Text = "NeuronOutputs";
            matrixInternalsForm.textBox15.Text = "Error";
        }

        async Task<double> LearnRProp()
        {
            return await Task.Run(() =>
            {
                double error = 0;
                lock (mutex)
                {
                    error = resilientPropagation.Learn();
                }
                return error;
            });
        }

        async Task<double> LearnBackprop()
        {
            return await Task.Run(() =>
            {
                double error = 0;
                lock (mutex)
                {
                    error = backpropagation.Learn();
                }
                return error;
            });
        }

        async Task GetMatrices()
        {
            lock(mutex)
            {
                Weight = MatrixToDataTable(networkRProp.GetWeight(1));
                WeightGradient = MatrixToDataTable(networkRProp.GetWeightGradient(1));
                WeightUpdate = MatrixToDataTable(networkRProp.GetWeightUpdate(1));
                Bias = MatrixToDataTable(networkRProp.GetBias(1));
                BiasGradient = MatrixToDataTable(networkRProp.GetBiasGradient(1));
                BiasUpdate = MatrixToDataTable(networkRProp.GetBiasUpdate(1));
                PreviousWeightGradient = MatrixToDataTable(networkRProp.GetPreviousWeightGradient(1));
                PreviousWeightUpdate = MatrixToDataTable(networkRProp.GetPreviousWeightUpdate(1));
                MetaWeightGradient = MatrixToDataTable(networkRProp.GetMetaWeightGradient(1));
                PreviousBiasGradient = MatrixToDataTable(networkRProp.GetPreviousBiasGradient(1));
                PreviousBiasUpdate = MatrixToDataTable(networkRProp.GetPreviousBiasUpdate(1));
                MetaBiasGradient = MatrixToDataTable(networkRProp.GetMetaBiasGradient(1));
                NeuronInputs = MatrixToDataTable(networkRProp.GetNeuronInputs(1));
                NeuronOutputs = MatrixToDataTable(networkRProp.GetNeuronOutputs(1));
                Error = MatrixToDataTable(networkRProp.GetError(1));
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
                errorListRProp = new List<double>();
                errorListBackprop = new List<double>();
                iterationListRProp = new List<uint>();
                iterationListBackprop = new List<uint>();

                regressionFormRProp.Text = "Resilient Propagation Regression";
                regressionFormRProp.chart1.Series.First().ChartType = SeriesChartType.FastLine;
                regressionFormRProp.chart1.Series.First().MarkerStyle = MarkerStyle.Circle;
                regressionFormRProp.chart1.Series.First().Points.DataBindXY(targetsRProp, outputsRProp);
                regressionFormRProp.chart1.Legends.Clear();
                regressionFormRProp.chart2.Series.First().ChartType = SeriesChartType.FastLine;
                regressionFormRProp.chart2.Series.First().MarkerStyle = MarkerStyle.Circle;
                regressionFormRProp.chart2.Series.First().Points.DataBindXY(iterationListRProp, errorListRProp);
                regressionFormRProp.chart2.Legends.Clear();
                regressionFormRProp.chart2.DataBind();

                regressionFormBackprop.Text = "Backpropagation Regression";
                regressionFormBackprop.chart1.Series.First().ChartType = SeriesChartType.FastLine;
                regressionFormBackprop.chart1.Series.First().MarkerStyle = MarkerStyle.Circle;
                regressionFormBackprop.chart1.Series.First().Points.DataBindXY(targetsBackprop, outputsBackprop);
                regressionFormBackprop.chart1.Legends.Clear();
                regressionFormBackprop.chart2.Series.First().ChartType = SeriesChartType.FastLine;
                regressionFormBackprop.chart2.Series.First().MarkerStyle = MarkerStyle.Circle;
                regressionFormBackprop.chart2.Series.First().Points.DataBindXY(iterationListRProp, errorListBackprop);
                regressionFormBackprop.chart2.Legends.Clear();
                regressionFormBackprop.chart2.DataBind();


                Thread t = new Thread(new ThreadStart(Start));
                t.Start();
            }
        }

        public async void Start()
        {
            var trainStartTime = DateTime.Now;
            InitializeNetwork(FileName);

            for (iteration = 0; iteration < 100000; iteration++)
            {
                var timeNow = DateTime.Now;
                MeanSquareErrorRProp = await LearnRProp();
                MeanSquareErrorBackprop = await LearnBackprop();

                lock (mutex2)
                {
                    errorListRProp.Add(MeanSquareErrorRProp);
                    errorListBackprop.Add(MeanSquareErrorBackprop);
                    iterationListRProp.Add(iteration);
                    iterationListBackprop.Add(iteration);
                    tempTargetsRProp = networkRProp.GetTargets(0);
                    tempOutputsRProp = networkRProp.GetOutputs(0);
                    tempTargetsBackprop = networkBackprop.GetTargets(0);
                    tempOutputsBackprop = networkBackprop.GetOutputs(0);
                }

                if ((DateTime.Now - kcpsPreviousTime) >= TimeSpan.FromMilliseconds(2000))
                {
                    var connections = resilientPropagation.GetConnections();
                    var kcps = (double)connections / (double)(DateTime.Now - trainStartTime).TotalMilliseconds;
                    synchronizationContext.Post(new SendOrPostCallback((o) =>
                    {
                        textBox18.Text = "kCpS = " + kcps.ToString();
                    }), null);
                    kcpsPreviousTime = DateTime.Now;
                }

                Task.Factory.StartNew(() => { UpdateTextBox(); });
                
                if (iteration % 20 == 0)
                {
                    Task.Factory.StartNew(() => { UpdateUI(); });
                }
            }
        }

        public void UpdateTextBox()
        {
            synchronizationContext.Post(new SendOrPostCallback((o) =>
            {
                string output = "Iteration = " + iteration.ToString() + ", Error = " + MeanSquareErrorRProp.ToString("R") + "\r\n";
                textBox17.Text = output;
                Console.Write(output);
            }), null);
        }

        public async void UpdateUI()
        {
            lock (mutex2)
            {
                targetsRProp.Clear();
                for (uint i = 0; i < tempTargetsRProp.Columns; i++) targetsRProp.Add(tempTargetsRProp[0, i]);
                outputsRProp.Clear();
                for (uint i = 0; i < tempOutputsRProp.Columns; i++) outputsRProp.Add(tempOutputsRProp[0, i]);
                targetsBackprop.Clear();
                for (uint i = 0; i < tempTargetsBackprop.Columns; i++) targetsBackprop.Add(tempTargetsBackprop[0, i]);
                outputsBackprop.Clear();
                for (uint i = 0; i < tempOutputsBackprop.Columns; i++) outputsBackprop.Add(tempOutputsBackprop[0, i]);
            }
            synchronizationContext.Post(new SendOrPostCallback((o) =>
            {
                lock (mutex2)
                {
                    regressionFormRProp.chart2.Series.First().Points.DataBindXY(iterationListRProp, errorListRProp);
                    regressionFormRProp.chart1.Series.First().Points.DataBindXY(targetsRProp, outputsRProp);
                    regressionFormBackprop.chart2.Series.First().Points.DataBindXY(iterationListBackprop, errorListBackprop);
                    regressionFormBackprop.chart1.Series.First().Points.DataBindXY(targetsBackprop, outputsBackprop);
                }
            }), null);
            await GetMatrices();
            FillTables(iteration);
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
    }
}
