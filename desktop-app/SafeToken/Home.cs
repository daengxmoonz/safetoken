using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.IO.Ports;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.IO;
using System.Reflection;
using System.Diagnostics;

namespace _2FA_Token_Generator_App
{
    public partial class Home : Form
    {
        private string deviceName;
        private SerialPort serialPort;
        public Point mouseLocation;
        public string DeviceName1
        {
            get { return deviceName; }
            set { deviceName = value; }
        }

        public void SetSerialPort(SerialPort port)
        {
            serialPort = port;
        }

        public Home()
        {
            InitializeComponent();
            this.Text = "2FA Token Generator";
            this.Icon = new Icon("ico_form1.ico"); 

        }
 

        private void Form2_Load(object sender, EventArgs e)
        {
            DeviceName.Text = DeviceName1;
            comLabel.Text = $"Port: {serialPort.PortName}";
            homeButton.Parent = pictureBox1;
            homeButton.BackColor = Color.Transparent;
            AddAccButton.Parent = pictureBox1;
            AddAccButton.BackColor = Color.Transparent; 
            DeleteAccButton.Parent = pictureBox1;   
            DeleteAccButton.BackColor = Color.Transparent;
            exitButton.Parent   = pictureBox1;
            exitButton.BackColor = Color.Transparent;
            settingButton.Parent = pictureBox1; 
            settingButton.BackColor = Color.Transparent;    
            pictureBox2.Parent = pictureBox1;
            pictureBox2.BackColor = Color.Transparent;  
            button1.Parent = pictureBox1;
            button1.BackColor = Color.Transparent;

           RefreshData(serialPort);

        }




        private void RefreshData(SerialPort serialPort)
        {
            try
            {
                if (serialPort.IsOpen)
                {
                    serialPort.WriteLine("show");
                }
                else
                {
                    throw new InvalidOperationException("Serial port is not open.");
                }
                System.Threading.Thread.Sleep(1000);
                string responseData = serialPort.ReadTo("DATA");
                //string responseData = serialPort.ReadExisting();
                //MessageBox.Show(responseData);
                ParseAndLoadData(responseData);
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Error refreshing data: {ex.Message}", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void ParseAndLoadData(string responseData)
        {
            // Bersihkan data sebelum menambahkan yang baru
            dataGridView1.Rows.Clear();
            responseData = responseData.Substring(5);
            // Temukan indeks dari +[END]
            int endIndex = responseData.IndexOf("+[END]");

            // Pisahkan data berdasarkan koma dan batasi hanya sampai +[END]
            string[] accountDataArray = responseData.Substring(0, endIndex).Split(',');

            // Tambahkan data ke DataGridView
            for (int i = 0; i < accountDataArray.Length; i++)
            {
                // Pisahkan AccountName dan SecretKey berdasarkan "/"
                string[] accountInfo = accountDataArray[i].Split('/');

                // Pastikan array memiliki setidaknya dua elemen (AccountName dan SecretKey)
                if (accountInfo.Length >= 2)
                {
                    dataGridView1.Rows.Add(i + 1, accountInfo[0], accountInfo[1]);
                }
            }
            dataGridView1.AutoResizeColumns(DataGridViewAutoSizeColumnsMode.AllCells);
        }




        private void label1_Click(object sender, EventArgs e)
        {

        }

        static void setDoubleBuffer(Control ctl, bool DoubleBuffered)
        {
            try
            {
                typeof(Control).InvokeMember("DoubleBuffered",
                BindingFlags.NonPublic | BindingFlags.Instance | BindingFlags.SetProperty,
                null, ctl, new object[] { DoubleBuffered });
            }
            catch (Exception ex)
            {
                MessageBox.Show(ex.Message);
            }
        }

        private void AddAccButton_Click(object sender, EventArgs e)
        {
            Add form3 = new Add();

            form3.SetSerialPort(serialPort);
            form3.DeviceName3 = this.DeviceName1;
            setDoubleBuffer(form3, true);
            form3.Location = this.Location;
            form3.Show();
            this.Hide();
        }

        private void DeviceName_Click(object sender, EventArgs e)
        {

        }


        private void DeleteAccountButton_Click(object sender, EventArgs e)
        {
            Delete deleteAccountForm = new Delete();

            // Mengatur nilai DeviceName3 di Form3
            deleteAccountForm.DeviceName3 = this.DeviceName1;
            deleteAccountForm.SetSerialPort(serialPort);
            // Menampilkan Form3
            deleteAccountForm.Location = this.Location;
            deleteAccountForm.Show();
            this.Hide();
        }



        private void groupBox1_Enter(object sender, EventArgs e)
        {

        }

        private void dataGridView1_CellContentClick(object sender, DataGridViewCellEventArgs e)
        {

        }

        private void refreshButton_Click(object sender, EventArgs e)
        {
            RefreshData(serialPort);
        }

        private void backupButton_Click(object sender, EventArgs e)
        {
            try
            {
                SaveFileDialog saveFileDialog = new SaveFileDialog();
                saveFileDialog.Filter = "Text Files (*.txt)|*.txt";
                saveFileDialog.Title = "Export Data";
                saveFileDialog.FileName = "BackupKey.txt";

                if (saveFileDialog.ShowDialog() == DialogResult.OK)
                {
                    string filePath = saveFileDialog.FileName;

                    using (StreamWriter writer = new StreamWriter(filePath))
                    {
                        foreach (DataGridViewRow row in dataGridView1.Rows)
                        {
                            // Pastikan bahwa sel tidak null sebelum mengakses nilai
                            if (row.Cells[1].Value != null && row.Cells[2].Value != null)
                            {
                                string accountName = row.Cells[1].Value.ToString();
                                string secretKey = row.Cells[2].Value.ToString();

                                writer.WriteLine($"Account Name: {accountName}");
                                writer.WriteLine($"Secret Key: {secretKey}");
                                writer.WriteLine();
                            }
                        }
                    }

                    MessageBox.Show("Data exported successfully.", "Export Successful", MessageBoxButtons.OK, MessageBoxIcon.Information);
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Error exporting data: {ex.Message}", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void exitButton_Click(object sender, EventArgs e)
        {
            // Menampilkan dialog konfirmasi
            DialogResult result = MessageBox.Show("Apakah Anda yakin ingin keluar?", "Log Out?",
                                                  MessageBoxButtons.YesNo, MessageBoxIcon.Question);

            // Memeriksa hasil dari dialog konfirmasi
            if (result == DialogResult.Yes)
            {
                serialPort.ReadTimeout = 5000; // 5 seconds
                serialPort.Write("logout\n");
                try
                {
                    // Baca respons dari perangkat
                    System.Threading.Thread.Sleep(1000);
                    string response = serialPort.ReadExisting();
                    response = response.Substring(7);
                    if (response.Trim() == "out")
                    {
                        serialPort.Close();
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
            // Jika pengguna memilih 'No', maka tidak melakukan apa-apa
        }

        private void homeButton_Click(object sender, EventArgs e)
        {

        }

        private void label2_Click(object sender, EventArgs e)
        {

        }

        private void button1_Click(object sender, EventArgs e)
        {
            Settings form4 = new Settings();
            form4.SetSerialPort(serialPort);
            form4.DeviceName3 = this.DeviceName1;
            form4.Location = this.Location;
            form4.Show();
            this.Hide();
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

        private void button1_Click_1(object sender, EventArgs e)
        {
            serialPort.ReadTimeout = 5000; // 5 seconds
            try
            {

                serialPort.Write("logout\n");
                // Baca respons dari perangkat
                System.Threading.Thread.Sleep(1000);
                //string response = serialPortForm4.ReadTo("out")
                string response = serialPort.ReadExisting();
                Debug.WriteLine(response);
                response = response.Substring(7);
                //Debug.WriteLine(response);
                if (response.Trim() == "out")
                {
                    Login form1 = new Login();
                    form1.Location = this.Location;
                    form1.Show();
                    this.Hide();
                    serialPort.Close();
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
}
