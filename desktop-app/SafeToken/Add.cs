using System;
using System.Collections.Generic;
using System.Collections.Specialized;
using System.ComponentModel;
using System.Data;
using System.Diagnostics;
using System.Drawing;
using System.IO.Ports;
using System.Linq;
using System.Net.Sockets;
using System.Reflection;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using AForge.Video;
using AForge.Video.DirectShow;
using ZXing;

namespace _2FA_Token_Generator_App
{
    public partial class Add : Form
    {
        private string deviceName;
        public Point mouseLocation;
        private SerialPort serialPortForm3;
        private FilterInfoCollection videoDevices;
        private VideoCaptureDevice videoSource;
        private readonly object bitmapLock = new object(); // Lock for bitmap access
        public string DeviceName3
        {
            get { return deviceName; }
            set { deviceName = value; }
        }
        public void SetSerialPort(SerialPort port)
        {
            serialPortForm3 = port;
        }
        public Add()
        {
            InitializeComponent();
            this.Text = "2FA Token Generator";
            this.Icon = new Icon("ico_form1.ico");
            // Initialize video devices
            videoDevices = new FilterInfoCollection(FilterCategory.VideoInputDevice);
            foreach (FilterInfo device in videoDevices)
            {
                comboBoxCameras.Items.Add(device.Name);
            }
            if (comboBoxCameras.Items.Count > 0)
            {
                comboBoxCameras.SelectedIndex = 0;
            }
        }
        
        private void Form3_Load(object sender, EventArgs e)
        {
            DeviceName.Text = DeviceName3;
            comLabel.Text = $"Port: {serialPortForm3.PortName}";

            homeButton.Parent = pictureBox1;
            homeButton.BackColor = Color.Transparent;
            AddAccButton.Parent = pictureBox1;
            AddAccButton.BackColor = Color.Transparent;
            DeleteAccButton.Parent = pictureBox1;
            DeleteAccButton.BackColor = Color.Transparent;
            exitButton.Parent = pictureBox1;
            exitButton.BackColor = Color.Transparent;
            settingButton.Parent = pictureBox1;
            settingButton.BackColor = Color.Transparent;
            pictureBox2.Parent = pictureBox1;
            pictureBox2.BackColor = Color.Transparent;
            logoutButton.Parent = pictureBox1;
            logoutButton.BackColor = Color.Transparent;
        }

        private void accNameTextbox_TextChanged(object sender, EventArgs e)
        {

        }


        private void homeButton_Click(object sender, EventArgs e)
        {
            Home form2 = new Home();
            form2.SetSerialPort(serialPortForm3);
            form2.DeviceName1 = this.DeviceName3;
            form2.Location = this.Location;
            form2.Show();
            
            this.Hide();
        }

        private void DeleteAccButton_Click(object sender, EventArgs e)
        {
            Delete form3 = new Delete();
            form3.SetSerialPort(serialPortForm3);
            form3.DeviceName3 = this.DeviceName3;
            form3.Location = this.Location;
            form3.Show();
            this.Hide();
        }

        private void AddAccButton_Click(object sender, EventArgs e)
        {
            
        }

        private void pictureBox1_Click(object sender, EventArgs e)
        {

        }

        private void settingButton_Click(object sender, EventArgs e)
        {
            Settings form4 = new Settings();
            form4.SetSerialPort(serialPortForm3);
            form4.DeviceName3 = this.DeviceName3;
            form4.Location = this.Location;
            form4.Show();
            this.Hide();
        }

        private void exitButton_Click(object sender, EventArgs e)
        {
            DialogResult result = MessageBox.Show("Apakah Anda yakin ingin keluar?", "Log Out?",
                                                  MessageBoxButtons.YesNo, MessageBoxIcon.Question);
            if (result == DialogResult.Yes)
            {
                serialPortForm3.ReadTimeout = 5000; // 5 seconds
                
                try
                {
                    // Baca respons dari perangkat
                    serialPortForm3.Write("logout\n");
                    System.Threading.Thread.Sleep(1000);
                    string response = serialPortForm3.ReadExisting();
                    response = response.Substring(7);
                    if (response.Trim() == "out")
                    {
                        serialPortForm3.Close();
                        Application.Exit();
                    }
                    else
                    {
                        MessageBox.Show("Connection failed. Invalid response.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    }
                }
                catch (TimeoutException)
                {
                    // Handle timeout - show a notification dialog
                    MessageBox.Show("Connection timeout. No response received within 5 seconds.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                }
            }
        }

        private void button1_Click(object sender, EventArgs e)
        {
            serialPortForm3.ReadTimeout = 5000; // 5 seconds
            
            try
            {
                serialPortForm3.Write("logout\n");
                System.Threading.Thread.Sleep(1000);
                string response = serialPortForm3.ReadExisting();
                response = response.Substring(7);
                if (response.Trim() == "out")
                {
                    Login form1 = new Login();
                    form1.Location = this.Location;
                    form1.Show();
                    this.Hide();
                    serialPortForm3.Close();
                }
                else
                {
                    MessageBox.Show("Connection failed. Invalid response.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                }
            }
            catch (TimeoutException)
            {
                // Handle timeout - show a notification dialog
                MessageBox.Show("Connection timeout. No response received within 5 seconds.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void mouse_Move(object sender, MouseEventArgs e)
        {
            if (e.Button == MouseButtons.Left)
            {
                Point mousePose = Control.MousePosition;
                mousePose.Offset(mouseLocation.X, mouseLocation.Y);
                Location = mousePose;
            }
        }

        private void mouse_Down(object sender, MouseEventArgs e)
        {
            mouseLocation = new Point(-e.X, -e.Y);
        }

        private void keyTextbox_TextChanged(object sender, EventArgs e)
        {

        }

        private void AddAccountButton_Click(object sender, EventArgs e)
        {
            // Mendapatkan teks dari accNameTextbox dan keyTextbox
            string accountName = accNameTextbox.Text;
            string accountKey = keyTextbox.Text;

            Debug.Write("Akun yang ditambahkan:");
            Debug.WriteLine(accountName);
            Debug.Write("Secret Key yang ditambahkan:");
            Debug.WriteLine(accountKey);

            // Memastikan bahwa kedua kolom tidak kosong
            if (!string.IsNullOrEmpty(accountName) && !string.IsNullOrEmpty(accountKey))
            {
                // Menggabungkan teks dari kedua kolom menjadi satu string
                string combinedText = $"add {accountName}/{accountKey}";
                Debug.WriteLine(combinedText);

                // Mengirimkan string ke serial port jika serial port sudah diinisialisasi
                if (serialPortForm3 != null && serialPortForm3.IsOpen)
                {
                    serialPortForm3.WriteLine(combinedText);
                }

                // Membersihkan teks di kedua kolom setelah pengiriman
                accNameTextbox.Clear();
                keyTextbox.Clear();
                System.Threading.Thread.Sleep(1000);
                string response = serialPortForm3.ReadExisting();
                //MessageBox.Show(response);
                MessageBox.Show("Account added successfully", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
            }
            else
            {
                // Menampilkan pesan kesalahan jika salah satu kolom kosong
                MessageBox.Show("Please fill in both Account Name and Key.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }
        private void btnStartCamera_Click(object sender, EventArgs e)
        {
            try
            {
                if (videoSource != null && videoSource.IsRunning)
                {
                    videoSource.SignalToStop();
                    // Use a task to avoid blocking the UI thread
                    Task.Run(() =>
                    {
                        videoSource.WaitForStop();
                        // Safely remove event handler on the UI thread
                        if (InvokeRequired)
                        {
                            Invoke(new Action(() => videoSource.NewFrame -= video_NewFrame));
                        }
                        else
                        {
                            videoSource.NewFrame -= video_NewFrame;
                        }
                    });
                }

                videoSource = new VideoCaptureDevice(videoDevices[comboBoxCameras.SelectedIndex].MonikerString);
                videoSource.NewFrame += new NewFrameEventHandler(video_NewFrame);
                videoSource.Start();
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Error starting camera: {ex.Message}", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void video_NewFrame(object sender, NewFrameEventArgs eventArgs)
        {
            try
            {
                Bitmap bitmap = (Bitmap)eventArgs.Frame.Clone();

                BarcodeReader reader = new BarcodeReader();
                var result = reader.Decode(bitmap);

                if (result != null)
                {
                    string qrCodeText = result.Text;
                    txtQRCodeResult.Text = qrCodeText;


                    if (qrCodeText.StartsWith("otpauth://totp/"))
                    {
                        Uri uri = new Uri(qrCodeText);
                        var queryParams = ParseQueryString(uri.Query);
                        string secret = queryParams["secret"];
                        string issuer = queryParams["issuer"];

                        if (keyTextbox.InvokeRequired)
                        {
                            keyTextbox.Invoke(new Action(() => keyTextbox.Text = secret));
                        }
                        else
                        {
                            keyTextbox.Text = secret;
                        }

                        if (accNameTextbox.InvokeRequired)
                        {
                            accNameTextbox.Invoke(new Action(() => accNameTextbox.Text = issuer));
                        }
                        else
                        {
                            accNameTextbox.Text = issuer;
                        }

                        // Stop the video source in a task to avoid blocking the UI thread
                        Task.Run(() =>
                        {
                            videoSource.SignalToStop();
                            videoSource.WaitForStop();
                        });
                    }
                }
            }
            catch (Exception ex)
            {
                Debug.WriteLine($"Error in video_NewFrame: {ex.Message}");
            }
        }
        private void btnSelectImage_Click(object sender, EventArgs e)
        {
            using (OpenFileDialog openFileDialog = new OpenFileDialog())
            {
                openFileDialog.Filter = "Image Files|*.jpg;*.jpeg;*.png;*.bmp";
                if (openFileDialog.ShowDialog() == DialogResult.OK)
                {
                    try
                    {
                        Bitmap bitmap = new Bitmap(openFileDialog.FileName);

                        BarcodeReader reader = new BarcodeReader();
                        var result = reader.Decode(bitmap);

                        if (result != null)
                        {
                            string qrCodeText = result.Text;
                            txtQRCodeResult.Text = qrCodeText;

                            if (qrCodeText.StartsWith("otpauth://totp/"))
                            {
                                Uri uri = new Uri(qrCodeText);
                                var queryParams = ParseQueryString(uri.Query);
                                string secret = queryParams["secret"];
                                string issuer = queryParams["issuer"];

                                if (keyTextbox.InvokeRequired)
                                {
                                    keyTextbox.Invoke(new Action(() => keyTextbox.Text = secret));
                                }
                                else
                                {
                                    keyTextbox.Text = secret;
                                }

                                if (accNameTextbox.InvokeRequired)
                                {
                                    accNameTextbox.Invoke(new Action(() => accNameTextbox.Text = issuer));
                                }
                                else
                                {
                                    accNameTextbox.Text = issuer;
                                }
                            }
                            else
                            {
                                MessageBox.Show("QR Code tidak berisi otpauth://totp/.");
                            }
                        }
                        else
                        {
                            MessageBox.Show("QR Code tidak ditemukan dalam gambar.");
                        }
                    }
                    catch (Exception ex)
                    {
                        MessageBox.Show($"Terjadi kesalahan saat memproses gambar: {ex.Message}", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    }
                }
            }
        }

        private NameValueCollection ParseQueryString(string query)
        {
            NameValueCollection queryParams = new NameValueCollection();

            if (!string.IsNullOrEmpty(query))
            {
                query = query.TrimStart('?');
                string[] pairs = query.Split('&');
                foreach (string pair in pairs)
                {
                    string[] keyValue = pair.Split('=');
                    if (keyValue.Length == 2)
                    {
                        string key = Uri.UnescapeDataString(keyValue[0]);
                        string value = Uri.UnescapeDataString(keyValue[1]);
                        queryParams.Add(key, value);
                    }
                }
            }

            return queryParams;
        }


        private void MainForm_FormClosing(object sender, FormClosingEventArgs e)
        {
            if (videoSource != null && videoSource.IsRunning)
            {
                videoSource.SignalToStop();
                videoSource.WaitForStop();
            }
        }

        private void pictureBoxVideo_Click(object sender, EventArgs e)
        {

        }
    }
}
