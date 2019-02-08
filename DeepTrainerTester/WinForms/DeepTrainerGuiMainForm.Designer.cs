namespace DeepTrainerTester
{
    partial class DeepTrainerGuiMainForm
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(DeepTrainerGuiMainForm));
            this.dockPanel = new WeifenLuo.WinFormsUI.Docking.DockPanel();
            this.statusStrip = new System.Windows.Forms.StatusStrip();
            this.statusThreadCount = new System.Windows.Forms.ToolStripStatusLabel();
            this.statusError = new System.Windows.Forms.ToolStripStatusLabel();
            this.statusIteration = new System.Windows.Forms.ToolStripStatusLabel();
            this.statusSpeed = new System.Windows.Forms.ToolStripStatusLabel();
            this.progressBar = new System.Windows.Forms.ToolStripProgressBar();
            this.menuStrip1 = new System.Windows.Forms.MenuStrip();
            this.toolStripMenuItem1 = new System.Windows.Forms.ToolStripMenuItem();
            this.loadCSVToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.loadNeuralNetworkStateToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.saveNeuralNetworkStateToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.controlToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.toolStripSeparator1 = new System.Windows.Forms.ToolStripSeparator();
            this.startLearningToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.pauseLearningToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.stopLearningToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.visualizationToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.addTargetOutputRegressionToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.addErrorsChartToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.toolStripMenuItem2 = new System.Windows.Forms.ToolStripMenuItem();
            this.toolStripMenuItem3 = new System.Windows.Forms.ToolStripMenuItem();
            this.toolStripSeparator4 = new System.Windows.Forms.ToolStripSeparator();
            this.menuToggleDockPanelCaptions = new System.Windows.Forms.ToolStripMenuItem();
            this.sampleDataToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.quadraticCubicToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.variousDegreePolynomials15000PatternsToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.sineWaveToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.sinxx3600SamplesToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.spiralToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.hotRollingProjectToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.hotRollingProject30282x21DatasetToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.toolStrip = new System.Windows.Forms.ToolStrip();
            this.startLearningToolStripButton = new System.Windows.Forms.ToolStripButton();
            this.pauseLearningToolStripButton = new System.Windows.Forms.ToolStripButton();
            this.stopLearningToolStripButton = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator2 = new System.Windows.Forms.ToolStripSeparator();
            this.showRegressionToolStripButton = new System.Windows.Forms.ToolStripButton();
            this.showErrorsToolStripButton = new System.Windows.Forms.ToolStripButton();
            this.showComparisonToolStripButton = new System.Windows.Forms.ToolStripButton();
            this.showParameterMatrixToolStripButton = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator3 = new System.Windows.Forms.ToolStripSeparator();
            this.toolStripButton5 = new System.Windows.Forms.ToolStripButton();
            this.btnSample2 = new System.Windows.Forms.ToolStripButton();
            this.btnSample3 = new System.Windows.Forms.ToolStripButton();
            this.btnSample4 = new System.Windows.Forms.ToolStripButton();
            this.btnSample1 = new System.Windows.Forms.ToolStripButton();
            this.btnSample5 = new System.Windows.Forms.ToolStripButton();
            this.btnSample6 = new System.Windows.Forms.ToolStripButton();
            this.statusEfficiency = new System.Windows.Forms.ToolStripStatusLabel();
            this.statusStrip.SuspendLayout();
            this.menuStrip1.SuspendLayout();
            this.toolStrip.SuspendLayout();
            this.SuspendLayout();
            // 
            // dockPanel
            // 
            this.dockPanel.BackColor = System.Drawing.SystemColors.ControlDark;
            this.dockPanel.Dock = System.Windows.Forms.DockStyle.Fill;
            this.dockPanel.DocumentTabStripLocation = WeifenLuo.WinFormsUI.Docking.DocumentTabStripLocation.Bottom;
            this.dockPanel.Location = new System.Drawing.Point(0, 51);
            this.dockPanel.Name = "dockPanel";
            this.dockPanel.Size = new System.Drawing.Size(922, 800);
            this.dockPanel.TabIndex = 46;
            // 
            // statusStrip
            // 
            this.statusStrip.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.statusThreadCount,
            this.statusError,
            this.statusIteration,
            this.statusSpeed,
            this.statusEfficiency,
            this.progressBar});
            this.statusStrip.Location = new System.Drawing.Point(0, 851);
            this.statusStrip.Name = "statusStrip";
            this.statusStrip.RenderMode = System.Windows.Forms.ToolStripRenderMode.Professional;
            this.statusStrip.Size = new System.Drawing.Size(922, 22);
            this.statusStrip.TabIndex = 49;
            this.statusStrip.Text = "statusStrip1";
            this.statusStrip.Resize += new System.EventHandler(this.statusStrip_Resize);
            // 
            // statusThreadCount
            // 
            this.statusThreadCount.Name = "statusThreadCount";
            this.statusThreadCount.Size = new System.Drawing.Size(137, 17);
            this.statusThreadCount.Text = "Hardware threads in use:";
            this.statusThreadCount.TextChanged += new System.EventHandler(this.statusStrip_Resize);
            // 
            // statusError
            // 
            this.statusError.Name = "statusError";
            this.statusError.Size = new System.Drawing.Size(41, 17);
            this.statusError.Text = "| Error:";
            this.statusError.TextChanged += new System.EventHandler(this.statusStrip_Resize);
            // 
            // statusIteration
            // 
            this.statusIteration.Name = "statusIteration";
            this.statusIteration.Size = new System.Drawing.Size(60, 17);
            this.statusIteration.Text = "| Iteration:";
            this.statusIteration.TextChanged += new System.EventHandler(this.statusStrip_Resize);
            // 
            // statusSpeed
            // 
            this.statusSpeed.Name = "statusSpeed";
            this.statusSpeed.Size = new System.Drawing.Size(90, 17);
            this.statusSpeed.Text = "| Performance:  ";
            this.statusSpeed.TextChanged += new System.EventHandler(this.statusStrip_Resize);
            // 
            // progressBar
            // 
            this.progressBar.AutoSize = false;
            this.progressBar.Name = "progressBar";
            this.progressBar.Size = new System.Drawing.Size(200, 16);
            this.progressBar.Step = 1;
            this.progressBar.Style = System.Windows.Forms.ProgressBarStyle.Continuous;
            // 
            // menuStrip1
            // 
            this.menuStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripMenuItem1,
            this.controlToolStripMenuItem,
            this.visualizationToolStripMenuItem,
            this.sampleDataToolStripMenuItem});
            this.menuStrip1.Location = new System.Drawing.Point(0, 0);
            this.menuStrip1.Name = "menuStrip1";
            this.menuStrip1.Size = new System.Drawing.Size(922, 24);
            this.menuStrip1.TabIndex = 54;
            this.menuStrip1.Text = "menuStrip1";
            // 
            // toolStripMenuItem1
            // 
            this.toolStripMenuItem1.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.loadCSVToolStripMenuItem,
            this.loadNeuralNetworkStateToolStripMenuItem,
            this.saveNeuralNetworkStateToolStripMenuItem});
            this.toolStripMenuItem1.Name = "toolStripMenuItem1";
            this.toolStripMenuItem1.Size = new System.Drawing.Size(37, 20);
            this.toolStripMenuItem1.Text = "File";
            this.toolStripMenuItem1.Click += new System.EventHandler(this.toolStripMenuItem1_Click);
            // 
            // loadCSVToolStripMenuItem
            // 
            this.loadCSVToolStripMenuItem.Name = "loadCSVToolStripMenuItem";
            this.loadCSVToolStripMenuItem.Size = new System.Drawing.Size(215, 22);
            this.loadCSVToolStripMenuItem.Text = "Load CSV";
            this.loadCSVToolStripMenuItem.Click += new System.EventHandler(this.loadCSVToolStripMenuItem_Click);
            // 
            // loadNeuralNetworkStateToolStripMenuItem
            // 
            this.loadNeuralNetworkStateToolStripMenuItem.Name = "loadNeuralNetworkStateToolStripMenuItem";
            this.loadNeuralNetworkStateToolStripMenuItem.Size = new System.Drawing.Size(215, 22);
            this.loadNeuralNetworkStateToolStripMenuItem.Text = "Load Neural Network State";
            this.loadNeuralNetworkStateToolStripMenuItem.Click += new System.EventHandler(this.loadNeuralNetworkStateToolStripMenuItem_Click);
            // 
            // saveNeuralNetworkStateToolStripMenuItem
            // 
            this.saveNeuralNetworkStateToolStripMenuItem.Name = "saveNeuralNetworkStateToolStripMenuItem";
            this.saveNeuralNetworkStateToolStripMenuItem.Size = new System.Drawing.Size(215, 22);
            this.saveNeuralNetworkStateToolStripMenuItem.Text = "Save Neural Network State";
            this.saveNeuralNetworkStateToolStripMenuItem.Click += new System.EventHandler(this.saveNeuralNetworkStateToolStripMenuItem_Click);
            // 
            // controlToolStripMenuItem
            // 
            this.controlToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripSeparator1,
            this.startLearningToolStripMenuItem,
            this.pauseLearningToolStripMenuItem,
            this.stopLearningToolStripMenuItem});
            this.controlToolStripMenuItem.Name = "controlToolStripMenuItem";
            this.controlToolStripMenuItem.Size = new System.Drawing.Size(59, 20);
            this.controlToolStripMenuItem.Text = "Control";
            this.controlToolStripMenuItem.DropDownOpening += new System.EventHandler(this.controlToolStripMenuItem_DropDownOpening);
            this.controlToolStripMenuItem.Click += new System.EventHandler(this.controlToolStripMenuItem_Click);
            // 
            // toolStripSeparator1
            // 
            this.toolStripSeparator1.Name = "toolStripSeparator1";
            this.toolStripSeparator1.Size = new System.Drawing.Size(151, 6);
            // 
            // startLearningToolStripMenuItem
            // 
            this.startLearningToolStripMenuItem.Name = "startLearningToolStripMenuItem";
            this.startLearningToolStripMenuItem.Size = new System.Drawing.Size(154, 22);
            this.startLearningToolStripMenuItem.Text = "Start Learning";
            this.startLearningToolStripMenuItem.Click += new System.EventHandler(this.startLearningToolStripMenuItem_Click);
            // 
            // pauseLearningToolStripMenuItem
            // 
            this.pauseLearningToolStripMenuItem.Name = "pauseLearningToolStripMenuItem";
            this.pauseLearningToolStripMenuItem.Size = new System.Drawing.Size(154, 22);
            this.pauseLearningToolStripMenuItem.Text = "Pause Learning";
            this.pauseLearningToolStripMenuItem.Click += new System.EventHandler(this.pauseLearningToolStripMenuItem_Click);
            // 
            // stopLearningToolStripMenuItem
            // 
            this.stopLearningToolStripMenuItem.Name = "stopLearningToolStripMenuItem";
            this.stopLearningToolStripMenuItem.Size = new System.Drawing.Size(154, 22);
            this.stopLearningToolStripMenuItem.Text = "Stop Learning";
            this.stopLearningToolStripMenuItem.Click += new System.EventHandler(this.stopLearningToolStripMenuItem_Click);
            // 
            // visualizationToolStripMenuItem
            // 
            this.visualizationToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.addTargetOutputRegressionToolStripMenuItem,
            this.addErrorsChartToolStripMenuItem,
            this.toolStripMenuItem2,
            this.toolStripMenuItem3,
            this.toolStripSeparator4,
            this.menuToggleDockPanelCaptions});
            this.visualizationToolStripMenuItem.Name = "visualizationToolStripMenuItem";
            this.visualizationToolStripMenuItem.Size = new System.Drawing.Size(85, 20);
            this.visualizationToolStripMenuItem.Text = "Visualization";
            // 
            // addTargetOutputRegressionToolStripMenuItem
            // 
            this.addTargetOutputRegressionToolStripMenuItem.Name = "addTargetOutputRegressionToolStripMenuItem";
            this.addTargetOutputRegressionToolStripMenuItem.Size = new System.Drawing.Size(267, 22);
            this.addTargetOutputRegressionToolStripMenuItem.Text = "Add Target/Output Regression Chart";
            this.addTargetOutputRegressionToolStripMenuItem.Click += new System.EventHandler(this.addTargetOutputRegressionToolStripMenuItem_Click);
            // 
            // addErrorsChartToolStripMenuItem
            // 
            this.addErrorsChartToolStripMenuItem.Name = "addErrorsChartToolStripMenuItem";
            this.addErrorsChartToolStripMenuItem.Size = new System.Drawing.Size(267, 22);
            this.addErrorsChartToolStripMenuItem.Text = "Add Errors Chart";
            this.addErrorsChartToolStripMenuItem.Click += new System.EventHandler(this.addErrorsChartToolStripMenuItem_Click);
            // 
            // toolStripMenuItem2
            // 
            this.toolStripMenuItem2.Name = "toolStripMenuItem2";
            this.toolStripMenuItem2.Size = new System.Drawing.Size(267, 22);
            this.toolStripMenuItem2.Text = "Add Output Comparison Chart";
            this.toolStripMenuItem2.Click += new System.EventHandler(this.showComparisonViewToolStripButton_Click);
            // 
            // toolStripMenuItem3
            // 
            this.toolStripMenuItem3.Name = "toolStripMenuItem3";
            this.toolStripMenuItem3.Size = new System.Drawing.Size(267, 22);
            this.toolStripMenuItem3.Text = "Add Parameter Matrix Visualization";
            this.toolStripMenuItem3.Click += new System.EventHandler(this.showParameterMatrixToolStripButton_Click);
            // 
            // toolStripSeparator4
            // 
            this.toolStripSeparator4.Name = "toolStripSeparator4";
            this.toolStripSeparator4.Size = new System.Drawing.Size(264, 6);
            // 
            // menuToggleDockPanelCaptions
            // 
            this.menuToggleDockPanelCaptions.Checked = true;
            this.menuToggleDockPanelCaptions.CheckOnClick = true;
            this.menuToggleDockPanelCaptions.CheckState = System.Windows.Forms.CheckState.Checked;
            this.menuToggleDockPanelCaptions.Name = "menuToggleDockPanelCaptions";
            this.menuToggleDockPanelCaptions.Size = new System.Drawing.Size(267, 22);
            this.menuToggleDockPanelCaptions.Text = "Toggle Dock Panel Captions";
            this.menuToggleDockPanelCaptions.Click += new System.EventHandler(this.menuToggleDockPanelCaptions_Click);
            // 
            // sampleDataToolStripMenuItem
            // 
            this.sampleDataToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.quadraticCubicToolStripMenuItem,
            this.variousDegreePolynomials15000PatternsToolStripMenuItem,
            this.sineWaveToolStripMenuItem,
            this.sinxx3600SamplesToolStripMenuItem,
            this.spiralToolStripMenuItem,
            this.hotRollingProjectToolStripMenuItem,
            this.hotRollingProject30282x21DatasetToolStripMenuItem});
            this.sampleDataToolStripMenuItem.Name = "sampleDataToolStripMenuItem";
            this.sampleDataToolStripMenuItem.Size = new System.Drawing.Size(84, 20);
            this.sampleDataToolStripMenuItem.Text = "Sample data";
            // 
            // quadraticCubicToolStripMenuItem
            // 
            this.quadraticCubicToolStripMenuItem.Name = "quadraticCubicToolStripMenuItem";
            this.quadraticCubicToolStripMenuItem.Size = new System.Drawing.Size(298, 22);
            this.quadraticCubicToolStripMenuItem.Text = "Various degree polynomials 1500 samples";
            this.quadraticCubicToolStripMenuItem.Click += new System.EventHandler(this.quadraticCubicToolStripMenuItem_Click);
            // 
            // variousDegreePolynomials15000PatternsToolStripMenuItem
            // 
            this.variousDegreePolynomials15000PatternsToolStripMenuItem.Name = "variousDegreePolynomials15000PatternsToolStripMenuItem";
            this.variousDegreePolynomials15000PatternsToolStripMenuItem.Size = new System.Drawing.Size(298, 22);
            this.variousDegreePolynomials15000PatternsToolStripMenuItem.Text = "Various degree polynomials 15000 samples";
            this.variousDegreePolynomials15000PatternsToolStripMenuItem.Click += new System.EventHandler(this.variousDegreePolynomials15000PatternsToolStripMenuItem_Click);
            // 
            // sineWaveToolStripMenuItem
            // 
            this.sineWaveToolStripMenuItem.Name = "sineWaveToolStripMenuItem";
            this.sineWaveToolStripMenuItem.Size = new System.Drawing.Size(298, 22);
            this.sineWaveToolStripMenuItem.Text = "Sine wave 3600 samples";
            this.sineWaveToolStripMenuItem.Click += new System.EventHandler(this.sineWaveToolStripMenuItem_Click);
            // 
            // sinxx3600SamplesToolStripMenuItem
            // 
            this.sinxx3600SamplesToolStripMenuItem.Name = "sinxx3600SamplesToolStripMenuItem";
            this.sinxx3600SamplesToolStripMenuItem.Size = new System.Drawing.Size(298, 22);
            this.sinxx3600SamplesToolStripMenuItem.Text = "Sin(x)/x 3600 samples";
            this.sinxx3600SamplesToolStripMenuItem.Click += new System.EventHandler(this.sinxx3600SamplesToolStripMenuItem_Click);
            // 
            // spiralToolStripMenuItem
            // 
            this.spiralToolStripMenuItem.Name = "spiralToolStripMenuItem";
            this.spiralToolStripMenuItem.Size = new System.Drawing.Size(298, 22);
            this.spiralToolStripMenuItem.Text = "Spiral 2200 samples";
            this.spiralToolStripMenuItem.Click += new System.EventHandler(this.spiralToolStripMenuItem_Click);
            // 
            // hotRollingProjectToolStripMenuItem
            // 
            this.hotRollingProjectToolStripMenuItem.Name = "hotRollingProjectToolStripMenuItem";
            this.hotRollingProjectToolStripMenuItem.Size = new System.Drawing.Size(298, 22);
            this.hotRollingProjectToolStripMenuItem.Text = "Hot Rolling project 30282x7 dataset";
            this.hotRollingProjectToolStripMenuItem.Click += new System.EventHandler(this.hotRollingProjectToolStripMenuItem_Click);
            // 
            // hotRollingProject30282x21DatasetToolStripMenuItem
            // 
            this.hotRollingProject30282x21DatasetToolStripMenuItem.Name = "hotRollingProject30282x21DatasetToolStripMenuItem";
            this.hotRollingProject30282x21DatasetToolStripMenuItem.Size = new System.Drawing.Size(298, 22);
            this.hotRollingProject30282x21DatasetToolStripMenuItem.Text = "Hot Rolling project 30282x21 dataset";
            this.hotRollingProject30282x21DatasetToolStripMenuItem.Click += new System.EventHandler(this.hotRollingProject30282x21DatasetToolStripMenuItem_Click);
            // 
            // toolStrip
            // 
            this.toolStrip.GripStyle = System.Windows.Forms.ToolStripGripStyle.Hidden;
            this.toolStrip.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.toolStrip.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.startLearningToolStripButton,
            this.pauseLearningToolStripButton,
            this.stopLearningToolStripButton,
            this.toolStripSeparator2,
            this.showRegressionToolStripButton,
            this.showErrorsToolStripButton,
            this.showComparisonToolStripButton,
            this.showParameterMatrixToolStripButton,
            this.toolStripSeparator3,
            this.toolStripButton5,
            this.btnSample2,
            this.btnSample3,
            this.btnSample4,
            this.btnSample1,
            this.btnSample5,
            this.btnSample6});
            this.toolStrip.Location = new System.Drawing.Point(0, 24);
            this.toolStrip.Name = "toolStrip";
            this.toolStrip.RenderMode = System.Windows.Forms.ToolStripRenderMode.Professional;
            this.toolStrip.Size = new System.Drawing.Size(922, 27);
            this.toolStrip.TabIndex = 56;
            // 
            // startLearningToolStripButton
            // 
            this.startLearningToolStripButton.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.startLearningToolStripButton.Image = ((System.Drawing.Image)(resources.GetObject("startLearningToolStripButton.Image")));
            this.startLearningToolStripButton.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.startLearningToolStripButton.Name = "startLearningToolStripButton";
            this.startLearningToolStripButton.Size = new System.Drawing.Size(24, 24);
            this.startLearningToolStripButton.Text = "toolStripButton1";
            this.startLearningToolStripButton.ToolTipText = "Start learning";
            this.startLearningToolStripButton.Click += new System.EventHandler(this.startLearningToolStripMenuItem_Click);
            // 
            // pauseLearningToolStripButton
            // 
            this.pauseLearningToolStripButton.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.pauseLearningToolStripButton.Image = ((System.Drawing.Image)(resources.GetObject("pauseLearningToolStripButton.Image")));
            this.pauseLearningToolStripButton.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.pauseLearningToolStripButton.Name = "pauseLearningToolStripButton";
            this.pauseLearningToolStripButton.Size = new System.Drawing.Size(24, 24);
            this.pauseLearningToolStripButton.Text = "toolStripButton2";
            this.pauseLearningToolStripButton.ToolTipText = "Pause/Resume learning";
            this.pauseLearningToolStripButton.Click += new System.EventHandler(this.pauseLearningToolStripMenuItem_Click);
            // 
            // stopLearningToolStripButton
            // 
            this.stopLearningToolStripButton.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.stopLearningToolStripButton.Image = ((System.Drawing.Image)(resources.GetObject("stopLearningToolStripButton.Image")));
            this.stopLearningToolStripButton.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.stopLearningToolStripButton.Name = "stopLearningToolStripButton";
            this.stopLearningToolStripButton.Size = new System.Drawing.Size(24, 24);
            this.stopLearningToolStripButton.Text = "Stop learning";
            this.stopLearningToolStripButton.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.stopLearningToolStripButton.Click += new System.EventHandler(this.stopLearningToolStripMenuItem_Click);
            // 
            // toolStripSeparator2
            // 
            this.toolStripSeparator2.Name = "toolStripSeparator2";
            this.toolStripSeparator2.Size = new System.Drawing.Size(6, 27);
            // 
            // showRegressionToolStripButton
            // 
            this.showRegressionToolStripButton.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.showRegressionToolStripButton.Image = ((System.Drawing.Image)(resources.GetObject("showRegressionToolStripButton.Image")));
            this.showRegressionToolStripButton.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.showRegressionToolStripButton.Name = "showRegressionToolStripButton";
            this.showRegressionToolStripButton.Size = new System.Drawing.Size(24, 24);
            this.showRegressionToolStripButton.Text = "Add regression graph window";
            this.showRegressionToolStripButton.Click += new System.EventHandler(this.addTargetOutputRegressionToolStripMenuItem_Click);
            // 
            // showErrorsToolStripButton
            // 
            this.showErrorsToolStripButton.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.showErrorsToolStripButton.Image = ((System.Drawing.Image)(resources.GetObject("showErrorsToolStripButton.Image")));
            this.showErrorsToolStripButton.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.showErrorsToolStripButton.Name = "showErrorsToolStripButton";
            this.showErrorsToolStripButton.Size = new System.Drawing.Size(24, 24);
            this.showErrorsToolStripButton.Text = "Add error graph window";
            this.showErrorsToolStripButton.Click += new System.EventHandler(this.addErrorsChartToolStripMenuItem_Click);
            // 
            // showComparisonToolStripButton
            // 
            this.showComparisonToolStripButton.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.showComparisonToolStripButton.Image = ((System.Drawing.Image)(resources.GetObject("showComparisonToolStripButton.Image")));
            this.showComparisonToolStripButton.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.showComparisonToolStripButton.Name = "showComparisonToolStripButton";
            this.showComparisonToolStripButton.Size = new System.Drawing.Size(24, 24);
            this.showComparisonToolStripButton.Text = "Show Comparison";
            this.showComparisonToolStripButton.Click += new System.EventHandler(this.showComparisonViewToolStripButton_Click);
            // 
            // showParameterMatrixToolStripButton
            // 
            this.showParameterMatrixToolStripButton.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.showParameterMatrixToolStripButton.Image = ((System.Drawing.Image)(resources.GetObject("showParameterMatrixToolStripButton.Image")));
            this.showParameterMatrixToolStripButton.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.showParameterMatrixToolStripButton.Name = "showParameterMatrixToolStripButton";
            this.showParameterMatrixToolStripButton.Size = new System.Drawing.Size(24, 24);
            this.showParameterMatrixToolStripButton.Text = "Show Parameter Matrix";
            this.showParameterMatrixToolStripButton.Click += new System.EventHandler(this.showParameterMatrixToolStripButton_Click);
            // 
            // toolStripSeparator3
            // 
            this.toolStripSeparator3.Name = "toolStripSeparator3";
            this.toolStripSeparator3.Size = new System.Drawing.Size(6, 27);
            // 
            // toolStripButton5
            // 
            this.toolStripButton5.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Text;
            this.toolStripButton5.Image = ((System.Drawing.Image)(resources.GetObject("toolStripButton5.Image")));
            this.toolStripButton5.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton5.Name = "toolStripButton5";
            this.toolStripButton5.Size = new System.Drawing.Size(114, 24);
            this.toolStripButton5.Text = "Polynomials 1500x5";
            this.toolStripButton5.ToolTipText = "Polynomials 1500x5";
            this.toolStripButton5.Click += new System.EventHandler(this.quadraticCubicToolStripMenuItem_Click);
            // 
            // btnSample2
            // 
            this.btnSample2.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Text;
            this.btnSample2.Image = ((System.Drawing.Image)(resources.GetObject("btnSample2.Image")));
            this.btnSample2.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnSample2.Name = "btnSample2";
            this.btnSample2.Size = new System.Drawing.Size(120, 24);
            this.btnSample2.Text = "Polynomials 15000x5";
            this.btnSample2.ToolTipText = "Polynomials 15000x5";
            this.btnSample2.Click += new System.EventHandler(this.variousDegreePolynomials15000PatternsToolStripMenuItem_Click);
            // 
            // btnSample3
            // 
            this.btnSample3.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Text;
            this.btnSample3.Image = ((System.Drawing.Image)(resources.GetObject("btnSample3.Image")));
            this.btnSample3.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnSample3.Name = "btnSample3";
            this.btnSample3.Size = new System.Drawing.Size(71, 24);
            this.btnSample3.Text = "Sine 3600x2";
            this.btnSample3.ToolTipText = "Sine 3600x2";
            this.btnSample3.Click += new System.EventHandler(this.sineWaveToolStripMenuItem_Click);
            // 
            // btnSample4
            // 
            this.btnSample4.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Text;
            this.btnSample4.Image = ((System.Drawing.Image)(resources.GetObject("btnSample4.Image")));
            this.btnSample4.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnSample4.Name = "btnSample4";
            this.btnSample4.Size = new System.Drawing.Size(88, 24);
            this.btnSample4.Text = "Sin(x)/x 3600x2";
            this.btnSample4.ToolTipText = "Sin(x)/x 3600x2";
            this.btnSample4.Click += new System.EventHandler(this.sinxx3600SamplesToolStripMenuItem_Click);
            // 
            // btnSample1
            // 
            this.btnSample1.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Text;
            this.btnSample1.Image = ((System.Drawing.Image)(resources.GetObject("btnSample1.Image")));
            this.btnSample1.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnSample1.Name = "btnSample1";
            this.btnSample1.Size = new System.Drawing.Size(78, 24);
            this.btnSample1.Text = "Spiral 2200x2";
            this.btnSample1.ToolTipText = "Polynomials 1500x5";
            this.btnSample1.Click += new System.EventHandler(this.spiralToolStripMenuItem_Click);
            // 
            // btnSample5
            // 
            this.btnSample5.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Text;
            this.btnSample5.Image = ((System.Drawing.Image)(resources.GetObject("btnSample5.Image")));
            this.btnSample5.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnSample5.Name = "btnSample5";
            this.btnSample5.Size = new System.Drawing.Size(112, 24);
            this.btnSample5.Text = "Hot rolling 30282x7";
            this.btnSample5.ToolTipText = "Hot rolling 30282x7";
            this.btnSample5.Click += new System.EventHandler(this.hotRollingProjectToolStripMenuItem_Click);
            // 
            // btnSample6
            // 
            this.btnSample6.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Text;
            this.btnSample6.Image = ((System.Drawing.Image)(resources.GetObject("btnSample6.Image")));
            this.btnSample6.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.btnSample6.Name = "btnSample6";
            this.btnSample6.Size = new System.Drawing.Size(118, 24);
            this.btnSample6.Text = "Hot rolling 30282x21";
            this.btnSample6.ToolTipText = "Hot rolling 30282x21";
            this.btnSample6.Click += new System.EventHandler(this.hotRollingProject30282x21DatasetToolStripMenuItem_Click);
            // 
            // statusEfficiency
            // 
            this.statusEfficiency.Name = "statusEfficiency";
            this.statusEfficiency.Size = new System.Drawing.Size(73, 17);
            this.statusEfficiency.Text = "| Efficiency:  ";
            // 
            // DeepTrainerGuiMainForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(922, 873);
            this.Controls.Add(this.dockPanel);
            this.Controls.Add(this.statusStrip);
            this.Controls.Add(this.toolStrip);
            this.Controls.Add(this.menuStrip1);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.IsMdiContainer = true;
            this.MainMenuStrip = this.menuStrip1;
            this.MinimumSize = new System.Drawing.Size(790, 39);
            this.Name = "DeepTrainerGuiMainForm";
            this.Text = "DeepTrainer Test Application";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.NNTrainerGuiMainForm_FormClosing);
            this.Load += new System.EventHandler(this.NNTrainerGuiMainForm_Load);
            this.statusStrip.ResumeLayout(false);
            this.statusStrip.PerformLayout();
            this.menuStrip1.ResumeLayout(false);
            this.menuStrip1.PerformLayout();
            this.toolStrip.ResumeLayout(false);
            this.toolStrip.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion
        private System.Windows.Forms.TextBox textBox16;
        public WeifenLuo.WinFormsUI.Docking.DockPanel dockPanel;
        private System.Windows.Forms.StatusStrip statusStrip;
        private System.Windows.Forms.ToolStripStatusLabel statusThreadCount;
        private System.Windows.Forms.ToolStripStatusLabel statusError;
        private System.Windows.Forms.ToolStripStatusLabel statusIteration;
        private System.Windows.Forms.ToolStripProgressBar progressBar;
        private System.Windows.Forms.ToolStripStatusLabel statusSpeed;
        private System.Windows.Forms.MenuStrip menuStrip1;
        private System.Windows.Forms.ToolStripMenuItem controlToolStripMenuItem;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator1;
        private System.Windows.Forms.ToolStripMenuItem startLearningToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem stopLearningToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem visualizationToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem addTargetOutputRegressionToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem addErrorsChartToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem sampleDataToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem quadraticCubicToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem variousDegreePolynomials15000PatternsToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem sineWaveToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem sinxx3600SamplesToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem hotRollingProjectToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem hotRollingProject30282x21DatasetToolStripMenuItem;
        private System.Windows.Forms.ToolStrip toolStrip;
        private System.Windows.Forms.ToolStripButton startLearningToolStripButton;
        private System.Windows.Forms.ToolStripButton stopLearningToolStripButton;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator2;
        private System.Windows.Forms.ToolStripButton showRegressionToolStripButton;
        private System.Windows.Forms.ToolStripButton showErrorsToolStripButton;
        private System.Windows.Forms.ToolStripMenuItem toolStripMenuItem1;
        private System.Windows.Forms.ToolStripMenuItem loadCSVToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem loadNeuralNetworkStateToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem saveNeuralNetworkStateToolStripMenuItem;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator3;
        private System.Windows.Forms.ToolStripButton btnSample1;
        private System.Windows.Forms.ToolStripButton btnSample2;
        private System.Windows.Forms.ToolStripButton btnSample3;
        private System.Windows.Forms.ToolStripButton btnSample4;
        private System.Windows.Forms.ToolStripButton btnSample5;
        private System.Windows.Forms.ToolStripButton btnSample6;
        private System.Windows.Forms.ToolStripButton showParameterMatrixToolStripButton;
        private System.Windows.Forms.ToolStripMenuItem pauseLearningToolStripMenuItem;
        private System.Windows.Forms.ToolStripButton pauseLearningToolStripButton;
        private System.Windows.Forms.ToolStripButton showComparisonToolStripButton;
        private System.Windows.Forms.ToolStripMenuItem spiralToolStripMenuItem;
        private System.Windows.Forms.ToolStripButton toolStripButton5;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator4;
        private System.Windows.Forms.ToolStripMenuItem menuToggleDockPanelCaptions;
        private System.Windows.Forms.ToolStripMenuItem toolStripMenuItem2;
        private System.Windows.Forms.ToolStripMenuItem toolStripMenuItem3;
        private System.Windows.Forms.ToolStripStatusLabel statusEfficiency;
    }
}

