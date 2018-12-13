namespace DeepTrainerGui
{
    partial class NNTrainerGuiMainForm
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(NNTrainerGuiMainForm));
            this.btnLoadCSV = new System.Windows.Forms.Button();
            this.textBoxError = new System.Windows.Forms.TextBox();
            this.textBoxKcps = new System.Windows.Forms.TextBox();
            this.label1 = new System.Windows.Forms.Label();
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.btnErrors = new System.Windows.Forms.Button();
            this.btnRegression = new System.Windows.Forms.Button();
            this.btnStart = new System.Windows.Forms.Button();
            this.networkSetupControl1 = new DeepTrainerTesterWinForms.NetworkSetupControl();
            this.progressBar1 = new System.Windows.Forms.ProgressBar();
            this.btnStop = new System.Windows.Forms.Button();
            this.groupBox2 = new System.Windows.Forms.GroupBox();
            this.btnSample6 = new System.Windows.Forms.RadioButton();
            this.btnSample4 = new System.Windows.Forms.RadioButton();
            this.btnSample5 = new System.Windows.Forms.RadioButton();
            this.btnSample1 = new System.Windows.Forms.RadioButton();
            this.btnSample2 = new System.Windows.Forms.RadioButton();
            this.btnSample3 = new System.Windows.Forms.RadioButton();
            this.comboAlgorithm = new System.Windows.Forms.ComboBox();
            this.dockPanel = new WeifenLuo.WinFormsUI.Docking.DockPanel();
            this.groupBox1.SuspendLayout();
            this.groupBox2.SuspendLayout();
            this.SuspendLayout();
            // 
            // btnLoadCSV
            // 
            this.btnLoadCSV.Location = new System.Drawing.Point(9, 192);
            this.btnLoadCSV.Name = "btnLoadCSV";
            this.btnLoadCSV.Size = new System.Drawing.Size(75, 23);
            this.btnLoadCSV.TabIndex = 0;
            this.btnLoadCSV.Text = "Load CSV";
            this.btnLoadCSV.UseVisualStyleBackColor = true;
            this.btnLoadCSV.Click += new System.EventHandler(this.btnLoadCSV_Click);
            // 
            // textBoxError
            // 
            this.textBoxError.Location = new System.Drawing.Point(9, 316);
            this.textBoxError.Name = "textBoxError";
            this.textBoxError.Size = new System.Drawing.Size(203, 20);
            this.textBoxError.TabIndex = 32;
            // 
            // textBoxKcps
            // 
            this.textBoxKcps.Location = new System.Drawing.Point(218, 316);
            this.textBoxKcps.Name = "textBoxKcps";
            this.textBoxKcps.Size = new System.Drawing.Size(203, 20);
            this.textBoxKcps.TabIndex = 38;
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(336, 22);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(128, 13);
            this.label1.TabIndex = 39;
            this.label1.Text = "Hardware thread count = ";
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.btnErrors);
            this.groupBox1.Controls.Add(this.btnRegression);
            this.groupBox1.Controls.Add(this.btnStart);
            this.groupBox1.Controls.Add(this.networkSetupControl1);
            this.groupBox1.Controls.Add(this.progressBar1);
            this.groupBox1.Controls.Add(this.btnStop);
            this.groupBox1.Controls.Add(this.groupBox2);
            this.groupBox1.Controls.Add(this.comboAlgorithm);
            this.groupBox1.Controls.Add(this.btnLoadCSV);
            this.groupBox1.Controls.Add(this.textBoxError);
            this.groupBox1.Controls.Add(this.label1);
            this.groupBox1.Controls.Add(this.textBoxKcps);
            this.groupBox1.Dock = System.Windows.Forms.DockStyle.Top;
            this.groupBox1.Location = new System.Drawing.Point(0, 0);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(636, 370);
            this.groupBox1.TabIndex = 42;
            this.groupBox1.TabStop = false;
            this.groupBox1.Text = "Network Parameters";
            // 
            // btnErrors
            // 
            this.btnErrors.Location = new System.Drawing.Point(427, 192);
            this.btnErrors.Name = "btnErrors";
            this.btnErrors.Size = new System.Drawing.Size(112, 23);
            this.btnErrors.TabIndex = 52;
            this.btnErrors.Text = "Errors Chart";
            this.btnErrors.UseVisualStyleBackColor = true;
            this.btnErrors.Click += new System.EventHandler(this.btnErrors_Click);
            // 
            // btnRegression
            // 
            this.btnRegression.Location = new System.Drawing.Point(309, 192);
            this.btnRegression.Name = "btnRegression";
            this.btnRegression.Size = new System.Drawing.Size(112, 23);
            this.btnRegression.TabIndex = 51;
            this.btnRegression.Text = "Output Regression";
            this.btnRegression.UseVisualStyleBackColor = true;
            this.btnRegression.Click += new System.EventHandler(this.btnRegression_Click);
            // 
            // btnStart
            // 
            this.btnStart.Location = new System.Drawing.Point(90, 192);
            this.btnStart.Name = "btnStart";
            this.btnStart.Size = new System.Drawing.Size(75, 23);
            this.btnStart.TabIndex = 50;
            this.btnStart.Text = "Start";
            this.btnStart.UseVisualStyleBackColor = true;
            this.btnStart.Click += new System.EventHandler(this.btnStart_Click);
            // 
            // networkSetupControl1
            // 
            this.networkSetupControl1.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
            | System.Windows.Forms.AnchorStyles.Right)));
            this.networkSetupControl1.DataColumns = ((uint)(2u));
            this.networkSetupControl1.DataInputs = ((uint)(1u));
            this.networkSetupControl1.DataOutputs = ((uint)(1u));
            this.networkSetupControl1.Location = new System.Drawing.Point(9, 46);
            this.networkSetupControl1.MaximumSize = new System.Drawing.Size(622, 125);
            this.networkSetupControl1.MinimumSize = new System.Drawing.Size(622, 125);
            this.networkSetupControl1.Name = "networkSetupControl1";
            this.networkSetupControl1.Size = new System.Drawing.Size(622, 125);
            this.networkSetupControl1.TabIndex = 49;
            // 
            // progressBar1
            // 
            this.progressBar1.Location = new System.Drawing.Point(9, 342);
            this.progressBar1.Name = "progressBar1";
            this.progressBar1.Size = new System.Drawing.Size(583, 16);
            this.progressBar1.Step = 1;
            this.progressBar1.Style = System.Windows.Forms.ProgressBarStyle.Continuous;
            this.progressBar1.TabIndex = 48;
            // 
            // btnStop
            // 
            this.btnStop.Location = new System.Drawing.Point(171, 192);
            this.btnStop.Name = "btnStop";
            this.btnStop.Size = new System.Drawing.Size(75, 23);
            this.btnStop.TabIndex = 47;
            this.btnStop.Text = "Stop";
            this.btnStop.UseVisualStyleBackColor = true;
            this.btnStop.Click += new System.EventHandler(this.btnStop_Click);
            // 
            // groupBox2
            // 
            this.groupBox2.Controls.Add(this.btnSample6);
            this.groupBox2.Controls.Add(this.btnSample4);
            this.groupBox2.Controls.Add(this.btnSample5);
            this.groupBox2.Controls.Add(this.btnSample1);
            this.groupBox2.Controls.Add(this.btnSample2);
            this.groupBox2.Controls.Add(this.btnSample3);
            this.groupBox2.Location = new System.Drawing.Point(9, 221);
            this.groupBox2.Name = "groupBox2";
            this.groupBox2.Size = new System.Drawing.Size(506, 89);
            this.groupBox2.TabIndex = 46;
            this.groupBox2.TabStop = false;
            this.groupBox2.Text = "Train Sample Datasets";
            // 
            // btnSample6
            // 
            this.btnSample6.Appearance = System.Windows.Forms.Appearance.Button;
            this.btnSample6.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.btnSample6.Location = new System.Drawing.Point(256, 26);
            this.btnSample6.Name = "btnSample6";
            this.btnSample6.Size = new System.Drawing.Size(75, 52);
            this.btnSample6.TabIndex = 46;
            this.btnSample6.Text = "Sin(x)/x";
            this.btnSample6.UseVisualStyleBackColor = true;
            this.btnSample6.Click += new System.EventHandler(this.btnSample6_Click);
            // 
            // btnSample4
            // 
            this.btnSample4.Appearance = System.Windows.Forms.Appearance.Button;
            this.btnSample4.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.btnSample4.Location = new System.Drawing.Point(337, 26);
            this.btnSample4.Name = "btnSample4";
            this.btnSample4.Size = new System.Drawing.Size(75, 52);
            this.btnSample4.TabIndex = 44;
            this.btnSample4.Text = "Hot Rolling 30282x7";
            this.btnSample4.UseVisualStyleBackColor = true;
            this.btnSample4.Click += new System.EventHandler(this.btnSample4_Click);
            // 
            // btnSample5
            // 
            this.btnSample5.Appearance = System.Windows.Forms.Appearance.Button;
            this.btnSample5.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.btnSample5.Location = new System.Drawing.Point(418, 26);
            this.btnSample5.Name = "btnSample5";
            this.btnSample5.Size = new System.Drawing.Size(75, 52);
            this.btnSample5.TabIndex = 45;
            this.btnSample5.Text = "Hot Rolling 30282x21";
            this.btnSample5.UseVisualStyleBackColor = true;
            this.btnSample5.Click += new System.EventHandler(this.btnSample5_Click);
            // 
            // btnSample1
            // 
            this.btnSample1.Appearance = System.Windows.Forms.Appearance.Button;
            this.btnSample1.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.btnSample1.Location = new System.Drawing.Point(13, 26);
            this.btnSample1.Name = "btnSample1";
            this.btnSample1.Size = new System.Drawing.Size(75, 52);
            this.btnSample1.TabIndex = 41;
            this.btnSample1.Text = "Quadratic, Cubic 1500 rows";
            this.btnSample1.UseVisualStyleBackColor = true;
            this.btnSample1.Click += new System.EventHandler(this.btnSample1_Click);
            // 
            // btnSample2
            // 
            this.btnSample2.Appearance = System.Windows.Forms.Appearance.Button;
            this.btnSample2.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.btnSample2.Location = new System.Drawing.Point(94, 26);
            this.btnSample2.Name = "btnSample2";
            this.btnSample2.Size = new System.Drawing.Size(75, 52);
            this.btnSample2.TabIndex = 42;
            this.btnSample2.Text = "Quadratic, Cubic 15000 rows";
            this.btnSample2.UseVisualStyleBackColor = true;
            this.btnSample2.Click += new System.EventHandler(this.btnSample2_Click);
            // 
            // btnSample3
            // 
            this.btnSample3.Appearance = System.Windows.Forms.Appearance.Button;
            this.btnSample3.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.btnSample3.Location = new System.Drawing.Point(175, 26);
            this.btnSample3.Name = "btnSample3";
            this.btnSample3.Size = new System.Drawing.Size(75, 52);
            this.btnSample3.TabIndex = 43;
            this.btnSample3.Text = "Sine wave";
            this.btnSample3.UseVisualStyleBackColor = true;
            this.btnSample3.Click += new System.EventHandler(this.btnSample3_Click);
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
            this.comboAlgorithm.Location = new System.Drawing.Point(9, 19);
            this.comboAlgorithm.Name = "comboAlgorithm";
            this.comboAlgorithm.Size = new System.Drawing.Size(321, 21);
            this.comboAlgorithm.TabIndex = 40;
            // 
            // dockPanel
            // 
            this.dockPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.dockPanel.Location = new System.Drawing.Point(0, 370);
            this.dockPanel.Name = "dockPanel";
            this.dockPanel.Size = new System.Drawing.Size(636, 337);
            this.dockPanel.TabIndex = 42;
            this.dockPanel.ContentAdded += new System.EventHandler<WeifenLuo.WinFormsUI.Docking.DockContentEventArgs>(this.dockPanel_ContentAdded);
            this.dockPanel.ContentRemoved += new System.EventHandler<WeifenLuo.WinFormsUI.Docking.DockContentEventArgs>(this.dockPanel_ContentRemoved);
            // 
            // NNTrainerGuiMainForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(636, 707);
            this.Controls.Add(this.dockPanel);
            this.Controls.Add(this.groupBox1);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.IsMdiContainer = true;
            this.MinimumSize = new System.Drawing.Size(652, 39);
            this.Name = "NNTrainerGuiMainForm";
            this.Text = "DeepTrainer Test Application";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.NNTrainerGuiMainForm_FormClosing);
            this.Load += new System.EventHandler(this.NNTrainerGuiMainForm_Load);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            this.groupBox2.ResumeLayout(false);
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button btnLoadCSV;
        private System.Windows.Forms.TextBox textBox16;
        private System.Windows.Forms.TextBox textBoxError;
        private System.Windows.Forms.TextBox textBoxKcps;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.ComboBox comboAlgorithm;
        private System.Windows.Forms.RadioButton btnSample5;
        private System.Windows.Forms.RadioButton btnSample4;
        private System.Windows.Forms.RadioButton btnSample3;
        private System.Windows.Forms.RadioButton btnSample2;
        private System.Windows.Forms.RadioButton btnSample1;
        private System.Windows.Forms.GroupBox groupBox2;
        private System.Windows.Forms.Button btnStop;
        private System.Windows.Forms.ProgressBar progressBar1;
        private System.Windows.Forms.RadioButton btnSample6;
        private DeepTrainerTesterWinForms.NetworkSetupControl networkSetupControl1;
        private System.Windows.Forms.Button btnStart;
        public WeifenLuo.WinFormsUI.Docking.DockPanel dockPanel;
        private System.Windows.Forms.Button btnErrors;
        private System.Windows.Forms.Button btnRegression;
    }
}

