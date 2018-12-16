namespace DeepTrainerTesterWinForms
{
    partial class NetworkSetupControl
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

        #region Component Designer generated code

        /// <summary> 
        /// Required method for Designer support - do not modify 
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(NetworkSetupControl));
            this.trackBar1 = new System.Windows.Forms.TrackBar();
            this.groupSetup = new System.Windows.Forms.GroupBox();
            this.chkLockActivationCombos = new System.Windows.Forms.CheckBox();
            this.imageList = new System.Windows.Forms.ImageList(this.components);
            this.label2 = new System.Windows.Forms.Label();
            this.label1 = new System.Windows.Forms.Label();
            ((System.ComponentModel.ISupportInitialize)(this.trackBar1)).BeginInit();
            this.groupSetup.SuspendLayout();
            this.SuspendLayout();
            // 
            // trackBar1
            // 
            this.trackBar1.LargeChange = 1;
            this.trackBar1.Location = new System.Drawing.Point(85, 16);
            this.trackBar1.Maximum = 8;
            this.trackBar1.Minimum = 1;
            this.trackBar1.Name = "trackBar1";
            this.trackBar1.Size = new System.Drawing.Size(445, 45);
            this.trackBar1.TabIndex = 0;
            this.trackBar1.Value = 2;
            this.trackBar1.Scroll += new System.EventHandler(this.trackBar1_Scroll);
            // 
            // groupSetup
            // 
            this.groupSetup.Controls.Add(this.chkLockActivationCombos);
            this.groupSetup.Controls.Add(this.label2);
            this.groupSetup.Controls.Add(this.label1);
            this.groupSetup.Controls.Add(this.trackBar1);
            this.groupSetup.Location = new System.Drawing.Point(3, 3);
            this.groupSetup.Name = "groupSetup";
            this.groupSetup.Size = new System.Drawing.Size(615, 120);
            this.groupSetup.TabIndex = 21;
            this.groupSetup.TabStop = false;
            this.groupSetup.Text = "Neural Network Topology";
            // 
            // chkLockActivationCombos
            // 
            this.chkLockActivationCombos.Appearance = System.Windows.Forms.Appearance.Button;
            this.chkLockActivationCombos.CheckAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.chkLockActivationCombos.FlatAppearance.BorderColor = System.Drawing.SystemColors.Control;
            this.chkLockActivationCombos.FlatAppearance.BorderSize = 0;
            this.chkLockActivationCombos.FlatAppearance.CheckedBackColor = System.Drawing.SystemColors.Control;
            this.chkLockActivationCombos.FlatAppearance.MouseDownBackColor = System.Drawing.SystemColors.Control;
            this.chkLockActivationCombos.FlatAppearance.MouseOverBackColor = System.Drawing.SystemColors.Control;
            this.chkLockActivationCombos.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.chkLockActivationCombos.ImageKey = "unlock.png";
            this.chkLockActivationCombos.ImageList = this.imageList;
            this.chkLockActivationCombos.Location = new System.Drawing.Point(42, 90);
            this.chkLockActivationCombos.Name = "chkLockActivationCombos";
            this.chkLockActivationCombos.Size = new System.Drawing.Size(26, 20);
            this.chkLockActivationCombos.TabIndex = 23;
            this.chkLockActivationCombos.UseVisualStyleBackColor = true;
            this.chkLockActivationCombos.CheckedChanged += new System.EventHandler(this.chkLockActivationCombos_CheckedChanged);
            // 
            // imageList
            // 
            this.imageList.ImageStream = ((System.Windows.Forms.ImageListStreamer)(resources.GetObject("imageList.ImageStream")));
            this.imageList.TransparentColor = System.Drawing.Color.Transparent;
            this.imageList.Images.SetKeyName(0, "lock.png");
            this.imageList.Images.SetKeyName(1, "unlock.png");
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(553, 27);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(47, 13);
            this.label2.TabIndex = 22;
            this.label2.Text = "Outputs:";
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(19, 27);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(39, 13);
            this.label1.TabIndex = 21;
            this.label1.Text = "Inputs:";
            // 
            // NetworkSetupControl
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.groupSetup);
            this.MaximumSize = new System.Drawing.Size(622, 125);
            this.MinimumSize = new System.Drawing.Size(622, 125);
            this.Name = "NetworkSetupControl";
            this.Size = new System.Drawing.Size(622, 125);
            ((System.ComponentModel.ISupportInitialize)(this.trackBar1)).EndInit();
            this.groupSetup.ResumeLayout(false);
            this.groupSetup.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.TrackBar trackBar1;
        private System.Windows.Forms.GroupBox groupSetup;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.CheckBox chkLockActivationCombos;
        private System.Windows.Forms.ImageList imageList;
    }
}
