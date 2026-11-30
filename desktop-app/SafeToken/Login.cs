using System;
using System.Diagnostics;
using System.Drawing;
using System.IO.Ports;
using System.Linq;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace _2FA_Token_Generator_App
{
    public partial class Login : Form
    {
        private SerialPort serialPort;
        private string selectedPort;
        private string authenticationResult = "";
        private string deviceName = "";
        public Point mouseLocation;
        private System.Windows.Forms.Timer portCheckTimer;


        public Login()
        {
            InitializeComponent();
            InitializePortCheckTimer();

            textBox_PIN.TextChanged += textBox_PIN_TextChanged;
            this.Text = "2FA Token Generator";
            this.Icon = new System.Drawing.Icon("ico_form1.ico");

            PopulateAvailablePorts();

            serialPort = new SerialPort();
            serialPort.BaudRate = 9600;
            if (portComboBox.SelectedItem != null)
            {
                selectedPort = portComboBox.SelectedItem.ToString();
                serialPort.PortName = selectedPort;
            }
        }


        private void InitializePortCheckTimer()
        {
            portCheckTimer = new System.Windows.Forms.Timer();
            portCheckTimer.Interval = 5000; // 5 seconds
            portCheckTimer.Tick += new EventHandler(PortCheckTimer_Tick);
            portCheckTimer.Start();
        }

        private void PortCheckTimer_Tick(object sender, EventArgs e)
        {
            UpdateAvailablePorts();
        }

        private void UpdateAvailablePorts()
        {
            string[] currentPorts = SerialPort.GetPortNames();
            if (currentPorts.Length != portComboBox.Items.Count)
            {
                // If the number of ports has changed, update the ComboBox
                PopulateAvailablePorts();
            }
            else
            {
                // Check for specific changes in the list
                foreach (string port in currentPorts)
                {
                    if (!portComboBox.Items.Contains(port))
                    {
                        // If a new port is detected, update the ComboBox
                        PopulateAvailablePorts();
                        break;
                    }
                }
            }
        }
        private void PopulateAvailablePorts()
        {
            string[] ports = SerialPort.GetPortNames();
            portComboBox.Items.Clear();
            portComboBox.Items.AddRange(ports);
        }

        private void Add_FormClosing(object sender, FormClosingEventArgs e)
        {
            if (portCheckTimer != null)
            {
                portCheckTimer.Stop();
                portCheckTimer.Dispose();
            }
        }


 

        private void button2_Click(object sender, EventArgs e)
        {
            Application.Exit();
        }


        private void textBox_PIN_TextChanged(object sender, EventArgs e)
        {

             textBox_PIN.UseSystemPasswordChar = true; // Menampilkan sebagai password char
                                                          // Ambil teks dari textBox_PIN
            string text = textBox_PIN.Text;

            // Hapus karakter non-digit
            string filteredText = new string(text.Where(char.IsDigit).ToArray());

            // Validasi panjang dan set teks yang difilter kembali
            if (filteredText.Length > 4)
            {
                filteredText = filteredText.Substring(0, 4); // Ambil hanya 4 digit pertama
            }

            // Set teks yang difilter kembali ke textBox_PIN
            textBox_PIN.Text = filteredText;

            // Pindahkan kursor ke akhir teks
            textBox_PIN.SelectionStart = textBox_PIN.Text.Length;

        }

        private void Form1_Load(object sender, EventArgs e)
        {
            label1.Parent = pictureBox1;
            label1.BackColor = Color.Transparent;
            label5.Parent = pictureBox1;
            label5.BackColor = Color.Transparent;
            label6.Parent = pictureBox1;
            label6.BackColor = Color.Transparent;

        }

        private void pictureBox1_Click(object sender, EventArgs e)
        {
            this.pictureBox1.BackColor = Color.Transparent;
        }

        private void Connect_Click(object sender, EventArgs e)
        {
                
            try
            {
                if (portComboBox.SelectedItem == null)
                {
                    MessageBox.Show("Please select a port before connecting.", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    return;
                }

                selectedPort = portComboBox.SelectedItem.ToString();
                Debug.Write("Port yang dipilih:");
                Debug.WriteLine(selectedPort);
                if (!serialPort.IsOpen)
                {
                    serialPort.PortName = selectedPort;
                    
                    serialPort.Open();
                }

                // Set a timeout for reading responses


                try
                {
                    serialPort.Write("login\n");
                    string response = serialPort.ReadTo(".");
                    //MessageBox.Show(response);
                    if (response.Trim().ToLower() == "login\nsuccess")
                    {
                        //MessageBox.Show($"Connected! to {selectedPort}  ", "Notification", MessageBoxButtons.OK, MessageBoxIcon.Information);
                        
                        label2.Text = "Success Connected!";
                        label2.ForeColor = System.Drawing.Color.Green; 



                    }
                    else if(response.Trim().ToLower() == "registerPIN")
                    {
                        MessageBox.Show("Please Register your PIN in Token Generator", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
            catch (Exception ex)
            {
                MessageBox.Show($"Error connecting: {ex.Message}", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }


        private void ParseAuthenticationResponse(string response)
        {
            response = response.Substring(5);
            if (response.StartsWith("authenticated"))
            {
                int index = response.IndexOf('/');
                if (index != -1 && index + 1 < response.Length)
                {
                    deviceName = response.Substring(index + 1);
                    authenticationResult = "authenticated";
                }
                else
                {
                    authenticationResult = "Invalid response format";
                }
            }
            else if(response.StartsWith("PasswordWrong"))
            {
                authenticationResult = "Wrong PIN. Try Again";
            }
            else if (response.StartsWith("Blocked"))
            {
                authenticationResult = "You Blocked!";
            }

            if (authenticationResult == "authenticated")
            {
                MessageBox.Show($"Authentication successful for device: {deviceName}", "Notification", MessageBoxButtons.OK, MessageBoxIcon.Information);

                Home form2 = new Home();
                form2.DeviceName1 = deviceName;
                form2.SetSerialPort(serialPort);
                form2.Location = this.Location;
                form2.Show();
                this.Hide();
            }
            else
            {
                MessageBox.Show($"Authentication failed. {authenticationResult}", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        private void loginButton_Click(object sender, EventArgs e)
        {
            try {             

                string pin = textBox_PIN.Text;

                if (pin.Length != 4 || !pin.All(char.IsDigit))
                {
                    MessageBox.Show("PIN must be exactly 4 digits.", "Invalid PIN", MessageBoxButtons.OK, MessageBoxIcon.Warning);
                    return;
                }

                if (!serialPort.IsOpen)
                {
                    serialPort.PortName = selectedPort;
                    serialPort.Open();
                }
                Debug.Write("Input PIN:");
                Debug.WriteLine(pin);
                serialPort.Write(pin + "\n");
                

                string response = serialPort.ReadTo(".");
                //MessageBox.Show(response);
                ParseAuthenticationResponse(response);

            }
            catch (Exception ex)
            {
                MessageBox.Show($"Error connecting: {ex.Message}", "Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }


        private void checkBox1_CheckedChanged(object sender, EventArgs e)
        {
            textBox_PIN.UseSystemPasswordChar = !checkBox1.Checked; // Menampilkan password char jika checkbox tidak dicentang
        }

        private void label1_Click(object sender, EventArgs e)
        {

        }

        private void label2_Click(object sender, EventArgs e)
        {

        }


        private void label3_Click(object sender, EventArgs e)
        {

        }

        private void label4_Click(object sender, EventArgs e)
        {

        }

        private void portComboBox_SelectedIndexChanged(object sender, EventArgs e)
        {

        }

        private void mouse_Move(object sender, MouseEventArgs e)
        {
            if(e.Button == MouseButtons.Left)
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

        private void textBox_PIN_TextChanged_1(object sender, EventArgs e)
        {
            // Ambil teks dari textBox_PIN
            string text = textBox_PIN.Text;

            // Hapus karakter non-digit
            string filteredText = new string(text.Where(char.IsDigit).ToArray());

            // Validasi panjang
            if (filteredText.Length > 4)
            {
                filteredText = filteredText.Substring(0, 4); // Ambil hanya 4 digit pertama
            }

            // Set teks yang difilter kembali ke textBox_PIN
            textBox_PIN.Text = filteredText;

            // Pindahkan kursor ke akhir teks
            textBox_PIN.SelectionStart = textBox_PIN.Text.Length;

            // Hapus teks yang tidak valid
            if (filteredText.Length == 0 || filteredText.Length > 4)
            {
                MessageBox.Show("PIN must be between 1 and 4 digits.", "Invalid Input", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            }
        }


    }
}
