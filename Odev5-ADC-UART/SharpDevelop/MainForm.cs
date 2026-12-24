using System;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Text;
using System.Windows.Forms;

namespace deneme2
{
    // Form sinifinin adi Designer dosyasinda da SerialPort'tur.
    public partial class SerialPort : Form
    {
        // 1) Tamamlanmamis seri mesaji saklar. UI is parcaciginda kullanilir.
        private readonly StringBuilder gelenTampon = new StringBuilder();
        private bool bozukSatir = false;
        private volatile int baglantiNo = 0;
        private volatile bool kapaniyor = false;

        public SerialPort()
        {
            InitializeComponent();

            // 2) Kutularin ve seri portun baslangic ayarlari.
            label2.Text = "LCD Saati";
            veritextbox.ReadOnly = true;
            saatbox.ReadOnly = true;
            adctextbox.ReadOnly = true;
            veritextbox.Clear();
            saatbox.Text = "--:--:--";
            adctextbox.Text = "----";
            serialPort1.NewLine = "\n";
            serialPort1.Encoding = Encoding.ASCII;
            serialPort1.WriteTimeout = 300;
        }

        void SerialPortLoad(object sender, EventArgs e)
        {
            portkapatbutton.Enabled = false;
        }

        void Button_port_acClick(object sender, EventArgs e)
        {
            int baud;
            if (!Int32.TryParse(baudratetextbox.Text.Trim(), out baud) || baud != 9600)
            {
                MessageBox.Show("Tiva kodu icin baudrate 9600 olmali.");
                return;
            }
            try
            {
                if (serialPort1.IsOpen) return;
                baglantiNo++;
                gelenTampon.Clear();
                bozukSatir = false;
                serialPort1.PortName = comnotextbox.Text.Trim().ToUpperInvariant();
                serialPort1.BaudRate = baud;
                serialPort1.DataBits = 8;
                serialPort1.Parity = System.IO.Ports.Parity.None;
                serialPort1.StopBits = System.IO.Ports.StopBits.One;
                serialPort1.Handshake = System.IO.Ports.Handshake.None;
                serialPort1.Open();

                portkapatbutton.Enabled = true;
                button_port_ac.Enabled = false;
                comnotextbox.Enabled = false;
                baudratetextbox.Enabled = false;
                Text = "SerialPortProgram - Bagli";

                // Baglaninca mevcut saat/ADC/metin durumunu bir kez iste.
                // Sonra Tiva kendiliginden gondermeye devam eder.
                serialPort1.Write("\n?ALL\n");
            }
            catch (Exception hata)
            {
                PortuKapat();
                MessageBox.Show("Port acilamadi: " + hata.Message);
            }
        }

        void PortkapatbuttonClick(object sender, EventArgs e)
        {
            PortuKapat();
        }

        private void PortuKapat()
        {
            baglantiNo++;
            try { if (serialPort1.IsOpen) serialPort1.Close(); }
            catch (IOException) { }
            catch (InvalidOperationException) { }
            gelenTampon.Clear();
            bozukSatir = false;
            portkapatbutton.Enabled = false;
            button_port_ac.Enabled = true;
            comnotextbox.Enabled = true;
            baudratetextbox.Enabled = true;
            veritextbox.Clear();
            saatbox.Text = "--:--:--";
            adctextbox.Text = "----";
            Text = "SerialPortProgram - Bagli degil";
        }

        // 3) DataReceived arka plan thread'inde calisir.
        // Gelen parca okunur, form BeginInvoke ile guncellenir.
        void SerialPort1DataReceived(object sender, System.IO.Ports.SerialDataReceivedEventArgs e)
        {
            int buBaglanti = baglantiNo;
            try
            {
                string parca = serialPort1.ReadExisting();
                if (kapaniyor || IsDisposed || !IsHandleCreated) return;
                BeginInvoke((MethodInvoker)delegate
                {
                    if (!kapaniyor && buBaglanti == baglantiNo)
                        GelenVeriyiIsle(parca);
                });
            }
            catch (IOException) { }
            catch (InvalidOperationException) { }
        }

        // 4) Veri karakter karakter birikir; LF gelince bir mesaj tamamlanir.
        // Ornek tek okuma: "#18:42:05\n@2048\n".
        // Ornek parcali okuma: "#18:42:" + "05\n@20" + "48\n".
        private void GelenVeriyiIsle(string parca)
        {
            foreach (char karakter in parca)
            {
                if (karakter == '\n')
                {
                    if (!bozukSatir) SatiriGoster(gelenTampon.ToString());
                    gelenTampon.Clear();
                    bozukSatir = false;
                }
                else if (karakter == '\r') { }
                else if (karakter < 32 || karakter > 126 || gelenTampon.Length >= 96)
                {
                    bozukSatir = true;
                }
                else if (!bozukSatir)
                {
                    gelenTampon.Append(karakter);
                }
            }
        }

        // 5) # -> saatbox, @ -> adctextbox. LCD'deki metin Veriler alaninda gosterilir.
        private void SatiriGoster(string satir)
        {
            if (satir.Length == 0) return;
            // Metin mesaji $ ile baslar, isaret kutuya yazilmaz.
            if (satir.StartsWith("$"))
    			veritextbox.Text = satir.Substring(1);
				else if (!satir.StartsWith("#") &&
         				!satir.StartsWith("@") &&
         				!satir.StartsWith("!"))
    						veritextbox.Text = satir;
            if (satir.Length == 9 && satir[0] == '#')
            {
                string saatMetni = satir.Substring(1);
                DateTime kontrolSaati;
                if (saatMetni == "--:--:--" ||
                    DateTime.TryParseExact(saatMetni, "HH:mm:ss",
                        CultureInfo.InvariantCulture, DateTimeStyles.None, out kontrolSaati))
                {
                    saatbox.Text = saatMetni;
                }
            }
            else if (satir.Length == 5 && satir[0] == '@')
            {
                string adcMetni = satir.Substring(1);
                int adc;
                if (Int32.TryParse(adcMetni, NumberStyles.None,
                    CultureInfo.InvariantCulture, out adc) && adc <= 4095)
                {
                    // Metin oldugu gibi yazilir, 0007 degerinin sifirlari kaybolmaz.
                    adctextbox.Text = adcMetni;
                }
            }
            else if (satir.StartsWith("!"))
            {
                Text = "SerialPortProgram - Tiva: " + satir.Substring(1);
            }
        }

        // 6) Metni sonuna LF ekleyerek gonderir.
        void GidenveributtonClick(object sender, EventArgs e)
        {
            Gonder(gidenveribox.Text + "\n");
        }

        // 7) Bilgisayarin o anki saatini gonderir.
        void Button2Click(object sender, EventArgs e)
        {
            string saat = DateTime.Now.ToString("HH:mm:ss", CultureInfo.InvariantCulture);
            Gonder("#" + saat + "\n");
        }

        private void Gonder(string mesaj)
        {
            if (!serialPort1.IsOpen)
            {
                MessageBox.Show("Once PORT AC butonuna basin.");
                return;
            }
            try { serialPort1.Write(mesaj); }
            catch (Exception hata)
            {
                PortuKapat();
                MessageBox.Show("Gonderim hatasi: " + hata.Message);
            }
        }

        protected override void OnFormClosing(FormClosingEventArgs e)
        {
            base.OnFormClosing(e);
            if (e.Cancel) return;
            kapaniyor = true;
            serialPort1.DataReceived -= SerialPort1DataReceived;
            PortuKapat();
        }
    }
}
