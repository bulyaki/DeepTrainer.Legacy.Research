//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Data;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using DeepTrainer.StaticGraph.Disposable;
using System.Windows.Forms;
using System.Threading;

namespace DeepTrainerTester
{
    public partial class NetworkSetupControl : UserControl
    {
        private readonly SynchronizationContext synchronizationContext;
        private List<NumericUpDown> numericUpDowns;
        private List<ComboBox> comboBoxes;
        private string[] comboItems = new string[] { "Linear", "Sigmoid", "TanH", "ArcTan", "ReLU", "PReLU", "ELU", "SoftPlus" };
        private uint dataColumns = 2;
        public uint DataColumns { get { return dataColumns; } set { dataColumns = value; SetInputsAndOutputs(); } }
        private uint dataInputs = 1;
        public uint DataInputs { get { return dataInputs; } set { dataInputs = value; SetInputs(); } }
        private uint dataOutputs = 1;
        public uint DataOutputs { get { return dataOutputs; } set { dataOutputs = value; SetOutputs(); } }

        public delegate void SetupChangedHandler(object sender, EventArgs args);
        public event SetupChangedHandler OnSetupChanged;

        public NetworkSetupControl()
        {
            InitializeComponent();
            InitializeDynamicComponents();
            synchronizationContext = SynchronizationContext.Current;
        }

        private void InitializeDynamicComponents()
        {
            numericUpDowns = new List<NumericUpDown>();
            comboBoxes = new List<ComboBox>();
            int tabIndex = 1;
            var visibleCount = trackBar1.Value;
            this.groupSetup.SuspendLayout();
            this.SuspendLayout();

            for (int i = 0; i < 10; i++)
            {
                numericUpDowns.Add(new NumericUpDown());
                comboBoxes.Add(new ComboBox());
                ((System.ComponentModel.ISupportInitialize)(this.numericUpDowns[i])).BeginInit();

                comboBoxes[i].FormattingEnabled = true;
                comboBoxes[i].Location = new System.Drawing.Point(10 + i * 60, 91);
                comboBoxes[i].Name = "comboBox" + i.ToString();
                comboBoxes[i].Size = new System.Drawing.Size(54, 21);
                comboBoxes[i].Visible = i <= visibleCount ? true : false;
                comboBoxes[i].DataSource = comboItems.Clone();
                comboBoxes[i].Font = new Font(FontFamily.GenericSansSerif, 7.0f);
                comboBoxes[i].DropDownStyle = ComboBoxStyle.DropDownList;
                comboBoxes[i].DropDownWidth = 160;
                comboBoxes[i].TabIndex = tabIndex++;
                comboBoxes[i].SelectedIndexChanged += comboBoxes_SelectedIndexChanged;

                numericUpDowns[i].Location = new System.Drawing.Point(10 + i * 60, 65);
                numericUpDowns[i].Name = "numericUpDown" + i.ToString();
                numericUpDowns[i].Size = new System.Drawing.Size(54, 20);
                numericUpDowns[i].Visible = i <= visibleCount ? true : false;
                numericUpDowns[i].Minimum = 1;
                numericUpDowns[i].Maximum = 256;
                numericUpDowns[i].Value = 16;
                numericUpDowns[i].TabIndex = tabIndex++;
                numericUpDowns[i].ValueChanged += NetworkSetupControlAny_ValueChanged;

                this.groupSetup.Controls.Add(comboBoxes[i]);
                this.groupSetup.Controls.Add(numericUpDowns[i]);
                ((System.ComponentModel.ISupportInitialize)(this.numericUpDowns[i])).EndInit();
            }

            this.groupSetup.ResumeLayout(false);
            this.groupSetup.PerformLayout();
            this.ResumeLayout(false);
            dataColumns = 2;
            numericUpDowns[0].Value = 1;
            numericUpDowns[9].Value = 1;
            comboBoxes[9].Visible = true;
            numericUpDowns[9].Visible = true;

            comboBoxes[0].SelectedIndex = 0;
            comboBoxes[0].Enabled = false;
            comboBoxes[0].Visible = false;
            comboBoxes[9].SelectedIndex = 2;

            for (int i = 1; i < 9; i++)
            {
                comboBoxes[i].SelectedIndex = 2;
            }

            numericUpDowns[0].ValueChanged += NetworkSetupControl0_ValueChanged;
            numericUpDowns[9].ValueChanged += NetworkSetupControl9_ValueChanged; ;
        }

        private void comboBoxes_SelectedIndexChanged(object sender, EventArgs e)
        {
            ComboBox cb = sender as ComboBox;
            if (cb != null)
            {
                if (chkLockActivationCombos.Checked)
                {
                    LockActivationsTo(cb.SelectedIndex);
                }
                if (OnSetupChanged != null)
                {
                    OnSetupChanged(this, EventArgs.Empty);
                }
            }
        }

        private void NetworkSetupControlAny_ValueChanged(object sender, EventArgs e)
        {
            if (OnSetupChanged != null)
            {
                OnSetupChanged(this, EventArgs.Empty);
            }
        }
        private void NetworkSetupControl0_ValueChanged(object sender, EventArgs e)
        {
            numericUpDowns[0].Maximum = DataColumns - 1;
            numericUpDowns[9].Value = DataColumns - numericUpDowns[0].Value;
            if (OnSetupChanged != null)
            {
                OnSetupChanged(this, EventArgs.Empty);
            }
        }

        private void NetworkSetupControl9_ValueChanged(object sender, EventArgs e)
        {
            numericUpDowns[9].Maximum = DataColumns - 1;
            numericUpDowns[0].Value = DataColumns - numericUpDowns[9].Value;
        }

        private void trackBar1_Scroll(object sender, EventArgs e)
        {
            int visibleCount = trackBar1.Value;
            for (int i = 1; i < 9; i++)
            {
                comboBoxes[i].Visible = i <= visibleCount ? true : false;
                numericUpDowns[i].Visible = i <= visibleCount ? true : false;
            }
            if (OnSetupChanged != null)
            {
                OnSetupChanged(this, EventArgs.Empty);
            }
        }

        private void SetInputsAndOutputs()
        {
            numericUpDowns[0].Maximum = DataColumns - 1;
            numericUpDowns[9].Maximum = DataColumns - 1;
            if (DataInputs < numericUpDowns[0].Maximum)
            {
                numericUpDowns[0].Value = DataInputs;
                numericUpDowns[9].Value = DataColumns - DataInputs;
            }
        }

        private void SetInputs()
        {
            numericUpDowns[0].Value = DataInputs;
            numericUpDowns[9].Value = DataColumns - DataInputs;
        }

        private void SetOutputs()
        {
            numericUpDowns[9].Value = DataOutputs;
            numericUpDowns[0].Value = DataColumns - DataOutputs;
        }

        public List<uint> GetNeurons()
        {
            List<uint> ret = new List<uint>();
            synchronizationContext.Send(new SendOrPostCallback((o) =>
            {
                for (int i = 0; i < 10; i++)
                {
                    if (numericUpDowns[i].Visible) ret.Add((uint)(int)numericUpDowns[i].Value);
                }
            }), null);
            return ret;
        }

        public List<ActivationType> GetActivationFunctions()
        {
            List<ActivationType> ret = new List<ActivationType>();
            synchronizationContext.Send(new SendOrPostCallback((o) =>
            {
                ret.Add(Utility.ToActivationType(comboBoxes[0].SelectedItem as String));
                for (int i = 1; i < 10; i++)
                {
                    if (comboBoxes[i].Visible) ret.Add(Utility.ToActivationType(comboBoxes[i].SelectedItem as String));
                }
            }), null);

            return ret;
        }

        private void LockActivationsTo(int index)
        {
            for (int i = 1; i < 10; i++)
            {
                comboBoxes[i].SelectedIndex = index;
            }
        }

        private void LockActivations()
        {
            LockActivationsTo(comboBoxes[9].SelectedIndex);
        }

        private void chkLockActivationCombos_CheckedChanged(object sender, EventArgs e)
        {
            if (chkLockActivationCombos.Checked)
            {
                chkLockActivationCombos.ImageIndex = 0;
                LockActivations();
            }
            else
            {
                chkLockActivationCombos.ImageIndex = 1;
            }
        }
    }
}
