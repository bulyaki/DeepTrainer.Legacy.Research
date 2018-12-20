namespace DeepTrainerTesterWinForms
{
    partial class ComparisonForm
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(ComparisonForm));
            this.panel1 = new System.Windows.Forms.Panel();
            this.label1 = new System.Windows.Forms.Label();
            this.inputNumericUpDown = new System.Windows.Forms.NumericUpDown();
            this.label2 = new System.Windows.Forms.Label();
            this.outputNumericUpDown = new System.Windows.Forms.NumericUpDown();
            this.plotView = new OxyPlot.WindowsForms.PlotView();
            this.panel1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.inputNumericUpDown)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.outputNumericUpDown)).BeginInit();
            this.SuspendLayout();
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.label1);
            this.panel1.Controls.Add(this.inputNumericUpDown);
            this.panel1.Controls.Add(this.label2);
            this.panel1.Controls.Add(this.outputNumericUpDown);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Bottom;
            this.panel1.Location = new System.Drawing.Point(0, 434);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(532, 30);
            this.panel1.TabIndex = 3;
            // 
            // label1
            // 
            this.label1.Anchor = System.Windows.Forms.AnchorStyles.Top;
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(174, 8);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(31, 13);
            this.label1.TabIndex = 6;
            this.label1.Text = "Input";
            // 
            // inputNumericUpDown
            // 
            this.inputNumericUpDown.Anchor = System.Windows.Forms.AnchorStyles.Top;
            this.inputNumericUpDown.Location = new System.Drawing.Point(211, 7);
            this.inputNumericUpDown.Name = "inputNumericUpDown";
            this.inputNumericUpDown.Size = new System.Drawing.Size(46, 20);
            this.inputNumericUpDown.TabIndex = 5;
            this.inputNumericUpDown.ValueChanged += new System.EventHandler(this.inputNumericUpDown_ValueChanged);
            // 
            // label2
            // 
            this.label2.Anchor = System.Windows.Forms.AnchorStyles.Top;
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(263, 9);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(39, 13);
            this.label2.TabIndex = 4;
            this.label2.Text = "Output";
            // 
            // outputNumericUpDown
            // 
            this.outputNumericUpDown.Anchor = System.Windows.Forms.AnchorStyles.Top;
            this.outputNumericUpDown.Location = new System.Drawing.Point(305, 7);
            this.outputNumericUpDown.Name = "outputNumericUpDown";
            this.outputNumericUpDown.Size = new System.Drawing.Size(46, 20);
            this.outputNumericUpDown.TabIndex = 3;
            this.outputNumericUpDown.ValueChanged += new System.EventHandler(this.outputNumericUpDown_ValueChanged);
            // 
            // plotView
            // 
            this.plotView.Dock = System.Windows.Forms.DockStyle.Fill;
            this.plotView.Location = new System.Drawing.Point(0, 0);
            this.plotView.Name = "plotView";
            this.plotView.PanCursor = System.Windows.Forms.Cursors.Hand;
            this.plotView.Size = new System.Drawing.Size(532, 434);
            this.plotView.TabIndex = 4;
            this.plotView.Text = "plotView1";
            this.plotView.ZoomHorizontalCursor = System.Windows.Forms.Cursors.SizeWE;
            this.plotView.ZoomRectangleCursor = System.Windows.Forms.Cursors.SizeNWSE;
            this.plotView.ZoomVerticalCursor = System.Windows.Forms.Cursors.SizeNS;
            // 
            // ComparisonForm
            // 
            this.ClientSize = new System.Drawing.Size(532, 464);
            this.Controls.Add(this.plotView);
            this.Controls.Add(this.panel1);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Name = "ComparisonForm";
            this.Text = "Compare Outputs and Targets";
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.inputNumericUpDown)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.outputNumericUpDown)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Panel panel1;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.NumericUpDown outputNumericUpDown;
        private OxyPlot.WindowsForms.PlotView plotView;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.NumericUpDown inputNumericUpDown;
    }
}
