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

        public NeuralNetworkSettings Settings { get; set; } = new NeuralNetworkSettings();

        public float NormalizationLowerBound { get { return Settings.NormalizationLowerBound; } set { Settings.NormalizationLowerBound = value; numericUpDownNormalizationLowerBound.Value = (decimal)Settings.NormalizationLowerBound; } }
        public float NormalizationUpperBound { get { return Settings.NormalizationUpperBound; } set { Settings.NormalizationUpperBound = value; numericUpDownNormalizationUpperBound.Value = (decimal)Settings.NormalizationUpperBound; } }
        private Action<string> OnDataFileSelected;

        public void Initialize()
        {
            Text = "Setting up your neural network";
        }

        public SettingsForm(Action<string> InOnDataFileSelected, NeuralNetworkSettings settings)
        {
            InitializeComponent();
            SetSettings(settings);
            Initialize();
            OnDataFileSelected = InOnDataFileSelected;
            FormBorderStyle = FormBorderStyle.FixedToolWindow;
            comboMatrixBlockSize.SelectedIndex = 0;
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
            networkSetupControl.OnSetupChanged += NetworkSetupControl1_OnSetupChanged;
            comboAlgorithm.SelectedIndex = (int)Settings.SelectedAlgorithm;

        }

        private DockState BeginChangeSettings()
        {
            var RestoreSettingsFormState = DockState.Unknown;
            if (this.DockState == DockState.DockBottomAutoHide || this.DockState == DockState.DockTopAutoHide)
            {
                RestoreSettingsFormState = this.DockState;
                if (this.DockState == DockState.DockBottomAutoHide)
                {
                    this.DockState = DockState.DockBottom;
                }
                else if (this.DockState == DockState.DockTopAutoHide)
                {
                    this.DockState = DockState.DockTop;
                }
            }
            return RestoreSettingsFormState;
        }

        private void EndChangeSettings(DockState state)
        {
            if (state != DockState.Unknown)
            {
                this.DockState = state;
            }
        }

        public void SetSettings(NeuralNetworkSettings settings)
        {
            var state = BeginChangeSettings();
            comboAlgorithm.SelectedIndex = (int)settings.SelectedAlgorithm;

            networkSetupControl.DataColumns = settings.DataColumns;
            networkSetupControl.DataInputs = settings.DataInputs;
            networkSetupControl.DataOutputs = settings.DataOutputs;
            counterIterations.Value = Settings.NumberOfIterations;
            numericUpDownNormalizationLowerBound.Value = (decimal)settings.NormalizationLowerBound;
            numericUpDownNormalizationUpperBound.Value = (decimal)settings.NormalizationUpperBound;
            counterLearnRate.Value = (decimal)settings.LearnRate;
            counterMomentum.Value = (decimal)settings.Momentum;
            counterL2Lambda.Value = (decimal)settings.L2Lambda;
            counterUpdateIncrement.Value = (decimal)settings.UpdateIncrement;
            counterUpdateDecrement.Value = (decimal)settings.UpdateDecrement;
            counterUpdateMin.Value = (decimal)settings.UpdateMinimum;
            counterUpdateMax.Value = (decimal)settings.UpdateMaximum;
            chkAutoGenerateViews.Checked = settings.AutoGenerateViews;
            chkAutoGenerate3DParameterViews.Checked = settings.AutoGenerate3DParameterViews;
            chkSynchronizeViews.Checked = settings.SynchronizeViewsWithIteration;
            EndChangeSettings(state);
        }

        public NeuralNetworkSettings GetSettings()
        {
            var state = BeginChangeSettings();
            var settings = new NeuralNetworkSettings();
            settings.SelectedAlgorithm = (uint)comboAlgorithm.SelectedIndex;
            settings.NeuronCounts = networkSetupControl.GetNeurons();
            settings.DataInputs = Settings.NeuronCounts[0];
            settings.DataOutputs = Settings.NeuronCounts[Settings.NeuronCounts.Count - 1];
            settings.DataColumns = Settings.DataInputs + Settings.DataOutputs;
            settings.ActivationFunctions = networkSetupControl.GetActivationFunctions();
            settings.NumberOfIterations = (uint)counterIterations.Value;
            settings.NormalizationLowerBound = (float)numericUpDownNormalizationLowerBound.Value;
            settings.NormalizationUpperBound = (float)numericUpDownNormalizationUpperBound.Value;
            settings.LearnRate = (float)counterLearnRate.Value;
            settings.Momentum = (float)counterMomentum.Value;
            settings.L2Lambda = (float)counterL2Lambda.Value;
            settings.UpdateIncrement = (float)counterUpdateIncrement.Value;
            settings.UpdateDecrement = (float)counterUpdateDecrement.Value;
            settings.UpdateMinimum = (float)counterUpdateMin.Value;
            settings.UpdateMaximum = (float)counterUpdateMax.Value;
            settings.AutoGenerateViews = chkAutoGenerateViews.Checked;
            settings.AutoGenerate3DParameterViews = chkAutoGenerate3DParameterViews.Checked;
            settings.SynchronizeViewsWithIteration = chkSynchronizeViews.Checked;
            EndChangeSettings(state);
            return settings;
        }

        private void NetworkSetupControl1_OnSetupChanged(object sender, EventArgs args)
        {
            Settings.NeuronCounts = networkSetupControl.GetNeurons();
            Settings.DataInputs = Settings.NeuronCounts[0];
            Settings.DataOutputs = Settings.NeuronCounts[Settings.NeuronCounts.Count - 1];
            Settings.DataColumns = Settings.DataInputs + Settings.DataOutputs;
            Settings.ActivationFunctions = networkSetupControl.GetActivationFunctions();
        }

        private void btnAccept_Click(object sender, EventArgs e)
        {
            Settings.NeuronCounts = networkSetupControl.GetNeurons();
            Settings.ActivationFunctions = networkSetupControl.GetActivationFunctions();
            Close();
        }

        private void btnCancel_Click(object sender, EventArgs e)
        {
            Close();
        }

        public async void btnLoadCSV_Click(object sender, EventArgs e)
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
                Settings.SelectedFilename = string.Empty;
                if (File.Exists(dlg.FileName))
                {
                    uint selection = (uint)comboAlgorithm.SelectedIndex;
                    uint dataColumns = 2;
                    if (Utility.IsCSV(dlg.FileName))
                    {
                        Settings.SelectedFilename = dlg.FileName;
                        this.label2.Text = "Selected file: " + Settings.SelectedFilename;
                        var tuple = await Utility.LoadCsvFileToString(Settings.SelectedFilename);
                        string inputString = tuple.Item1;
                        dataColumns = tuple.Item2;
                        if (dataColumns > 1)
                        {
                            networkSetupControl.DataColumns = dataColumns;
                            networkSetupControl.DataInputs = 1;
                            if (OnDataFileSelected != null)
                            {
                                OnDataFileSelected(Settings.SelectedFilename);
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
            Settings.NormalizationLowerBound = (float)numericUpDownNormalizationLowerBound.Value;
        }

        private void numericUpDownNormalizationUpperBound_ValueChanged(object sender, EventArgs e)
        {
            Settings.NormalizationUpperBound = (float)numericUpDownNormalizationUpperBound.Value;
        }

        private void chkAutoGenerateViews_CheckedChanged(object sender, EventArgs e)
        {
            Settings.AutoGenerate3DParameterViews = chkAutoGenerate3DParameterViews.Enabled = chkAutoGenerateViews.Checked;
        }

        private void comboAlgorithm_SelectedIndexChanged(object sender, EventArgs e)
        {
            Settings.SelectedAlgorithm = (uint)comboAlgorithm.SelectedIndex;
            switch (Settings.SelectedAlgorithm)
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

        private void counterUpdateIncrement_ValueChanged(object sender, EventArgs e)
        {
            Settings.UpdateIncrement = (float)counterUpdateIncrement.Value;
        }

        private void counterUpdateDecrement_ValueChanged(object sender, EventArgs e)
        {
            Settings.UpdateDecrement = (float)counterUpdateDecrement.Value;
        }

        private void counterUpdateMax_ValueChanged(object sender, EventArgs e)
        {
            Settings.UpdateMaximum = (float)counterUpdateMax.Value;
        }

        private void counterUpdateMin_ValueChanged(object sender, EventArgs e)
        {
            Settings.UpdateMinimum = (float)counterUpdateMin.Value;
        }

        private void chkAutoGenerate3DParameterViews_CheckedChanged(object sender, EventArgs e)
        {
            Settings.AutoGenerate3DParameterViews = chkAutoGenerate3DParameterViews.Checked;
        }

        private void counterL2Lambda_ValueChanged(object sender, EventArgs e)
        {
            Settings.L2Lambda = (float)counterL2Lambda.Value;
        }

        private void counterLearnRate_ValueChanged(object sender, EventArgs e)
        {
            Settings.LearnRate = (float)counterLearnRate.Value;
        }

        private void counterMomentum_ValueChanged(object sender, EventArgs e)
        {
            Settings.Momentum = (float)counterMomentum.Value;
        }

        private void counterIterations_ValueChanged(object sender, EventArgs e)
        {
            Settings.NumberOfIterations = (uint)counterIterations.Value;
        }

        private void chkSynchronizeViews_CheckedChanged(object sender, EventArgs e)
        {
            Settings.SynchronizeViewsWithIteration = chkSynchronizeViews.Checked;
        }

        private void comboMatrixBlockSize_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (comboMatrixBlockSize.SelectedIndex == 0)
                Settings.MatrixPartitionBlockSize = BlockMatrixSize.block8x8;
            else
                Settings.MatrixPartitionBlockSize = BlockMatrixSize.block4x4;
        }
    }
}
