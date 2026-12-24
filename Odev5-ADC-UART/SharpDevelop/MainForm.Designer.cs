/*
 * Created by SharpDevelop.
 * User: merty
 * Date: 12/11/2026
 * Time: 19:14
 * 
 * To change this template use Tools | Options | Coding | Edit Standard Headers.
 */
namespace deneme2
{
	partial class SerialPort
	{
		/// <summary>
		/// Designer variable used to keep track of non-visual components.
		/// </summary>
		private System.ComponentModel.IContainer components = null;
		
		/// <summary>
		/// Disposes resources used by the form.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing) {
				if (components != null) {
					components.Dispose();
				}
			}
			base.Dispose(disposing);
		}
		
		/// <summary>
		/// This method is required for Windows Forms designer support.
		/// Do not change the method contents inside the source code editor. The Forms designer might
		/// not be able to load this method if it was changed manually.
		/// </summary>
		private void InitializeComponent()
		{
			this.components = new System.ComponentModel.Container();
			this.comnolabel = new System.Windows.Forms.Label();
			this.comnotextbox = new System.Windows.Forms.TextBox();
			this.button_port_ac = new System.Windows.Forms.Button();
			this.Baudratelabel = new System.Windows.Forms.Label();
			this.baudratetextbox = new System.Windows.Forms.TextBox();
			this.portkapatbutton = new System.Windows.Forms.Button();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.veritextbox = new System.Windows.Forms.TextBox();
			this.verilabel = new System.Windows.Forms.Label();
			this.gidenveribox = new System.Windows.Forms.TextBox();
			this.gidenveributton = new System.Windows.Forms.Button();
			this.label1 = new System.Windows.Forms.Label();
			this.label2 = new System.Windows.Forms.Label();
			this.button1 = new System.Windows.Forms.Button();
			this.button2 = new System.Windows.Forms.Button();
			this.adctextbox = new System.Windows.Forms.TextBox();
			this.adclabel = new System.Windows.Forms.Label();
			this.saatbox = new System.Windows.Forms.TextBox();
			this.SuspendLayout();
			// 
			// comnolabel
			// 
			this.comnolabel.Location = new System.Drawing.Point(59, 39);
			this.comnolabel.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
			this.comnolabel.Name = "comnolabel";
			this.comnolabel.Size = new System.Drawing.Size(67, 15);
			this.comnolabel.TabIndex = 0;
			this.comnolabel.Text = "COM NO";
			// 
			// comnotextbox
			// 
			this.comnotextbox.Location = new System.Drawing.Point(118, 37);
			this.comnotextbox.Margin = new System.Windows.Forms.Padding(2);
			this.comnotextbox.Name = "comnotextbox";
			this.comnotextbox.Size = new System.Drawing.Size(68, 20);
			this.comnotextbox.TabIndex = 1;
			this.comnotextbox.Text = "COM3";
			// 
			// button_port_ac
			// 
			this.button_port_ac.Location = new System.Drawing.Point(205, 34);
			this.button_port_ac.Margin = new System.Windows.Forms.Padding(2);
			this.button_port_ac.Name = "button_port_ac";
			this.button_port_ac.Size = new System.Drawing.Size(79, 23);
			this.button_port_ac.TabIndex = 2;
			this.button_port_ac.Text = "PORT AÇ";
			this.button_port_ac.UseVisualStyleBackColor = true;
			this.button_port_ac.Click += new System.EventHandler(this.Button_port_acClick);
			// 
			// Baudratelabel
			// 
			this.Baudratelabel.Location = new System.Drawing.Point(59, 78);
			this.Baudratelabel.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
			this.Baudratelabel.Name = "Baudratelabel";
			this.Baudratelabel.Size = new System.Drawing.Size(67, 15);
			this.Baudratelabel.TabIndex = 3;
			this.Baudratelabel.Text = "Baudrate";
			// 
			// baudratetextbox
			// 
			this.baudratetextbox.Location = new System.Drawing.Point(118, 75);
			this.baudratetextbox.Margin = new System.Windows.Forms.Padding(2);
			this.baudratetextbox.Name = "baudratetextbox";
			this.baudratetextbox.Size = new System.Drawing.Size(68, 20);
			this.baudratetextbox.TabIndex = 4;
			this.baudratetextbox.Text = "9600";
			// 
			// portkapatbutton
			// 
			this.portkapatbutton.Location = new System.Drawing.Point(205, 75);
			this.portkapatbutton.Margin = new System.Windows.Forms.Padding(2);
			this.portkapatbutton.Name = "portkapatbutton";
			this.portkapatbutton.Size = new System.Drawing.Size(79, 52);
			this.portkapatbutton.TabIndex = 5;
			this.portkapatbutton.Text = "PORT KAPAT";
			this.portkapatbutton.UseVisualStyleBackColor = true;
			this.portkapatbutton.Click += new System.EventHandler(this.PortkapatbuttonClick);
			// 
			// serialPort1
			// 
			this.serialPort1.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(this.SerialPort1DataReceived);
			// 
			// veritextbox
			// 
			this.veritextbox.Location = new System.Drawing.Point(118, 182);
			this.veritextbox.Margin = new System.Windows.Forms.Padding(2);
			this.veritextbox.Name = "veritextbox";
			this.veritextbox.Size = new System.Drawing.Size(372, 20);
			this.veritextbox.TabIndex = 6;
			// 
			// verilabel
			// 
			this.verilabel.Location = new System.Drawing.Point(59, 184);
			this.verilabel.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
			this.verilabel.Name = "verilabel";
			this.verilabel.Size = new System.Drawing.Size(55, 15);
			this.verilabel.TabIndex = 7;
			this.verilabel.Text = "Veriler";
			// 
			// gidenveribox
			// 
			this.gidenveribox.Location = new System.Drawing.Point(118, 242);
			this.gidenveribox.Margin = new System.Windows.Forms.Padding(2);
			this.gidenveribox.Name = "gidenveribox";
			this.gidenveribox.Size = new System.Drawing.Size(372, 20);
			this.gidenveribox.TabIndex = 8;
			// 
			// gidenveributton
			// 
			this.gidenveributton.Location = new System.Drawing.Point(118, 270);
			this.gidenveributton.Margin = new System.Windows.Forms.Padding(2);
			this.gidenveributton.Name = "gidenveributton";
			this.gidenveributton.Size = new System.Drawing.Size(199, 30);
			this.gidenveributton.TabIndex = 9;
			this.gidenveributton.Text = "veriyi gönder";
			this.gidenveributton.UseVisualStyleBackColor = true;
			this.gidenveributton.Click += new System.EventHandler(this.GidenveributtonClick);
			// 
			// label1
			// 
			this.label1.Location = new System.Drawing.Point(8, 244);
			this.label1.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(106, 15);
			this.label1.TabIndex = 10;
			this.label1.Text = "Gönderilecek veriler";
			// 
			// label2
			// 
			this.label2.Location = new System.Drawing.Point(29, 322);
			this.label2.Margin = new System.Windows.Forms.Padding(2, 0, 2, 0);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(85, 15);
			this.label2.TabIndex = 11;
			this.label2.Text = "Windows Saat";
			// 
			// button1
			// 
			this.button1.Location = new System.Drawing.Point(157, 329);
			this.button1.Margin = new System.Windows.Forms.Padding(2);
			this.button1.Name = "button1";
			this.button1.Size = new System.Drawing.Size(5, 5);
			this.button1.TabIndex = 12;
			this.button1.Text = "button1";
			this.button1.UseVisualStyleBackColor = true;
			// 
			// button2
			// 
			this.button2.Location = new System.Drawing.Point(224, 319);
			this.button2.Margin = new System.Windows.Forms.Padding(2);
			this.button2.Name = "button2";
			this.button2.Size = new System.Drawing.Size(121, 47);
			this.button2.TabIndex = 13;
			this.button2.Text = "Saati gönder";
			this.button2.UseVisualStyleBackColor = true;
			this.button2.Click += new System.EventHandler(this.Button2Click);
			// 
			// adctextbox
			// 
			this.adctextbox.Location = new System.Drawing.Point(118, 400);
			this.adctextbox.Name = "adctextbox";
			this.adctextbox.Size = new System.Drawing.Size(100, 20);
			this.adctextbox.TabIndex = 14;
			// 
			// adclabel
			// 
			this.adclabel.Location = new System.Drawing.Point(40, 403);
			this.adclabel.Name = "adclabel";
			this.adclabel.Size = new System.Drawing.Size(60, 23);
			this.adclabel.TabIndex = 15;
			this.adclabel.Text = "ADC";
			// 
			// saatbox
			// 
			this.saatbox.Location = new System.Drawing.Point(119, 319);
			this.saatbox.Name = "saatbox";
			this.saatbox.Size = new System.Drawing.Size(100, 20);
			this.saatbox.TabIndex = 16;
			// 
			// SerialPort
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(545, 462);
			this.Controls.Add(this.saatbox);
			this.Controls.Add(this.adclabel);
			this.Controls.Add(this.adctextbox);
			this.Controls.Add(this.button2);
			this.Controls.Add(this.button1);
			this.Controls.Add(this.label2);
			this.Controls.Add(this.label1);
			this.Controls.Add(this.gidenveributton);
			this.Controls.Add(this.gidenveribox);
			this.Controls.Add(this.verilabel);
			this.Controls.Add(this.veritextbox);
			this.Controls.Add(this.portkapatbutton);
			this.Controls.Add(this.baudratetextbox);
			this.Controls.Add(this.Baudratelabel);
			this.Controls.Add(this.button_port_ac);
			this.Controls.Add(this.comnotextbox);
			this.Controls.Add(this.comnolabel);
			this.Margin = new System.Windows.Forms.Padding(2);
			this.Name = "SerialPort";
			this.Text = "SerialPortProgram";
			this.Load += new System.EventHandler(this.SerialPortLoad);
			this.ResumeLayout(false);
			this.PerformLayout();
		}
		private System.Windows.Forms.TextBox saatbox;
		private System.Windows.Forms.Label adclabel;
		private System.Windows.Forms.TextBox adctextbox;
		private System.Windows.Forms.Button button2;
		private System.Windows.Forms.Button button1;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.Button gidenveributton;
		private System.Windows.Forms.TextBox gidenveribox;
		private System.Windows.Forms.Label verilabel;
		private System.Windows.Forms.TextBox veritextbox;
		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.Button portkapatbutton;
		private System.Windows.Forms.TextBox baudratetextbox;
		private System.Windows.Forms.Label Baudratelabel;
		private System.Windows.Forms.Button button_port_ac;
		private System.Windows.Forms.TextBox comnotextbox;
		private System.Windows.Forms.Label comnolabel;
	}
}
