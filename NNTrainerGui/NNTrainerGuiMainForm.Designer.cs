namespace NNTrainerGui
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
            this.btnLoadCSV = new System.Windows.Forms.Button();
            this.textBox17 = new System.Windows.Forms.TextBox();
            this.textBox18 = new System.Windows.Forms.TextBox();
            this.chkShowInternals = new System.Windows.Forms.CheckBox();
            this.SuspendLayout();
            // 
            // btnLoadCSV
            // 
            this.btnLoadCSV.Location = new System.Drawing.Point(12, 12);
            this.btnLoadCSV.Name = "btnLoadCSV";
            this.btnLoadCSV.Size = new System.Drawing.Size(75, 23);
            this.btnLoadCSV.TabIndex = 0;
            this.btnLoadCSV.Text = "Load CSV";
            this.btnLoadCSV.UseVisualStyleBackColor = true;
            this.btnLoadCSV.Click += new System.EventHandler(this.btnLoadCSV_Click);
            // 
            // textBox17
            // 
            this.textBox17.Location = new System.Drawing.Point(12, 41);
            this.textBox17.MaxLength = 1000000;
            this.textBox17.Name = "textBox17";
            this.textBox17.ScrollBars = System.Windows.Forms.ScrollBars.Both;
            this.textBox17.Size = new System.Drawing.Size(365, 20);
            this.textBox17.TabIndex = 32;
            // 
            // textBox18
            // 
            this.textBox18.Enabled = false;
            this.textBox18.Location = new System.Drawing.Point(12, 67);
            this.textBox18.Name = "textBox18";
            this.textBox18.Size = new System.Drawing.Size(365, 20);
            this.textBox18.TabIndex = 33;
            // 
            // chkShowInternals
            // 
            this.chkShowInternals.Appearance = System.Windows.Forms.Appearance.Button;
            this.chkShowInternals.AutoSize = true;
            this.chkShowInternals.Location = new System.Drawing.Point(93, 12);
            this.chkShowInternals.Name = "chkShowInternals";
            this.chkShowInternals.Size = new System.Drawing.Size(87, 23);
            this.chkShowInternals.TabIndex = 36;
            this.chkShowInternals.Text = "Show Internals";
            this.chkShowInternals.UseVisualStyleBackColor = true;
            this.chkShowInternals.CheckedChanged += new System.EventHandler(this.chkShowInternals_CheckedChanged);
            // 
            // NNTrainerGuiMainForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(430, 209);
            this.Controls.Add(this.chkShowInternals);
            this.Controls.Add(this.textBox18);
            this.Controls.Add(this.textBox17);
            this.Controls.Add(this.btnLoadCSV);
            this.Name = "NNTrainerGuiMainForm";
            this.Text = "Form1";
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Button btnLoadCSV;
        private System.Windows.Forms.TextBox textBox16;
        private System.Windows.Forms.TextBox textBox17;
        private System.Windows.Forms.TextBox textBox18;
        private System.Windows.Forms.CheckBox chkShowInternals;
    }
}

