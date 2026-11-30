using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Diagnostics;
using System.Drawing;
using System.IO.Ports;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace _2FA_Token_Generator_App
{
    public partial class Delete : Form
    {
        private string deviceName;
        public Point mouseLocation;
        private SerialPort serialPortFormDelete;
        public string DeviceName3
        {
            get { return deviceName; }
            set { deviceName = value; }
        }
        public void SetSerialPort(SerialPort port)
        {
            serialPortFormDelete = port;
        }
        public Delete()
        {
            InitializeComponent();
            this.Text = "2FA Token Generator";
            this.Icon = new System.Drawing.Icon("ico_form1.ico");
        }
  
        private void DeleteAccountForm_Load(object sender, EventArgs e)
        {
            DeviceName.Text = DeviceName3;
            comLabel.Text = $"Port: {serialPortFormDelete.PortName}";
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
            button2.Parent = pictureBox1;
            button2.BackColor = Color.Transparent;
            RefreshData();
        }
       
        private void refreshButton_Click(object sender, EventArgs e)
        {
            RefreshData();
        }

        private void RefreshData()
        {
            try
            {
                if (serialPortFormDelete.IsOpen)
                {
                    serialPortFormDelete.WriteLine("show");
                }
                else
                {
                    throw new InvalidOperationException("Serial port is not open.");
                }
                System.Threading.Thread.Sleep(1000);
                string responseData = serialPortFormDelete.ReadTo("DATA");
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

        private void ParseAndLoadData1(string responseData)
        {
            // Bersihkan data sebelum menambahkan yang baru
            dataGridView1.Rows.Clear();
            responseData = responseData.Substring(12);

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


        private void dataGridView1_CellContentClick(object sender, DataGridViewCellEventArgs e)
        {

        }

        private void homeButton_Click(object sender, EventArgs e)
        {
            Home form2 = new Home();
            form2.DeviceName1 = this.DeviceName3;
            form2.SetSerialPort(serialPortFormDelete);
            form2.Location = this.Location;
            form2.Show();
            this.Hide();
        }

        private void AddAccButton_Click(object sender, EventArgs e)
        {
            Add form3 = new Add();
            form3.DeviceName3 = this.DeviceName3;
            form3.SetSerialPort(serialPortFormDelete);
            form3.Location = this.Location;
            form3.Show();
            this.Hide();
        }

        private void exitButton_Click(object sender, EventArgs e)
        {
            // Menampilkan dialog konfirmasi
            DialogResult result = MessageBox.Show("Apakah Anda yakin ingin keluar?", "Log Out?",
                                                  MessageBoxButtons.YesNo, MessageBoxIcon.Question);

            // Memeriksa hasil dari dialog konfirmasi
            if (result == DialogResult.Yes)
            {
                serialPortFormDelete.ReadTimeout = 5000; // 5 seconds
                serialPortFormDelete.Write("logout/n");
                try
                {
                    // Baca respons dari perangkat
                    System.Threading.Thread.Sleep(1000);
                    string response = serialPortFormDelete.ReadExisting();
                    response = response.Substring(7);
                    if (response.Trim() == "out")
                    {
                        serialPortFormDelete.Close();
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

        private void DeleteAccButton_Click(object sender, EventArgs e)
        {
            RefreshData();
        }

        private void settingButton_Click(object sender, EventArgs e)
        {
            Settings form4 = new Settings();
            form4.SetSerialPort(serialPortFormDelete);
            form4.DeviceName3 = this.DeviceName3;
            form4.Location = this.Location;
            form4.Show();
            this.Hide();
        }

        private void deleteButton_Click(object sender, EventArgs e)
        {
            String selectedDelete = deleteBox.Text;
            if (!string.IsNullOrEmpty(selectedDelete))
            {
                // Menggabungkan teks dari kedua kolom menjadi satu string
                string dataSent = $"rem {selectedDelete}";
                Debug.WriteLine(dataSent);

                // Mengirimkan string ke serial port jika serial port sudah diinisialisasi
                if (serialPortFormDelete != null && serialPortFormDelete.IsOpen)
                {
                    serialPortFormDelete.WriteLine(dataSent);
                }

                // Membersihkan teks di kedua kolom setelah pengiriman
                deleteBox.Clear();
                System.Threading.Thread.Sleep(1000);
                string response = serialPortFormDelete.ReadExisting();
                MessageBox.Show(response);
                MessageBox.Show("Account deleted successfully", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
                if (serialPortFormDelete.IsOpen)
                {
                    serialPortFormDelete.WriteLine("show");
                }
                else
                {
                    throw new InvalidOperationException("Serial port is not open.");
                }
                System.Threading.Thread.Sleep(1000);
                string response1 = serialPortFormDelete.ReadExisting();
                Debug.WriteLine($"{response1}");
                ParseAndLoadData1(response1);
            }
            else
            {
                // Menampilkan pesan kesalahan jika salah satu kolom kosong
                MessageBox.Show("Please fill in Delete Box.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
            RefreshData();
        }

        private void button2_Click(object sender, EventArgs e)
        {
            serialPortFormDelete.ReadTimeout = 5000; // 5 seconds
            try
            {
                // Baca respons dari perangkat
                serialPortFormDelete.Write("logout\n");
                System.Threading.Thread.Sleep(1000);
                string response = serialPortFormDelete.ReadExisting();
                response = response.Substring(7);
                if (response.Trim() == "out")
                {
                    Login form1 = new Login();
                    form1.Location = this.Location;
                    form1.Show();
                    this.Hide();
                    serialPortFormDelete.Close();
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

        private void pictureBox1_Click(object sender, EventArgs e)
        {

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

        private void deleteBox_TextChanged(object sender, EventArgs e)
        {
          
        }
    }
}
