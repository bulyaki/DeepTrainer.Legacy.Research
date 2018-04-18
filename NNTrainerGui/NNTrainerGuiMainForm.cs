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
        public NNTrainerGuiMainForm()
        {
            InitializeComponent();
        }

        private void btnLoadCSV_Click(object sender, EventArgs e)
        {
            var parameters = new List<uint> { 1, 10, 10, 10, 5 };
            NeuralNetwork network = new NeuralNetwork(parameters);
            NeuralNetworkTrainer trainer = new NeuralNetworkTrainer(network);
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
                for (int i = 0; i < 200; i++)
                {
                    network.Learn();
                    Console.WriteLine("Error = " + network.GetError().ToString("R"));
                }
            }
        }
    }
}
