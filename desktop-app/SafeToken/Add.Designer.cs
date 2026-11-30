namespace _2FA_Token_Generator_App
{
    partial class Add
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Add));
            this.accountNameLabel = new System.Windows.Forms.Label();
            this.accNameTextbox = new System.Windows.Forms.TextBox();
            this.AddAccountButton = new System.Windows.Forms.Button();
            this.clearButton = new System.Windows.Forms.Button();
            this.inputKey = new System.Windows.Forms.Label();
            this.keyTextbox = new System.Windows.Forms.TextBox();
            this.DeviceName = new System.Windows.Forms.Label();
            this.label1 = new System.Windows.Forms.Label();
            this.pictureBox2 = new System.Windows.Forms.PictureBox();
            this.settingButton = new System.Windows.Forms.Button();
            this.homeButton = new System.Windows.Forms.Button();
            this.exitButton = new System.Windows.Forms.Button();
            this.AddAccButton = new System.Windows.Forms.Button();
            this.DeleteAccButton = new System.Windows.Forms.Button();
            this.pictureBox1 = new System.Windows.Forms.PictureBox();
            this.comLabel = new System.Windows.Forms.Label();
            this.logoutButton = new System.Windows.Forms.Button();
            this.btnStartCamera = new System.Windows.Forms.Button();
            this.btnSelectImage = new System.Windows.Forms.Button();
            this.txtQRCodeResult = new System.Windows.Forms.TextBox();
            this.comboBoxCameras = new System.Windows.Forms.ComboBox();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox2)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox1)).BeginInit();
            this.SuspendLayout();
            // 
            // accountNameLabel
            // 
            this.accountNameLabel.AutoSize = true;
            this.accountNameLabel.Font = new System.Drawing.Font("Bahnschrift SemiLight", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.accountNameLabel.Location = new System.Drawing.Point(170, 106);
            this.accountNameLabel.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
            this.accountNameLabel.Name = "accountNameLabel";
            this.accountNameLabel.Size = new System.Drawing.Size(185, 19);
            this.accountNameLabel.TabIndex = 19;
            this.accountNameLabel.Text = "Enter the Account Name";
            // 
            // accNameTextbox
            // 
            this.accNameTextbox.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.accNameTextbox.Font = new System.Drawing.Font("Bahnschrift SemiLight", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.accNameTextbox.Location = new System.Drawing.Point(170, 130);
            this.accNameTextbox.Margin = new System.Windows.Forms.Padding(2);
            this.accNameTextbox.Name = "accNameTextbox";
            this.accNameTextbox.Size = new System.Drawing.Size(372, 27);
            this.accNameTextbox.TabIndex = 18;
            this.accNameTextbox.TextChanged += new System.EventHandler(this.accNameTextbox_TextChanged);
            // 
            // AddAccountButton
            // 
            this.AddAccountButton.Font = new System.Drawing.Font("Bahnschrift", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.AddAccountButton.Image = ((System.Drawing.Image)(resources.GetObject("AddAccountButton.Image")));
            this.AddAccountButton.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.AddAccountButton.Location = new System.Drawing.Point(170, 228);
            this.AddAccountButton.Margin = new System.Windows.Forms.Padding(2);
            this.AddAccountButton.Name = "AddAccountButton";
            this.AddAccountButton.Size = new System.Drawing.Size(136, 35);
            this.AddAccountButton.TabIndex = 17;
            this.AddAccountButton.Text = "Add Account";
            this.AddAccountButton.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.AddAccountButton.UseVisualStyleBackColor = true;
            this.AddAccountButton.Click += new System.EventHandler(this.AddAccountButton_Click);
            // 
            // clearButton
            // 
            this.clearButton.Location = new System.Drawing.Point(50, 235);
            this.clearButton.Margin = new System.Windows.Forms.Padding(2);
            this.clearButton.Name = "clearButton";
            this.clearButton.Size = new System.Drawing.Size(66, 28);
            this.clearButton.TabIndex = 16;
            this.clearButton.Text = "Clear";
            this.clearButton.UseVisualStyleBackColor = true;
            // 
            // inputKey
            // 
            this.inputKey.AutoSize = true;
            this.inputKey.Font = new System.Drawing.Font("Bahnschrift SemiLight", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.inputKey.Location = new System.Drawing.Point(166, 163);
            this.inputKey.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
            this.inputKey.Name = "inputKey";
            this.inputKey.Size = new System.Drawing.Size(294, 19);
            this.inputKey.TabIndex = 15;
            this.inputKey.Text = "Enter the Secret Key (in base32 format)";
            // 
            // keyTextbox
            // 
            this.keyTextbox.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.keyTextbox.Font = new System.Drawing.Font("Bahnschrift SemiLight", 12F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.keyTextbox.Location = new System.Drawing.Point(170, 188);
            this.keyTextbox.Margin = new System.Windows.Forms.Padding(2);
            this.keyTextbox.Name = "keyTextbox";
            this.keyTextbox.Size = new System.Drawing.Size(372, 27);
            this.keyTextbox.TabIndex = 14;
            this.keyTextbox.TextChanged += new System.EventHandler(this.keyTextbox_TextChanged);
            // 
            // DeviceName
            // 
            this.DeviceName.AutoSize = true;
            this.DeviceName.Font = new System.Drawing.Font("Bahnschrift", 10.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.DeviceName.Location = new System.Drawing.Point(250, 7);
            this.DeviceName.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
            this.DeviceName.Name = "DeviceName";
            this.DeviceName.Size = new System.Drawing.Size(21, 18);
            this.DeviceName.TabIndex = 21;
            this.DeviceName.Text = "12";
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Font = new System.Drawing.Font("Bahnschrift", 10.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label1.Location = new System.Drawing.Point(163, 7);
            this.label1.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(97, 18);
            this.label1.TabIndex = 20;
            this.label1.Text = "TOTP Device: ";
            // 
            // pictureBox2
            // 
            this.pictureBox2.BackColor = System.Drawing.Color.Transparent;
            this.pictureBox2.BackgroundImage = ((System.Drawing.Image)(resources.GetObject("pictureBox2.BackgroundImage")));
            this.pictureBox2.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Zoom;
            this.pictureBox2.Location = new System.Drawing.Point(38, 10);
            this.pictureBox2.Margin = new System.Windows.Forms.Padding(2);
            this.pictureBox2.Name = "pictureBox2";
            this.pictureBox2.Size = new System.Drawing.Size(75, 68);
            this.pictureBox2.TabIndex = 28;
            this.pictureBox2.TabStop = false;
            // 
            // settingButton
            // 
            this.settingButton.BackColor = System.Drawing.Color.DimGray;
            this.settingButton.FlatAppearance.BorderSize = 0;
            this.settingButton.FlatAppearance.MouseOverBackColor = System.Drawing.Color.Gray;
            this.settingButton.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.settingButton.Font = new System.Drawing.Font("Bahnschrift Light", 13.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.settingButton.ForeColor = System.Drawing.Color.White;
            this.settingButton.Image = ((System.Drawing.Image)(resources.GetObject("settingButton.Image")));
            this.settingButton.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.settingButton.Location = new System.Drawing.Point(9, 208);
            this.settingButton.Margin = new System.Windows.Forms.Padding(2);
            this.settingButton.Name = "settingButton";
            this.settingButton.Size = new System.Drawing.Size(144, 35);
            this.settingButton.TabIndex = 27;
            this.settingButton.Text = "       Settings";
            this.settingButton.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.settingButton.UseVisualStyleBackColor = false;
            this.settingButton.Click += new System.EventHandler(this.settingButton_Click);
            // 
            // homeButton
            // 
            this.homeButton.BackColor = System.Drawing.Color.DimGray;
            this.homeButton.FlatAppearance.BorderSize = 0;
            this.homeButton.FlatAppearance.MouseDownBackColor = System.Drawing.Color.Black;
            this.homeButton.FlatAppearance.MouseOverBackColor = System.Drawing.Color.Gray;
            this.homeButton.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.homeButton.Font = new System.Drawing.Font("Bahnschrift Light", 13.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.homeButton.ForeColor = System.Drawing.Color.White;
            this.homeButton.Image = ((System.Drawing.Image)(resources.GetObject("homeButton.Image")));
            this.homeButton.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.homeButton.Location = new System.Drawing.Point(9, 90);
            this.homeButton.Margin = new System.Windows.Forms.Padding(2);
            this.homeButton.Name = "homeButton";
            this.homeButton.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.homeButton.Size = new System.Drawing.Size(144, 34);
            this.homeButton.TabIndex = 26;
            this.homeButton.Text = "       Home";
            this.homeButton.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.homeButton.UseVisualStyleBackColor = false;
            this.homeButton.Click += new System.EventHandler(this.homeButton_Click);
            // 
            // exitButton
            // 
            this.exitButton.BackColor = System.Drawing.Color.DimGray;
            this.exitButton.FlatAppearance.BorderSize = 0;
            this.exitButton.FlatAppearance.MouseOverBackColor = System.Drawing.Color.WhiteSmoke;
            this.exitButton.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.exitButton.Font = new System.Drawing.Font("Bahnschrift SemiBold", 13.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.exitButton.ForeColor = System.Drawing.Color.White;
            this.exitButton.Image = ((System.Drawing.Image)(resources.GetObject("exitButton.Image")));
            this.exitButton.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.exitButton.Location = new System.Drawing.Point(9, 325);
            this.exitButton.Margin = new System.Windows.Forms.Padding(2);
            this.exitButton.Name = "exitButton";
            this.exitButton.Size = new System.Drawing.Size(144, 35);
            this.exitButton.TabIndex = 25;
            this.exitButton.Text = "Exit";
            this.exitButton.UseVisualStyleBackColor = false;
            this.exitButton.Click += new System.EventHandler(this.exitButton_Click);
            // 
            // AddAccButton
            // 
            this.AddAccButton.BackColor = System.Drawing.Color.DimGray;
            this.AddAccButton.FlatAppearance.BorderSize = 0;
            this.AddAccButton.FlatAppearance.MouseOverBackColor = System.Drawing.Color.Gray;
            this.AddAccButton.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.AddAccButton.Font = new System.Drawing.Font("Bahnschrift", 13.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.AddAccButton.ForeColor = System.Drawing.Color.White;
            this.AddAccButton.Image = ((System.Drawing.Image)(resources.GetObject("AddAccButton.Image")));
            this.AddAccButton.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.AddAccButton.Location = new System.Drawing.Point(9, 129);
            this.AddAccButton.Margin = new System.Windows.Forms.Padding(2);
            this.AddAccButton.Name = "AddAccButton";
            this.AddAccButton.Size = new System.Drawing.Size(144, 34);
            this.AddAccButton.TabIndex = 22;
            this.AddAccButton.Text = "       Add";
            this.AddAccButton.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.AddAccButton.UseVisualStyleBackColor = false;
            this.AddAccButton.Click += new System.EventHandler(this.AddAccButton_Click);
            // 
            // DeleteAccButton
            // 
            this.DeleteAccButton.BackColor = System.Drawing.Color.DimGray;
            this.DeleteAccButton.FlatAppearance.BorderSize = 0;
            this.DeleteAccButton.FlatAppearance.MouseOverBackColor = System.Drawing.Color.Gray;
            this.DeleteAccButton.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.DeleteAccButton.Font = new System.Drawing.Font("Bahnschrift Light", 13.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.DeleteAccButton.ForeColor = System.Drawing.Color.White;
            this.DeleteAccButton.Image = ((System.Drawing.Image)(resources.GetObject("DeleteAccButton.Image")));
            this.DeleteAccButton.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.DeleteAccButton.Location = new System.Drawing.Point(9, 168);
            this.DeleteAccButton.Margin = new System.Windows.Forms.Padding(2);
            this.DeleteAccButton.Name = "DeleteAccButton";
            this.DeleteAccButton.Size = new System.Drawing.Size(144, 35);
            this.DeleteAccButton.TabIndex = 23;
            this.DeleteAccButton.Text = "       Delete";
            this.DeleteAccButton.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.DeleteAccButton.UseVisualStyleBackColor = false;
            this.DeleteAccButton.Click += new System.EventHandler(this.DeleteAccButton_Click);
            // 
            // pictureBox1
            // 
            this.pictureBox1.BackgroundImage = ((System.Drawing.Image)(resources.GetObject("pictureBox1.BackgroundImage")));
            this.pictureBox1.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Stretch;
            this.pictureBox1.Location = new System.Drawing.Point(-1, -1);
            this.pictureBox1.Margin = new System.Windows.Forms.Padding(2);
            this.pictureBox1.Name = "pictureBox1";
            this.pictureBox1.Size = new System.Drawing.Size(154, 372);
            this.pictureBox1.TabIndex = 24;
            this.pictureBox1.TabStop = false;
            this.pictureBox1.Click += new System.EventHandler(this.pictureBox1_Click);
            // 
            // comLabel
            // 
            this.comLabel.AutoSize = true;
            this.comLabel.Font = new System.Drawing.Font("Bahnschrift", 10.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.comLabel.Location = new System.Drawing.Point(469, 7);
            this.comLabel.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
            this.comLabel.Name = "comLabel";
            this.comLabel.Size = new System.Drawing.Size(76, 18);
            this.comLabel.TabIndex = 29;
            this.comLabel.Text = "Port Label";
            // 
            // logoutButton
            // 
            this.logoutButton.BackColor = System.Drawing.Color.DimGray;
            this.logoutButton.FlatAppearance.BorderSize = 0;
            this.logoutButton.FlatAppearance.MouseOverBackColor = System.Drawing.Color.WhiteSmoke;
            this.logoutButton.FlatStyle = System.Windows.Forms.FlatStyle.Flat;
            this.logoutButton.Font = new System.Drawing.Font("Bahnschrift Light", 13.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.logoutButton.ForeColor = System.Drawing.Color.White;
            this.logoutButton.Image = ((System.Drawing.Image)(resources.GetObject("logoutButton.Image")));
            this.logoutButton.ImageAlign = System.Drawing.ContentAlignment.MiddleLeft;
            this.logoutButton.Location = new System.Drawing.Point(9, 285);
            this.logoutButton.Margin = new System.Windows.Forms.Padding(2);
            this.logoutButton.Name = "logoutButton";
            this.logoutButton.Size = new System.Drawing.Size(144, 35);
            this.logoutButton.TabIndex = 30;
            this.logoutButton.Text = "Log Out";
            this.logoutButton.UseVisualStyleBackColor = false;
            this.logoutButton.Click += new System.EventHandler(this.button1_Click);
            // 
            // btnStartCamera
            // 
            this.btnStartCamera.Location = new System.Drawing.Point(170, 42);
            this.btnStartCamera.Name = "btnStartCamera";
            this.btnStartCamera.Size = new System.Drawing.Size(106, 23);
            this.btnStartCamera.TabIndex = 31;
            this.btnStartCamera.Text = "Start Camera";
            this.btnStartCamera.UseVisualStyleBackColor = true;
            this.btnStartCamera.Click += new System.EventHandler(this.btnStartCamera_Click);
            // 
            // btnSelectImage
            // 
            this.btnSelectImage.Location = new System.Drawing.Point(170, 71);
            this.btnSelectImage.Name = "btnSelectImage";
            this.btnSelectImage.Size = new System.Drawing.Size(125, 23);
            this.btnSelectImage.TabIndex = 32;
            this.btnSelectImage.Text = "Select Images";
            this.btnSelectImage.UseVisualStyleBackColor = true;
            this.btnSelectImage.Click += new System.EventHandler(this.btnSelectImage_Click);
            // 
            // txtQRCodeResult
            // 
            this.txtQRCodeResult.Location = new System.Drawing.Point(311, 73);
            this.txtQRCodeResult.Name = "txtQRCodeResult";
            this.txtQRCodeResult.Size = new System.Drawing.Size(219, 20);
            this.txtQRCodeResult.TabIndex = 33;
            // 
            // comboBoxCameras
            // 
            this.comboBoxCameras.FormattingEnabled = true;
            this.comboBoxCameras.Location = new System.Drawing.Point(311, 42);
            this.comboBoxCameras.Name = "comboBoxCameras";
            this.comboBoxCameras.Size = new System.Drawing.Size(121, 21);
            this.comboBoxCameras.TabIndex = 34;
            // 
            // Add
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.BackColor = System.Drawing.Color.White;
            this.ClientSize = new System.Drawing.Size(559, 370);
            this.Controls.Add(this.comboBoxCameras);
            this.Controls.Add(this.txtQRCodeResult);
            this.Controls.Add(this.btnSelectImage);
            this.Controls.Add(this.btnStartCamera);
            this.Controls.Add(this.logoutButton);
            this.Controls.Add(this.comLabel);
            this.Controls.Add(this.pictureBox2);
            this.Controls.Add(this.settingButton);
            this.Controls.Add(this.homeButton);
            this.Controls.Add(this.exitButton);
            this.Controls.Add(this.AddAccButton);
            this.Controls.Add(this.DeleteAccButton);
            this.Controls.Add(this.pictureBox1);
            this.Controls.Add(this.DeviceName);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.accountNameLabel);
            this.Controls.Add(this.accNameTextbox);
            this.Controls.Add(this.AddAccountButton);
            this.Controls.Add(this.clearButton);
            this.Controls.Add(this.inputKey);
            this.Controls.Add(this.keyTextbox);
            this.DoubleBuffered = true;
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.None;
            this.Margin = new System.Windows.Forms.Padding(2);
            this.Name = "Add";
            this.StartPosition = System.Windows.Forms.FormStartPosition.Manual;
            this.Text = "Form3";
            this.Load += new System.EventHandler(this.Form3_Load);
            this.MouseDown += new System.Windows.Forms.MouseEventHandler(this.mouse_Down);
            this.MouseMove += new System.Windows.Forms.MouseEventHandler(this.mouse_Move);
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox2)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox1)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Label accountNameLabel;
        private System.Windows.Forms.TextBox accNameTextbox;
        private System.Windows.Forms.Button AddAccountButton;
        private System.Windows.Forms.Button clearButton;
        private System.Windows.Forms.Label inputKey;
        private System.Windows.Forms.TextBox keyTextbox;
        private System.Windows.Forms.Label DeviceName;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.PictureBox pictureBox2;
        private System.Windows.Forms.Button settingButton;
        private System.Windows.Forms.Button homeButton;
        private System.Windows.Forms.Button exitButton;
        private System.Windows.Forms.Button AddAccButton;
        private System.Windows.Forms.Button DeleteAccButton;
        private System.Windows.Forms.PictureBox pictureBox1;
        private System.Windows.Forms.Label comLabel;
        private System.Windows.Forms.Button logoutButton;
        private System.Windows.Forms.Button btnStartCamera;
        private System.Windows.Forms.Button btnSelectImage;
        private System.Windows.Forms.TextBox txtQRCodeResult;
        private System.Windows.Forms.ComboBox comboBoxCameras;
    }
}