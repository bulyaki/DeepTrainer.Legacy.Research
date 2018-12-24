//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Linq;
using System.Threading;
using System.Windows.Forms;
using OxyPlot.WindowsForms;
using WeifenLuo.WinFormsUI.Docking;
using DeepTrainerTesterWinForms.Interfaces;
using DeepTrainer.Disposable;
using System.IO;
using DeepTrainerGui;

namespace DeepTrainerTesterWinForms
{
    public partial class SettingsForm : DockContent
    {
        public int HashCode { get { return (int)((object)this).GetHashCode(); } }

        #region Data shared from learn thread
        private NeuralNetworkParameters parameters = null;
        #endregion //Data shared from learn thread

        public uint DataColumnCount { get; set; } = 2;
        public List<uint> NeuronCount { get; set; } = new List<uint>();
        public List<ActivationType> ActivationFunctions { get; set; } = new List<ActivationType>();
        public String SelectedFilename { get; set; } = "";
        public uint SelectedAlgorithm { get; set; }
        public uint NumberOfIterations { get; set; } = 10000;
        private float normalizationLowerBound;
        private float normalizationUpperBound;
        public float NormalizationLowerBound { get { return normalizationLowerBound; } set { normalizationLowerBound = value; numericUpDownNormalizationLowerBound.Value = (decimal)normalizationLowerBound; } }
        public float NormalizationUpperBound { get { return normalizationUpperBound; } set { normalizationUpperBound = value; numericUpDownNormalizationUpperBound.Value = (decimal)normalizationUpperBound; } }
        private Action<string> OnDataFileSelected;
        public void Initialize()
        {
            Text = "Setting up your neural network";
        }

        public SettingsForm(Action<string> InOnDataFileSelected)
        {
            InitializeComponent();
            Initialize();
            OnDataFileSelected = InOnDataFileSelected;
            comboAlgorithm.SelectedIndex = 4;
            FormBorderStyle = FormBorderStyle.FixedToolWindow;
            //DeepTrainerGuiMainForm.DockPanelSuiteTheme.Apply(this.DockPanel);
        }

        public void Show(DockPanel dockPanel, DockState dockState, Rectangle floatWindowBounds)
        {
            Show(dockPanel, dockState);

            if (DockHandler.FloatPane == null)
            {
                DockHandler.FloatPane = dockPanel.Theme.Extender.DockPaneFactory.CreateDockPane(this, DockState.Float, false);
                DockHandler.FloatPane.FloatWindow.StartPosition = System.Windows.Forms.FormStartPosition.Manual;
            }
            if (DockHandler.PanelPane == null)
            {
                DockHandler.PanelPane = dockPanel.Theme.Extender.DockPaneFactory.CreateDockPane(this, DockState.DockTop, false);
            }
            DockHandler.PanelPane.DockWindow.Bounds = floatWindowBounds;
            DockHandler.FloatPane.FloatWindow.Bounds = floatWindowBounds;
        }

        private void SettingsForm_Load(object sender, EventArgs e)
        {
        }

        private void btnAccept_Click(object sender, EventArgs e)
        {
            NeuronCount = networkSetupControl1.GetNeurons();
            ActivationFunctions = networkSetupControl1.GetActivationFunctions();
            Close();
        }

        private void btnCancel_Click(object sender, EventArgs e)
        {
            Close();
        }

        public void btnLoadCSV_Click(object sender, EventArgs e)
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
                this.label2.Text = "Selected file: ";
                SelectedFilename = string.Empty;
                if (File.Exists(dlg.FileName))
                {
                    uint selection = (uint)comboAlgorithm.SelectedIndex;
                    uint dataColumns = 2;
                    if (Utility.IsCSV(dlg.FileName))
                    {
                        SelectedFilename = dlg.FileName;
                        this.label2.Text = "Selected file: " + SelectedFilename;
                        string inputString = Utility.LoadCsvFileToString(SelectedFilename, out dataColumns);
                        if (dataColumns > 1)
                        {
                            networkSetupControl1.DataColumns = dataColumns;
                            networkSetupControl1.DataInputs = 1;
                            if (OnDataFileSelected != null)
                            {
                                OnDataFileSelected(SelectedFilename);
                            }
                        }
                    }
                }
            }
        }

        protected override void OnFormClosing(FormClosingEventArgs e)
        {
            e.Cancel = true;
            base.OnFormClosing(e);
        }

        private void numericUpDownNormalizationLowerBound_ValueChanged(object sender, EventArgs e)
        {
            normalizationLowerBound = (float)numericUpDownNormalizationLowerBound.Value;
        }

        private void numericUpDownNormalizationUpperBound_ValueChanged(object sender, EventArgs e)
        {
            normalizationUpperBound = (float)numericUpDownNormalizationUpperBound.Value;
        }

        private void chkAutoGenerateViews_CheckedChanged(object sender, EventArgs e)
        {
            chkAutoGenerate3DParameterViews.Enabled = chkAutoGenerateViews.Checked;
        }

        private void comboAlgorithm_SelectedIndexChanged(object sender, EventArgs e)
        {
            SelectedAlgorithm = (uint)comboAlgorithm.SelectedIndex;
            switch (SelectedAlgorithm)
            {
                default:
                case 0:
                case 1:
                case 2:
                    {
                        groupBox2.Visible = true;
                        groupBoxRProp.Visible = false;
                    }
                    break;
                case 3:
                case 4:
                    {
                        groupBox2.Visible = false;
                        groupBoxRProp.Visible = true;
                    }
                    break;
            }
        }
    }
}
