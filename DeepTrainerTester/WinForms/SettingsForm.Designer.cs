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
            this.networkSetupControl1 = new DeepTrainerTesterWinForms.NetworkSetupControl();
            this.comboAlgorithm = new System.Windows.Forms.ComboBox();
            this.label1 = new System.Windows.Forms.Label();
            this.btnLoadCSV = new System.Windows.Forms.Button();
            this.label2 = new System.Windows.Forms.Label();
            this.SuspendLayout();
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
            this.comboAlgorithm.Location = new System.Drawing.Point(270, 143);
            this.comboAlgorithm.Name = "comboAlgorithm";
            this.comboAlgorithm.Size = new System.Drawing.Size(361, 21);
            this.comboAlgorithm.TabIndex = 40;
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(211, 146);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(53, 13);
            this.label1.TabIndex = 50;
            this.label1.Text = "Algorithm:";
            // 
            // btnLoadCSV
            // 
            this.btnLoadCSV.Location = new System.Drawing.Point(25, 141);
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
            this.label2.Location = new System.Drawing.Point(29, 178);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(68, 13);
            this.label2.TabIndex = 51;
            this.label2.Text = "Selected file:";
            // 
            // SettingsForm
            // 
            this.ClientSize = new System.Drawing.Size(645, 217);
            this.CloseButton = false;
            this.CloseButtonVisible = false;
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
            this.MinimumSize = new System.Drawing.Size(661, 0);
            this.Name = "SettingsForm";
            this.SizeGripStyle = System.Windows.Forms.SizeGripStyle.Hide;
            this.Load += new System.EventHandler(this.SettingsForm_Load);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        public NetworkSetupControl networkSetupControl1;
        public System.Windows.Forms.ComboBox comboAlgorithm;
        public System.Windows.Forms.Button btnLoadCSV;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Label label2;
    }
}
