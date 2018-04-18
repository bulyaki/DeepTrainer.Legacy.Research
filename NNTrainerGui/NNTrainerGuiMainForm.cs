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

namespace NNTrainerGui
{
    public partial class NNTrainerGuiMainForm : Form
    {
        public List<uint> parameters = new List<uint> { 1, 10, 10, 10, 5 };
        public NeuralNetwork network;
        public NeuralNetworkTrainer trainer;

        public NNTrainerGuiMainForm()
        {
            InitializeComponent();
            parameters = new List<uint> { 1, 10, 10, 10, 5 };
            network = new NeuralNetwork(parameters);
            trainer = new NeuralNetworkTrainer(network);

        }

        async Task<double> Learn()
        {
            return await Task.Run(() =>
            {
                network.Learn();
                return network.GetError();
            });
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
                    string output = "Iteration = " + i.ToString() + ", Error = " + network.GetError().ToString("R") + "\r\n";
                    textBox1.AppendText(output);
                    Console.Write(output);
                }
            }
        }
    }
}
