namespace DeepTrainerTesterWinForms
{
    partial class SettingsForm
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(SettingsForm));
            this.comboAlgorithm = new System.Windows.Forms.ComboBox();
            this.label1 = new System.Windows.Forms.Label();
            this.btnLoadCSV = new System.Windows.Forms.Button();
            this.label2 = new System.Windows.Forms.Label();
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.numericUpDownNormalizationUpperBound = new System.Windows.Forms.NumericUpDown();
            this.label4 = new System.Windows.Forms.Label();
            this.numericUpDownNormalizationLowerBound = new System.Windows.Forms.NumericUpDown();
            this.label3 = new System.Windows.Forms.Label();
            this.networkSetupControl1 = new DeepTrainerTesterWinForms.NetworkSetupControl();
            this.chkAutoGenerateViews = new System.Windows.Forms.CheckBox();
            this.groupBox1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownNormalizationUpperBound)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownNormalizationLowerBound)).BeginInit();
            this.SuspendLayout();
            // 
            // comboAlgorithm
            // 
            this.comboAlgorithm.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.comboAlgorithm.FormattingEnabled = true;
            this.comboAlgorithm.Items.AddRange(new object[] {
            "Backpropagation",
            "Batch Backpropagation",
            "Distributed Batch Backpropagation",
            "Resilient Propagation",
            "Distributed Resilient Propagation"});
            this.comboAlgorithm.Location = new System.Drawing.Point(82, 143);
            this.comboAlgorithm.Name = "comboAlgorithm";
            this.comboAlgorithm.Size = new System.Drawing.Size(361, 21);
            this.comboAlgorithm.TabIndex = 40;
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(23, 146);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(53, 13);
            this.label1.TabIndex = 50;
            this.label1.Text = "Algorithm:";
            // 
            // btnLoadCSV
            // 
            this.btnLoadCSV.Location = new System.Drawing.Point(12, 182);
            this.btnLoadCSV.Name = "btnLoadCSV";
            this.btnLoadCSV.Size = new System.Drawing.Size(75, 23);
            this.btnLoadCSV.TabIndex = 0;
            this.btnLoadCSV.Text = "Load CSV";
            this.btnLoadCSV.UseVisualStyleBackColor = true;
            this.btnLoadCSV.Click += new System.EventHandler(this.btnLoadCSV_Click);
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(93, 187);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(68, 13);
            this.label2.TabIndex = 51;
            this.label2.Text = "Selected file:";
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.numericUpDownNormalizationUpperBound);
            this.groupBox1.Controls.Add(this.label4);
            this.groupBox1.Controls.Add(this.numericUpDownNormalizationLowerBound);
            this.groupBox1.Controls.Add(this.label3);
            this.groupBox1.Location = new System.Drawing.Point(637, 15);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(125, 120);
            this.groupBox1.TabIndex = 52;
            this.groupBox1.TabStop = false;
            this.groupBox1.Text = "Normalization range";
            // 
            // numericUpDownNormalizationUpperBound
            // 
            this.numericUpDownNormalizationUpperBound.DecimalPlaces = 2;
            this.numericUpDownNormalizationUpperBound.Increment = new decimal(new int[] {
            1,
            0,
            0,
            65536});
            this.numericUpDownNormalizationUpperBound.Location = new System.Drawing.Point(46, 54);
            this.numericUpDownNormalizationUpperBound.Maximum = new decimal(new int[] {
            15,
            0,
            0,
            65536});
            this.numericUpDownNormalizationUpperBound.Minimum = new decimal(new int[] {
            15,
            0,
            0,
            -2147418112});
            this.numericUpDownNormalizationUpperBound.Name = "numericUpDownNormalizationUpperBound";
            this.numericUpDownNormalizationUpperBound.Size = new System.Drawing.Size(74, 20);
            this.numericUpDownNormalizationUpperBound.TabIndex = 3;
            this.numericUpDownNormalizationUpperBound.ValueChanged += new System.EventHandler(this.numericUpDownNormalizationUpperBound_ValueChanged);
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(11, 56);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(20, 13);
            this.label4.TabIndex = 2;
            this.label4.Text = "To";
            // 
            // numericUpDownNormalizationLowerBound
            // 
            this.numericUpDownNormalizationLowerBound.DecimalPlaces = 2;
            this.numericUpDownNormalizationLowerBound.Increment = new decimal(new int[] {
            1,
            0,
            0,
            65536});
            this.numericUpDownNormalizationLowerBound.Location = new System.Drawing.Point(46, 28);
            this.numericUpDownNormalizationLowerBound.Maximum = new decimal(new int[] {
            15,
            0,
            0,
            65536});
            this.numericUpDownNormalizationLowerBound.Minimum = new decimal(new int[] {
            15,
            0,
            0,
            -2147418112});
            this.numericUpDownNormalizationLowerBound.Name = "numericUpDownNormalizationLowerBound";
            this.numericUpDownNormalizationLowerBound.Size = new System.Drawing.Size(74, 20);
            this.numericUpDownNormalizationLowerBound.TabIndex = 1;
            this.numericUpDownNormalizationLowerBound.ValueChanged += new System.EventHandler(this.numericUpDownNormalizationLowerBound_ValueChanged);
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(10, 30);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(30, 13);
            this.label3.TabIndex = 0;
            this.label3.Text = "From";
            // 
            // networkSetupControl1
            // 
            this.networkSetupControl1.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
            | System.Windows.Forms.AnchorStyles.Right)));
            this.networkSetupControl1.DataColumns = ((uint)(2u));
            this.networkSetupControl1.DataInputs = ((uint)(1u));
            this.networkSetupControl1.DataOutputs = ((uint)(1u));
            this.networkSetupControl1.Location = new System.Drawing.Point(12, 12);
            this.networkSetupControl1.MaximumSize = new System.Drawing.Size(622, 125);
            this.networkSetupControl1.MinimumSize = new System.Drawing.Size(622, 125);
            this.networkSetupControl1.Name = "networkSetupControl1";
            this.networkSetupControl1.Size = new System.Drawing.Size(622, 125);
            this.networkSetupControl1.TabIndex = 49;
            // 
            // checkBox1
            // 
            this.chkAutoGenerateViews.AutoSize = true;
            this.chkAutoGenerateViews.Checked = true;
            this.chkAutoGenerateViews.CheckState = System.Windows.Forms.CheckState.Checked;
            this.chkAutoGenerateViews.Location = new System.Drawing.Point(474, 145);
            this.chkAutoGenerateViews.Name = "checkBox1";
            this.chkAutoGenerateViews.Size = new System.Drawing.Size(123, 17);
            this.chkAutoGenerateViews.TabIndex = 53;
            this.chkAutoGenerateViews.Text = "Auto-generate views";
            this.chkAutoGenerateViews.UseVisualStyleBackColor = true;
            // 
            // SettingsForm
            // 
            this.ClientSize = new System.Drawing.Size(769, 217);
            this.CloseButton = false;
            this.CloseButtonVisible = false;
            this.Controls.Add(this.chkAutoGenerateViews);
            this.Controls.Add(this.groupBox1);
            this.Controls.Add(this.label2);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.networkSetupControl1);
            this.Controls.Add(this.comboAlgorithm);
            this.Controls.Add(this.btnLoadCSV);
            this.DockAreas = ((WeifenLuo.WinFormsUI.Docking.DockAreas)(((WeifenLuo.WinFormsUI.Docking.DockAreas.Float | WeifenLuo.WinFormsUI.Docking.DockAreas.DockTop) 
            | WeifenLuo.WinFormsUI.Docking.DockAreas.DockBottom)));
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
            this.HideOnClose = true;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.MinimumSize = new System.Drawing.Size(785, 0);
            this.Name = "SettingsForm";
            this.SizeGripStyle = System.Windows.Forms.SizeGripStyle.Hide;
            this.Load += new System.EventHandler(this.SettingsForm_Load);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownNormalizationUpperBound)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownNormalizationLowerBound)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        public NetworkSetupControl networkSetupControl1;
        public System.Windows.Forms.ComboBox comboAlgorithm;
        public System.Windows.Forms.Button btnLoadCSV;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.NumericUpDown numericUpDownNormalizationLowerBound;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.NumericUpDown numericUpDownNormalizationUpperBound;
        private System.Windows.Forms.Label label4;
        public System.Windows.Forms.CheckBox chkAutoGenerateViews;
    }
}
