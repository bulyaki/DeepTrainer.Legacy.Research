namespace DeepTrainerTesterWinForms
{
    partial class LayerParameterVisualizationForm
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
            this.openGLControl = new SharpGL.OpenGLControl();
            this.panel1 = new System.Windows.Forms.Panel();
            this.comboParameter = new System.Windows.Forms.ComboBox();
            this.label2 = new System.Windows.Forms.Label();
            this.layersUpDown = new System.Windows.Forms.NumericUpDown();
            ((System.ComponentModel.ISupportInitialize)(this.openGLControl)).BeginInit();
            this.panel1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.layersUpDown)).BeginInit();
            this.SuspendLayout();
            // 
            // openGLControl
            // 
            this.openGLControl.Dock = System.Windows.Forms.DockStyle.Fill;
            this.openGLControl.DrawFPS = false;
            this.openGLControl.FrameRate = 30;
            this.openGLControl.Location = new System.Drawing.Point(0, 0);
            this.openGLControl.Name = "openGLControl";
            this.openGLControl.OpenGLVersion = SharpGL.Version.OpenGLVersion.OpenGL2_1;
            this.openGLControl.RenderContextType = SharpGL.RenderContextType.FBO;
            this.openGLControl.RenderTrigger = SharpGL.RenderTrigger.TimerBased;
            this.openGLControl.Size = new System.Drawing.Size(528, 330);
            this.openGLControl.TabIndex = 0;
            this.openGLControl.OpenGLInitialized += new System.EventHandler(this.openGLControl_OpenGLInitialized);
            this.openGLControl.OpenGLDraw += new SharpGL.RenderEventHandler(this.openGLControl_OpenGLDraw);
            this.openGLControl.Resized += new System.EventHandler(this.openGLControl_Resized);
            this.openGLControl.MouseDown += new System.Windows.Forms.MouseEventHandler(this.openGLControl_MouseDown);
            this.openGLControl.MouseMove += new System.Windows.Forms.MouseEventHandler(this.openGLControl_MouseMove);
            // 
            // panel1
            // 
            this.panel1.BackColor = System.Drawing.SystemColors.Control;
            this.panel1.Controls.Add(this.comboParameter);
            this.panel1.Controls.Add(this.label2);
            this.panel1.Controls.Add(this.layersUpDown);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Bottom;
            this.panel1.Location = new System.Drawing.Point(0, 330);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(528, 30);
            this.panel1.TabIndex = 4;
            // 
            // comboParameter
            // 
            this.comboParameter.Anchor = System.Windows.Forms.AnchorStyles.Top;
            this.comboParameter.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.comboParameter.FormattingEnabled = true;
            this.comboParameter.Items.AddRange(new object[] {
            "Weights",
            "Weight Updates",
            "Gradients",
            "Meta-Gradients"});
            this.comboParameter.Location = new System.Drawing.Point(280, 5);
            this.comboParameter.Name = "comboParameter";
            this.comboParameter.Size = new System.Drawing.Size(92, 21);
            this.comboParameter.TabIndex = 5;
            // 
            // label2
            // 
            this.label2.Anchor = System.Windows.Forms.AnchorStyles.Top;
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(158, 8);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(66, 13);
            this.label2.TabIndex = 4;
            this.label2.Text = "Select Layer";
            // 
            // layersUpDown
            // 
            this.layersUpDown.Anchor = System.Windows.Forms.AnchorStyles.Top;
            this.layersUpDown.Location = new System.Drawing.Point(228, 6);
            this.layersUpDown.Maximum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.layersUpDown.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.layersUpDown.Name = "layersUpDown";
            this.layersUpDown.Size = new System.Drawing.Size(46, 20);
            this.layersUpDown.TabIndex = 3;
            this.layersUpDown.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.layersUpDown.ValueChanged += new System.EventHandler(this.numericUpDown1_ValueChanged);
            // 
            // LayerParameterVisualizationForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(528, 360);
            this.Controls.Add(this.openGLControl);
            this.Controls.Add(this.panel1);
            this.Name = "LayerParameterVisualizationForm";
            this.Text = "LayerParameterVisualizationForm";
            ((System.ComponentModel.ISupportInitialize)(this.openGLControl)).EndInit();
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.layersUpDown)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private SharpGL.OpenGLControl openGLControl;
        private System.Windows.Forms.Panel panel1;
        private System.Windows.Forms.Label label2;
        public System.Windows.Forms.NumericUpDown layersUpDown;
        public System.Windows.Forms.ComboBox comboParameter;
    }
}