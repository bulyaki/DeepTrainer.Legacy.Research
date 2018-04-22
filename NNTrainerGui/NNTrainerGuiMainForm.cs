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

namespace NNTrainerGui
{
    public partial class NNTrainerGuiMainForm : Form
    {
        public List<uint> parameters = new List<uint> { 1, 10, 10, 10, 5 };
        public NeuralNetwork network;
        public NeuralNetworkTrainer trainer;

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
            parameters = new List<uint> { 1, 10, 10, 10, 5 };
            network = new NeuralNetwork(parameters);
            trainer = new NeuralNetworkTrainer(network);

            textBox1.Text = "Weight";
            textBox2.Text = "WeightGradient";
            textBox3.Text = "WeightUpdate";
            textBox4.Text = "Bias";
            textBox5.Text = "BiasGradient";
            textBox6.Text = "BiasUpdate";
            textBox7.Text = "PreviousWeightGradient";
            textBox8.Text = "PreviousWeightUpdate";
            textBox9.Text = "MetaWeightGradient";
            textBox10.Text = "PreviousBiasGradient";
            textBox11.Text = "PreviousBiasUpdate";
            textBox12.Text = "MetaBiasGradient";
            textBox13.Text = "NeuronInputs";
            textBox14.Text = "NeuronOutputs";
            textBox15.Text = "Error";
        }

        async Task<double> Learn()
        {
            return await Task.Run(() =>
            {
                network.Learn();
                return network.GetError();
            });
        }

        async Task FillTables()
        {
            await Task.Factory.StartNew(() =>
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

                dataGridView1.Columns.Clear();
                dataGridView2.Columns.Clear();
                dataGridView3.Columns.Clear();
                dataGridView4.Columns.Clear();
                dataGridView5.Columns.Clear();
                dataGridView6.Columns.Clear();
                dataGridView7.Columns.Clear();
                dataGridView8.Columns.Clear();
                dataGridView9.Columns.Clear();
                dataGridView10.Columns.Clear();
                dataGridView11.Columns.Clear();
                dataGridView12.Columns.Clear();
                dataGridView13.Columns.Clear();
                dataGridView14.Columns.Clear();
                dataGridView15.Columns.Clear();

                dataGridView1.DataSource = new BindingSource() { DataSource = Weight };
                dataGridView2.DataSource = new BindingSource() { DataSource = WeightGradient };
                dataGridView3.DataSource = new BindingSource() { DataSource = WeightUpdate };
                dataGridView4.DataSource = new BindingSource() { DataSource = Bias };
                dataGridView5.DataSource = new BindingSource() { DataSource = BiasGradient };
                dataGridView6.DataSource = new BindingSource() { DataSource = BiasUpdate };
                dataGridView7.DataSource = new BindingSource() { DataSource = PreviousWeightGradient };
                dataGridView8.DataSource = new BindingSource() { DataSource = PreviousWeightUpdate };
                dataGridView9.DataSource = new BindingSource() { DataSource = MetaWeightGradient };
                dataGridView10.DataSource = new BindingSource() { DataSource = PreviousBiasGradient };
                dataGridView11.DataSource = new BindingSource() { DataSource = PreviousBiasUpdate };
                dataGridView12.DataSource = new BindingSource() { DataSource = MetaBiasGradient };
                dataGridView13.DataSource = new BindingSource() { DataSource = NeuronInputs };
                dataGridView14.DataSource = new BindingSource() { DataSource = NeuronOutputs };
                dataGridView15.DataSource = new BindingSource() { DataSource = Error };

                dataGridView1.Refresh();
                dataGridView2.Refresh();
                dataGridView3.Refresh();
                dataGridView4.Refresh();
                dataGridView5.Refresh();
                dataGridView6.Refresh();
                dataGridView7.Refresh();
                dataGridView8.Refresh();
                dataGridView9.Refresh();
                dataGridView10.Refresh();
                dataGridView11.Refresh();
                dataGridView12.Refresh();
                dataGridView13.Refresh();
                dataGridView14.Refresh();
                dataGridView15.Refresh();

            }, CancellationToken.None, TaskCreationOptions.None, TaskScheduler.FromCurrentSynchronizationContext());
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
                var data = trainer.LoadDatafile(dlg.FileName);
                network.Initialize(data);
                trainer.CreateNetwork(parameters);
                for (int i = 0; i < 10000; i++)
                {
                    double error = await Learn();
                    if (i % 20 == 0)
                    {
                        await FillTables();
                    }

                    string output = "Iteration = " + i.ToString() + ", Error = " + network.GetError().ToString("R") + "\r\n";
                    textBox17.Text = output;
                    Console.Write(output);

                }
            }
        }
    }
}
