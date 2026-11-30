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
using static System.Windows.Forms.VisualStyles.VisualStyleElement.Button;
using static System.Windows.Forms.VisualStyles.VisualStyleElement;

namespace _2FA_Token_Generator_App
{
    public partial class Settings : Form
    {
        public Point mouseLocation;
        private string deviceName;
        private SerialPort serialPortForm4;

        public void SetSerialPort(SerialPort port)
        {
            serialPortForm4 = port;
        }

        public string DeviceName3
        {
            get { return deviceName; }
            set { deviceName = value; }
        }
        public Settings()
        {
            InitializeComponent();
            this.Text = "2FA Token Generator";
            this.Icon = new System.Drawing.Icon("ico_form1.ico");
            datetimetextbox.Enabled = false;
            unixtextbox.Enabled = false;
            unixradio.CheckedChanged += new EventHandler(radioButton1_CheckedChanged);
            datetimeradio.CheckedChanged += new EventHandler(datetimeradio_CheckedChanged_1);
        }

        private void Form4_Load(object sender, EventArgs e)
        {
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
        private void settingButton_Click(object sender, EventArgs e)
        {

        }

        private void exitButton_Click(object sender, EventArgs e)
        {
            DialogResult result = MessageBox.Show("Apakah Anda yakin ingin keluar?", "Log Out?",
                                                  MessageBoxButtons.YesNo, MessageBoxIcon.Question);
            if (result == DialogResult.Yes)
            {
                serialPortForm4.ReadTimeout = 5000; // 5 seconds
                
                try
                {
                    // Baca respons dari perangkat
                    serialPortForm4.Write("logout/n");
                    System.Threading.Thread.Sleep(1000);
                    string response = serialPortForm4.ReadExisting();
                    response = response.Substring(7);
                    if (response.Trim() == "out")
                    {
                        serialPortForm4.Close();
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

        private void homeButton_Click(object sender, EventArgs e)
        {
            Home form2 = new Home();
            form2.SetSerialPort(this.serialPortForm4);
            form2.DeviceName1 = this.DeviceName3;
            form2.Location = this.Location;
            form2.Show();
            this.Hide();
        }

        private void AddAccButton_Click(object sender, EventArgs e)
        {
            Add form3 = new Add();
            form3.SetSerialPort(this.serialPortForm4);
            form3.DeviceName3 = this.DeviceName3;
            form3.Location = this.Location;
            form3.Show();
            this.Hide();
        }

        private void DeleteAccButton_Click(object sender, EventArgs e)
        {
            Delete deleteAccountForm = new Delete();
            deleteAccountForm.SetSerialPort(this.serialPortForm4);
            deleteAccountForm.DeviceName3 = this.DeviceName3;
            deleteAccountForm.Location = this.Location;
            deleteAccountForm.Show();
            this.Hide();
        }

        private void textBox1_TextChanged(object sender, EventArgs e)
        {

        }

        private void accountNameLabel_Click(object sender, EventArgs e)
        {

        }

        private void button2_Click(object sender, EventArgs e)
        {
            serialPortForm4.ReadTimeout = 5000; // 5 seconds
            try
            {
                serialPortForm4.Write("logout\n");
                // Baca respons dari perangkat
                System.Threading.Thread.Sleep(1000);
                //string response = serialPortForm4.ReadTo("out")
                string response = serialPortForm4.ReadExisting();
                Debug.WriteLine(response);
                response = response.Substring(7);
                //Debug.WriteLine(response);
                if (response.Trim() == "out")
                {
                    Login form1 = new Login();
                    form1.Location = this.Location;
                    form1.Show();
                    this.Hide();
                    serialPortForm4.Close();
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

        private void AddAccountButton_Click(object sender, EventArgs e)
        {
            // Mendapatkan teks dari accNameTextbox dan keyTextbox
            string unixtime = unixtextbox.Text;
            string datetime = datetimetextbox.Text;

            if (unixradio.Checked)
            {
                if (!string.IsNullOrEmpty(unixtime))
                {
                    string combinedText = $"time-t {unixtime}";
                    Debug.WriteLine(combinedText);
                    if (serialPortForm4 != null && serialPortForm4.IsOpen)
                    {
                        serialPortForm4.WriteLine(combinedText);
                    }
                    unixtextbox.Clear();
                    datetimetextbox.Clear();
                    System.Threading.Thread.Sleep(1000);
                    string response = serialPortForm4.ReadExisting();
                    MessageBox.Show(response);
                    MessageBox.Show("The time the device was successfully changed", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
                    Login form1 = new Login();
                    form1.Location = this.Location;
                    form1.Show();
                    this.Hide();
                    serialPortForm4.Close();

                }
            } else if (datetimeradio.Checked)
            {
                if (!string.IsNullOrEmpty(datetime))
                {
                    string combinedText = $"time-d {datetime}";
                    Debug.WriteLine(combinedText);
                    if (serialPortForm4 != null && serialPortForm4.IsOpen)
                    {
                        serialPortForm4.WriteLine(combinedText);
                    }
                    unixtextbox.Clear();
                    datetimetextbox.Clear();
                    System.Threading.Thread.Sleep(1000);
                    string response = serialPortForm4.ReadExisting();
                    MessageBox.Show(response);
                    MessageBox.Show("The time the device was successfully changed", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
                    Login form1 = new Login();
                    form1.Location = this.Location;
                    form1.Show();
                    this.Hide();
                    serialPortForm4.Close();

                }
                else
                {
                    MessageBox.Show("Please fill in the time column", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
                }
            } else
            {
                MessageBox.Show("Please choose Unix or Datetime option.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void radioButton1_CheckedChanged(object sender, EventArgs e)
        {
            if (unixradio.Checked)
            {
                unixtextbox.Enabled = true;
            }
            else
            {
                unixtextbox.Enabled = false;
            }
        }

        private void label5_Click(object sender, EventArgs e)
        {

        }


        private void datetimeradio_CheckedChanged_1(object sender, EventArgs e)
        {
            if (datetimeradio.Checked)
            {
                datetimetextbox.Enabled = true;
            }
            else
            {
                datetimetextbox.Enabled = false;
            }
        }

        private void changePINbutton_Click(object sender, EventArgs e)
        {
            string oldpin = oldpintextbox.Text;
            string newpin = newpintextbox.Text;
            string confirmpin = newconfirmpintextbox.Text;
            if (!string.IsNullOrEmpty(oldpin) && !string.IsNullOrEmpty(newpin) && !string.IsNullOrEmpty(confirmpin))
            {
                string combinedText = $"newPIN {newpin}";
                Debug.WriteLine(combinedText);
                if (serialPortForm4 != null && serialPortForm4.IsOpen)
                {
                    serialPortForm4.WriteLine(combinedText);
                }
                oldpintextbox.Clear();
                newpintextbox.Clear();
                newconfirmpintextbox.Clear();

                System.Threading.Thread.Sleep(1000);
                string response = serialPortForm4.ReadExisting();
                MessageBox.Show(response);
                MessageBox.Show("PIN was successfully changed", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
                serialPortForm4.ReadTimeout = 5000; // 5 seconds
                Login form1 = new Login();
                form1.Location = this.Location;
                form1.Show();
                this.Hide();
                serialPortForm4.Close();

            }
        }
    }
}
