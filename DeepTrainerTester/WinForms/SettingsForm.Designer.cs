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
            this.chkAutoGenerateViews = new System.Windows.Forms.CheckBox();
            this.chkAutoGenerate3DParameterViews = new System.Windows.Forms.CheckBox();
            this.groupBox2 = new System.Windows.Forms.GroupBox();
            this.counterL2Lambda = new System.Windows.Forms.NumericUpDown();
            this.label7 = new System.Windows.Forms.Label();
            this.counterMomentum = new System.Windows.Forms.NumericUpDown();
            this.label5 = new System.Windows.Forms.Label();
            this.counterLearnRate = new System.Windows.Forms.NumericUpDown();
            this.label6 = new System.Windows.Forms.Label();
            this.groupBoxRProp = new System.Windows.Forms.GroupBox();
            this.label8 = new System.Windows.Forms.Label();
            this.label11 = new System.Windows.Forms.Label();
            this.label9 = new System.Windows.Forms.Label();
            this.label15 = new System.Windows.Forms.Label();
            this.label10 = new System.Windows.Forms.Label();
            this.counterUpdateMin = new System.Windows.Forms.NumericUpDown();
            this.counterUpdateMax = new System.Windows.Forms.NumericUpDown();
            this.label14 = new System.Windows.Forms.Label();
            this.label13 = new System.Windows.Forms.Label();
            this.label12 = new System.Windows.Forms.Label();
            this.counterUpdateDecrement = new System.Windows.Forms.NumericUpDown();
            this.counterUpdateIncrement = new System.Windows.Forms.NumericUpDown();
            this.counterIterations = new System.Windows.Forms.NumericUpDown();
            this.label16 = new System.Windows.Forms.Label();
            this.chkSynchronizeViews = new System.Windows.Forms.CheckBox();
            this.comboMatrixBlockSize = new System.Windows.Forms.ComboBox();
            this.networkSetupControl = new DeepTrainerTesterWinForms.NetworkSetupControl();
            this.label17 = new System.Windows.Forms.Label();
            this.groupBox1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownNormalizationUpperBound)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownNormalizationLowerBound)).BeginInit();
            this.groupBox2.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.counterL2Lambda)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterMomentum)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterLearnRate)).BeginInit();
            this.groupBoxRProp.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.counterUpdateMin)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterUpdateMax)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterUpdateDecrement)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterUpdateIncrement)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterIterations)).BeginInit();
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
            this.comboAlgorithm.Location = new System.Drawing.Point(74, 143);
            this.comboAlgorithm.Name = "comboAlgorithm";
            this.comboAlgorithm.Size = new System.Drawing.Size(186, 21);
            this.comboAlgorithm.TabIndex = 40;
            this.comboAlgorithm.SelectedIndexChanged += new System.EventHandler(this.comboAlgorithm_SelectedIndexChanged);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(18, 146);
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
            this.groupBox1.Font = new System.Drawing.Font("Microsoft Sans Serif", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.groupBox1.Location = new System.Drawing.Point(637, 15);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(125, 68);
            this.groupBox1.TabIndex = 52;
            this.groupBox1.TabStop = false;
            this.groupBox1.Text = "Normalization range";
            // 
            // numericUpDownNormalizationUpperBound
            // 
            this.numericUpDownNormalizationUpperBound.DecimalPlaces = 2;
            this.numericUpDownNormalizationUpperBound.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.numericUpDownNormalizationUpperBound.Increment = new decimal(new int[] {
            1,
            0,
            0,
            65536});
            this.numericUpDownNormalizationUpperBound.Location = new System.Drawing.Point(45, 42);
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
            this.numericUpDownNormalizationUpperBound.Size = new System.Drawing.Size(74, 19);
            this.numericUpDownNormalizationUpperBound.TabIndex = 3;
            this.numericUpDownNormalizationUpperBound.ValueChanged += new System.EventHandler(this.numericUpDownNormalizationUpperBound_ValueChanged);
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(10, 44);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(20, 13);
            this.label4.TabIndex = 2;
            this.label4.Text = "To";
            // 
            // numericUpDownNormalizationLowerBound
            // 
            this.numericUpDownNormalizationLowerBound.DecimalPlaces = 2;
            this.numericUpDownNormalizationLowerBound.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.numericUpDownNormalizationLowerBound.Increment = new decimal(new int[] {
            1,
            0,
            0,
            65536});
            this.numericUpDownNormalizationLowerBound.Location = new System.Drawing.Point(45, 19);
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
            this.numericUpDownNormalizationLowerBound.Size = new System.Drawing.Size(74, 19);
            this.numericUpDownNormalizationLowerBound.TabIndex = 1;
            this.numericUpDownNormalizationLowerBound.ValueChanged += new System.EventHandler(this.numericUpDownNormalizationLowerBound_ValueChanged);
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(9, 21);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(30, 13);
            this.label3.TabIndex = 0;
            this.label3.Text = "From";
            // 
            // chkAutoGenerateViews
            // 
            this.chkAutoGenerateViews.AutoSize = true;
            this.chkAutoGenerateViews.Checked = true;
            this.chkAutoGenerateViews.CheckState = System.Windows.Forms.CheckState.Checked;
            this.chkAutoGenerateViews.Location = new System.Drawing.Point(428, 146);
            this.chkAutoGenerateViews.Name = "chkAutoGenerateViews";
            this.chkAutoGenerateViews.Size = new System.Drawing.Size(123, 17);
            this.chkAutoGenerateViews.TabIndex = 53;
            this.chkAutoGenerateViews.Text = "Auto-generate views";
            this.chkAutoGenerateViews.UseVisualStyleBackColor = true;
            this.chkAutoGenerateViews.CheckedChanged += new System.EventHandler(this.chkAutoGenerateViews_CheckedChanged);
            // 
            // chkAutoGenerate3DParameterViews
            // 
            this.chkAutoGenerate3DParameterViews.AutoSize = true;
            this.chkAutoGenerate3DParameterViews.Location = new System.Drawing.Point(428, 169);
            this.chkAutoGenerate3DParameterViews.Name = "chkAutoGenerate3DParameterViews";
            this.chkAutoGenerate3DParameterViews.Size = new System.Drawing.Size(203, 17);
            this.chkAutoGenerate3DParameterViews.TabIndex = 54;
            this.chkAutoGenerate3DParameterViews.Text = "Auto-generate matrix parameter views";
            this.chkAutoGenerate3DParameterViews.UseVisualStyleBackColor = true;
            this.chkAutoGenerate3DParameterViews.CheckedChanged += new System.EventHandler(this.chkAutoGenerate3DParameterViews_CheckedChanged);
            // 
            // groupBox2
            // 
            this.groupBox2.Controls.Add(this.counterL2Lambda);
            this.groupBox2.Controls.Add(this.label7);
            this.groupBox2.Controls.Add(this.counterMomentum);
            this.groupBox2.Controls.Add(this.label5);
            this.groupBox2.Controls.Add(this.counterLearnRate);
            this.groupBox2.Controls.Add(this.label6);
            this.groupBox2.Font = new System.Drawing.Font("Microsoft Sans Serif", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.groupBox2.Location = new System.Drawing.Point(637, 86);
            this.groupBox2.Name = "groupBox2";
            this.groupBox2.Size = new System.Drawing.Size(125, 90);
            this.groupBox2.TabIndex = 53;
            this.groupBox2.TabStop = false;
            this.groupBox2.Text = "Backpropagation";
            // 
            // counterL2Lambda
            // 
            this.counterL2Lambda.DecimalPlaces = 3;
            this.counterL2Lambda.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.counterL2Lambda.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.counterL2Lambda.Location = new System.Drawing.Point(70, 63);
            this.counterL2Lambda.Maximum = new decimal(new int[] {
            90,
            0,
            0,
            65536});
            this.counterL2Lambda.Name = "counterL2Lambda";
            this.counterL2Lambda.Size = new System.Drawing.Size(47, 19);
            this.counterL2Lambda.TabIndex = 9;
            this.counterL2Lambda.ValueChanged += new System.EventHandler(this.counterL2Lambda_ValueChanged);
            // 
            // label7
            // 
            this.label7.AutoSize = true;
            this.label7.Location = new System.Drawing.Point(8, 65);
            this.label7.Name = "label7";
            this.label7.Size = new System.Drawing.Size(56, 13);
            this.label7.TabIndex = 8;
            this.label7.Text = "L2 lambda";
            // 
            // counterMomentum
            // 
            this.counterMomentum.DecimalPlaces = 2;
            this.counterMomentum.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.counterMomentum.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.counterMomentum.Location = new System.Drawing.Point(70, 40);
            this.counterMomentum.Maximum = new decimal(new int[] {
            99,
            0,
            0,
            131072});
            this.counterMomentum.Minimum = new decimal(new int[] {
            51,
            0,
            0,
            131072});
            this.counterMomentum.Name = "counterMomentum";
            this.counterMomentum.Size = new System.Drawing.Size(47, 19);
            this.counterMomentum.TabIndex = 7;
            this.counterMomentum.Value = new decimal(new int[] {
            6,
            0,
            0,
            65536});
            this.counterMomentum.ValueChanged += new System.EventHandler(this.counterMomentum_ValueChanged);
            // 
            // label5
            // 
            this.label5.AutoSize = true;
            this.label5.Location = new System.Drawing.Point(8, 42);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(59, 13);
            this.label5.TabIndex = 6;
            this.label5.Text = "Momentum";
            // 
            // counterLearnRate
            // 
            this.counterLearnRate.DecimalPlaces = 3;
            this.counterLearnRate.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.counterLearnRate.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.counterLearnRate.Location = new System.Drawing.Point(70, 17);
            this.counterLearnRate.Maximum = new decimal(new int[] {
            3,
            0,
            0,
            0});
            this.counterLearnRate.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            196608});
            this.counterLearnRate.Name = "counterLearnRate";
            this.counterLearnRate.Size = new System.Drawing.Size(47, 19);
            this.counterLearnRate.TabIndex = 5;
            this.counterLearnRate.Value = new decimal(new int[] {
            3,
            0,
            0,
            196608});
            this.counterLearnRate.ValueChanged += new System.EventHandler(this.counterLearnRate_ValueChanged);
            // 
            // label6
            // 
            this.label6.AutoSize = true;
            this.label6.Location = new System.Drawing.Point(7, 19);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(55, 13);
            this.label6.TabIndex = 4;
            this.label6.Text = "Learn rate";
            // 
            // groupBoxRProp
            // 
            this.groupBoxRProp.Controls.Add(this.label8);
            this.groupBoxRProp.Controls.Add(this.label11);
            this.groupBoxRProp.Controls.Add(this.label9);
            this.groupBoxRProp.Controls.Add(this.label15);
            this.groupBoxRProp.Controls.Add(this.label10);
            this.groupBoxRProp.Controls.Add(this.counterUpdateMin);
            this.groupBoxRProp.Controls.Add(this.counterUpdateMax);
            this.groupBoxRProp.Controls.Add(this.label14);
            this.groupBoxRProp.Controls.Add(this.label13);
            this.groupBoxRProp.Controls.Add(this.label12);
            this.groupBoxRProp.Controls.Add(this.counterUpdateDecrement);
            this.groupBoxRProp.Controls.Add(this.counterUpdateIncrement);
            this.groupBoxRProp.Font = new System.Drawing.Font("Microsoft Sans Serif", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.groupBoxRProp.Location = new System.Drawing.Point(637, 86);
            this.groupBoxRProp.Name = "groupBoxRProp";
            this.groupBoxRProp.Size = new System.Drawing.Size(125, 114);
            this.groupBoxRProp.TabIndex = 54;
            this.groupBoxRProp.TabStop = false;
            this.groupBoxRProp.Text = "Resilient propagation";
            // 
            // label8
            // 
            this.label8.AutoSize = true;
            this.label8.Font = new System.Drawing.Font("Microsoft Sans Serif", 6.75F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label8.Location = new System.Drawing.Point(18, 67);
            this.label8.Name = "label8";
            this.label8.Size = new System.Drawing.Size(23, 12);
            this.label8.TabIndex = 8;
            this.label8.Text = "max";
            // 
            // label11
            // 
            this.label11.AutoSize = true;
            this.label11.Font = new System.Drawing.Font("Microsoft Sans Serif", 6.75F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label11.Location = new System.Drawing.Point(18, 90);
            this.label11.Name = "label11";
            this.label11.Size = new System.Drawing.Size(20, 12);
            this.label11.TabIndex = 10;
            this.label11.Text = "min";
            // 
            // label9
            // 
            this.label9.AutoSize = true;
            this.label9.Location = new System.Drawing.Point(19, 38);
            this.label9.Name = "label9";
            this.label9.Size = new System.Drawing.Size(10, 13);
            this.label9.TabIndex = 6;
            this.label9.Text = "-";
            // 
            // label15
            // 
            this.label15.AutoSize = true;
            this.label15.Font = new System.Drawing.Font("Microsoft Sans Serif", 9.75F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label15.Location = new System.Drawing.Point(6, 86);
            this.label15.Name = "label15";
            this.label15.Size = new System.Drawing.Size(17, 16);
            this.label15.TabIndex = 13;
            this.label15.Text = "Δ";
            // 
            // label10
            // 
            this.label10.AutoSize = true;
            this.label10.Location = new System.Drawing.Point(17, 16);
            this.label10.Name = "label10";
            this.label10.Size = new System.Drawing.Size(13, 13);
            this.label10.TabIndex = 4;
            this.label10.Text = "+";
            // 
            // counterUpdateMin
            // 
            this.counterUpdateMin.DecimalPlaces = 6;
            this.counterUpdateMin.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.counterUpdateMin.Increment = new decimal(new int[] {
            1,
            0,
            0,
            458752});
            this.counterUpdateMin.Location = new System.Drawing.Point(47, 86);
            this.counterUpdateMin.Maximum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.counterUpdateMin.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            458752});
            this.counterUpdateMin.Name = "counterUpdateMin";
            this.counterUpdateMin.Size = new System.Drawing.Size(72, 19);
            this.counterUpdateMin.TabIndex = 11;
            this.counterUpdateMin.Value = new decimal(new int[] {
            1,
            0,
            0,
            393216});
            this.counterUpdateMin.ValueChanged += new System.EventHandler(this.counterUpdateMin_ValueChanged);
            // 
            // counterUpdateMax
            // 
            this.counterUpdateMax.DecimalPlaces = 5;
            this.counterUpdateMax.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.counterUpdateMax.Location = new System.Drawing.Point(47, 63);
            this.counterUpdateMax.Maximum = new decimal(new int[] {
            200,
            0,
            0,
            0});
            this.counterUpdateMax.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.counterUpdateMax.Name = "counterUpdateMax";
            this.counterUpdateMax.Size = new System.Drawing.Size(72, 19);
            this.counterUpdateMax.TabIndex = 9;
            this.counterUpdateMax.Value = new decimal(new int[] {
            50,
            0,
            0,
            0});
            this.counterUpdateMax.ValueChanged += new System.EventHandler(this.counterUpdateMax_ValueChanged);
            // 
            // label14
            // 
            this.label14.AutoSize = true;
            this.label14.Font = new System.Drawing.Font("Microsoft Sans Serif", 9.75F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label14.Location = new System.Drawing.Point(6, 63);
            this.label14.Name = "label14";
            this.label14.Size = new System.Drawing.Size(17, 16);
            this.label14.TabIndex = 12;
            this.label14.Text = "Δ";
            // 
            // label13
            // 
            this.label13.AutoSize = true;
            this.label13.Font = new System.Drawing.Font("Microsoft Sans Serif", 9.75F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label13.Location = new System.Drawing.Point(6, 40);
            this.label13.Name = "label13";
            this.label13.Size = new System.Drawing.Size(17, 16);
            this.label13.TabIndex = 11;
            this.label13.Text = "Δ";
            // 
            // label12
            // 
            this.label12.AutoSize = true;
            this.label12.Font = new System.Drawing.Font("Microsoft Sans Serif", 9.75F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label12.Location = new System.Drawing.Point(6, 19);
            this.label12.Name = "label12";
            this.label12.Size = new System.Drawing.Size(17, 16);
            this.label12.TabIndex = 10;
            this.label12.Text = "Δ";
            // 
            // counterUpdateDecrement
            // 
            this.counterUpdateDecrement.DecimalPlaces = 2;
            this.counterUpdateDecrement.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.counterUpdateDecrement.Increment = new decimal(new int[] {
            10,
            0,
            0,
            131072});
            this.counterUpdateDecrement.Location = new System.Drawing.Point(47, 40);
            this.counterUpdateDecrement.Maximum = new decimal(new int[] {
            99,
            0,
            0,
            131072});
            this.counterUpdateDecrement.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.counterUpdateDecrement.Name = "counterUpdateDecrement";
            this.counterUpdateDecrement.Size = new System.Drawing.Size(72, 19);
            this.counterUpdateDecrement.TabIndex = 7;
            this.counterUpdateDecrement.Value = new decimal(new int[] {
            6,
            0,
            0,
            65536});
            this.counterUpdateDecrement.ValueChanged += new System.EventHandler(this.counterUpdateDecrement_ValueChanged);
            // 
            // counterUpdateIncrement
            // 
            this.counterUpdateIncrement.DecimalPlaces = 2;
            this.counterUpdateIncrement.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.counterUpdateIncrement.Increment = new decimal(new int[] {
            1,
            0,
            0,
            65536});
            this.counterUpdateIncrement.Location = new System.Drawing.Point(47, 17);
            this.counterUpdateIncrement.Maximum = new decimal(new int[] {
            5,
            0,
            0,
            0});
            this.counterUpdateIncrement.Minimum = new decimal(new int[] {
            101,
            0,
            0,
            131072});
            this.counterUpdateIncrement.Name = "counterUpdateIncrement";
            this.counterUpdateIncrement.Size = new System.Drawing.Size(72, 19);
            this.counterUpdateIncrement.TabIndex = 5;
            this.counterUpdateIncrement.Value = new decimal(new int[] {
            12,
            0,
            0,
            65536});
            this.counterUpdateIncrement.ValueChanged += new System.EventHandler(this.counterUpdateIncrement_ValueChanged);
            // 
            // counterIterations
            // 
            this.counterIterations.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.counterIterations.Increment = new decimal(new int[] {
            100,
            0,
            0,
            0});
            this.counterIterations.Location = new System.Drawing.Point(684, 206);
            this.counterIterations.Maximum = new decimal(new int[] {
            1000000,
            0,
            0,
            0});
            this.counterIterations.Minimum = new decimal(new int[] {
            100,
            0,
            0,
            0});
            this.counterIterations.Name = "counterIterations";
            this.counterIterations.Size = new System.Drawing.Size(72, 19);
            this.counterIterations.TabIndex = 56;
            this.counterIterations.Value = new decimal(new int[] {
            10000,
            0,
            0,
            0});
            this.counterIterations.ValueChanged += new System.EventHandler(this.counterIterations_ValueChanged);
            // 
            // label16
            // 
            this.label16.AutoSize = true;
            this.label16.Location = new System.Drawing.Point(634, 208);
            this.label16.Name = "label16";
            this.label16.Size = new System.Drawing.Size(50, 13);
            this.label16.TabIndex = 55;
            this.label16.Text = "Iterations";
            // 
            // chkSynchronizeViews
            // 
            this.chkSynchronizeViews.AutoSize = true;
            this.chkSynchronizeViews.Location = new System.Drawing.Point(428, 192);
            this.chkSynchronizeViews.Name = "chkSynchronizeViews";
            this.chkSynchronizeViews.Size = new System.Drawing.Size(176, 17);
            this.chkSynchronizeViews.TabIndex = 57;
            this.chkSynchronizeViews.Text = "Synchronize views with iteration";
            this.chkSynchronizeViews.UseVisualStyleBackColor = true;
            this.chkSynchronizeViews.CheckedChanged += new System.EventHandler(this.chkSynchronizeViews_CheckedChanged);
            // 
            // comboMatrixBlockSize
            // 
            this.comboMatrixBlockSize.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.comboMatrixBlockSize.FormattingEnabled = true;
            this.comboMatrixBlockSize.Items.AddRange(new object[] {
            "Float 8x8",
            "Float 4x4"});
            this.comboMatrixBlockSize.Location = new System.Drawing.Point(333, 143);
            this.comboMatrixBlockSize.Name = "comboMatrixBlockSize";
            this.comboMatrixBlockSize.Size = new System.Drawing.Size(79, 21);
            this.comboMatrixBlockSize.TabIndex = 58;
            this.comboMatrixBlockSize.SelectedIndexChanged += new System.EventHandler(this.comboMatrixBlockSize_SelectedIndexChanged);
            // 
            // networkSetupControl
            // 
            this.networkSetupControl.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
            | System.Windows.Forms.AnchorStyles.Right)));
            this.networkSetupControl.DataColumns = ((uint)(2u));
            this.networkSetupControl.DataInputs = ((uint)(1u));
            this.networkSetupControl.DataOutputs = ((uint)(1u));
            this.networkSetupControl.Font = new System.Drawing.Font("Microsoft Sans Serif", 8.25F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.networkSetupControl.Location = new System.Drawing.Point(12, 12);
            this.networkSetupControl.MaximumSize = new System.Drawing.Size(622, 125);
            this.networkSetupControl.MinimumSize = new System.Drawing.Size(622, 125);
            this.networkSetupControl.Name = "networkSetupControl";
            this.networkSetupControl.Size = new System.Drawing.Size(622, 125);
            this.networkSetupControl.TabIndex = 49;
            // 
            // label17
            // 
            this.label17.AutoSize = true;
            this.label17.Location = new System.Drawing.Point(274, 146);
            this.label17.Name = "label17";
            this.label17.Size = new System.Drawing.Size(58, 13);
            this.label17.TabIndex = 59;
            this.label17.Text = "Block size:";
            // 
            // SettingsForm
            // 
            this.ClientSize = new System.Drawing.Size(769, 231);
            this.CloseButton = false;
            this.CloseButtonVisible = false;
            this.Controls.Add(this.label17);
            this.Controls.Add(this.comboMatrixBlockSize);
            this.Controls.Add(this.chkSynchronizeViews);
            this.Controls.Add(this.counterIterations);
            this.Controls.Add(this.label16);
            this.Controls.Add(this.groupBoxRProp);
            this.Controls.Add(this.groupBox2);
            this.Controls.Add(this.chkAutoGenerate3DParameterViews);
            this.Controls.Add(this.chkAutoGenerateViews);
            this.Controls.Add(this.groupBox1);
            this.Controls.Add(this.label2);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.networkSetupControl);
            this.Controls.Add(this.comboAlgorithm);
            this.Controls.Add(this.btnLoadCSV);
            this.DockAreas = ((WeifenLuo.WinFormsUI.Docking.DockAreas)(((WeifenLuo.WinFormsUI.Docking.DockAreas.Float | WeifenLuo.WinFormsUI.Docking.DockAreas.DockTop) 
            | WeifenLuo.WinFormsUI.Docking.DockAreas.DockBottom)));
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
            this.HideOnClose = true;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.MinimumSize = new System.Drawing.Size(785, 270);
            this.Name = "SettingsForm";
            this.SizeGripStyle = System.Windows.Forms.SizeGripStyle.Hide;
            this.Text = "Neural Network Settings";
            this.Load += new System.EventHandler(this.SettingsForm_Load);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownNormalizationUpperBound)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownNormalizationLowerBound)).EndInit();
            this.groupBox2.ResumeLayout(false);
            this.groupBox2.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.counterL2Lambda)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterMomentum)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterLearnRate)).EndInit();
            this.groupBoxRProp.ResumeLayout(false);
            this.groupBoxRProp.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.counterUpdateMin)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterUpdateMax)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterUpdateDecrement)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterUpdateIncrement)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.counterIterations)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion
        public NetworkSetupControl networkSetupControl;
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
        public System.Windows.Forms.CheckBox chkAutoGenerate3DParameterViews;
        private System.Windows.Forms.GroupBox groupBox2;
        private System.Windows.Forms.Label label7;
        private System.Windows.Forms.Label label5;
        private System.Windows.Forms.Label label6;
        public System.Windows.Forms.NumericUpDown counterL2Lambda;
        public System.Windows.Forms.NumericUpDown counterMomentum;
        public System.Windows.Forms.NumericUpDown counterLearnRate;
        private System.Windows.Forms.GroupBox groupBoxRProp;
        private System.Windows.Forms.Label label8;
        public System.Windows.Forms.NumericUpDown counterUpdateDecrement;
        private System.Windows.Forms.Label label9;
        public System.Windows.Forms.NumericUpDown counterUpdateIncrement;
        private System.Windows.Forms.Label label10;
        public System.Windows.Forms.NumericUpDown counterUpdateMin;
        private System.Windows.Forms.Label label11;
        private System.Windows.Forms.Label label15;
        private System.Windows.Forms.Label label14;
        private System.Windows.Forms.Label label13;
        private System.Windows.Forms.Label label12;
        private System.Windows.Forms.NumericUpDown counterIterations;
        private System.Windows.Forms.Label label16;
        public System.Windows.Forms.CheckBox chkSynchronizeViews;
        public System.Windows.Forms.NumericUpDown counterUpdateMax;
        private System.Windows.Forms.ComboBox comboMatrixBlockSize;
        private System.Windows.Forms.Label label17;
    }
}
