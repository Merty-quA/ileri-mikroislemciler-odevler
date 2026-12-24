/*
 * Created by SharpDevelop.
 * User: merty
 * Date: 26.11.2026
 * Time: 18:22
 * 
 * To change this template use Tools | Options | Coding | Edit Standard Headers.
 */
namespace uart
{
	partial class MainForm
	{
		/// <summary>
		/// Designer variable used to keep track of non-visual components.
		/// </summary>
		private System.ComponentModel.IContainer components = null;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.TextBox textBoxcomno;
		private System.Windows.Forms.Button btnPOrtac;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.TextBox textBoxbaudrate;
		private System.IO.Ports.SerialPort serialPort1;
		private System.Windows.Forms.Button BTNPORTKAPAT;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.TextBox textBoxgidecekveri;
		private System.Windows.Forms.Button buttonmikroyagonder;
		private System.Windows.Forms.Label label4;
		private System.Windows.Forms.TextBox textBoxgelenveri;
		private System.Windows.Forms.Label label5;
		private System.Windows.Forms.TextBox textBoxSaat;
		private System.Windows.Forms.Button button1saatgonder;
		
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
			this.label1 = new System.Windows.Forms.Label();
			this.textBoxcomno = new System.Windows.Forms.TextBox();
			this.btnPOrtac = new System.Windows.Forms.Button();
			this.label2 = new System.Windows.Forms.Label();
			this.textBoxbaudrate = new System.Windows.Forms.TextBox();
			this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
			this.BTNPORTKAPAT = new System.Windows.Forms.Button();
			this.label3 = new System.Windows.Forms.Label();
			this.textBoxgidecekveri = new System.Windows.Forms.TextBox();
			this.buttonmikroyagonder = new System.Windows.Forms.Button();
			this.label4 = new System.Windows.Forms.Label();
			this.textBoxgelenveri = new System.Windows.Forms.TextBox();
			this.label5 = new System.Windows.Forms.Label();
			this.textBoxSaat = new System.Windows.Forms.TextBox();
			this.button1saatgonder = new System.Windows.Forms.Button();
			this.SuspendLayout();
			// 
			// label1
			// 
			this.label1.Location = new System.Drawing.Point(107, 69);
			this.label1.Margin = new System.Windows.Forms.Padding(5, 0, 5, 0);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(178, 37);
			this.label1.TabIndex = 0;
			this.label1.Text = "com no";
			// 
			// textBoxcomno
			// 
			this.textBoxcomno.Location = new System.Drawing.Point(295, 69);
			this.textBoxcomno.Margin = new System.Windows.Forms.Padding(5);
			this.textBoxcomno.Name = "textBoxcomno";
			this.textBoxcomno.Size = new System.Drawing.Size(354, 39);
			this.textBoxcomno.TabIndex = 1;
			this.textBoxcomno.Text = "COM3";
			// 
			// btnPOrtac
			// 
			this.btnPOrtac.Location = new System.Drawing.Point(754, 37);
			this.btnPOrtac.Margin = new System.Windows.Forms.Padding(5);
			this.btnPOrtac.Name = "btnPOrtac";
			this.btnPOrtac.Size = new System.Drawing.Size(276, 106);
			this.btnPOrtac.TabIndex = 2;
			this.btnPOrtac.Text = "port ac";
			this.btnPOrtac.UseVisualStyleBackColor = true;
			this.btnPOrtac.Click += new System.EventHandler(this.Button1Click);
			// 
			// label2
			// 
			this.label2.Location = new System.Drawing.Point(107, 187);
			this.label2.Margin = new System.Windows.Forms.Padding(5, 0, 5, 0);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(178, 37);
			this.label2.TabIndex = 3;
			this.label2.Text = "baud rate";
			// 
			// textBoxbaudrate
			// 
			this.textBoxbaudrate.Location = new System.Drawing.Point(297, 184);
			this.textBoxbaudrate.Margin = new System.Windows.Forms.Padding(5);
			this.textBoxbaudrate.Name = "textBoxbaudrate";
			this.textBoxbaudrate.Size = new System.Drawing.Size(352, 39);
			this.textBoxbaudrate.TabIndex = 4;
			this.textBoxbaudrate.Text = "9600";
			// 
			// serialPort1
			// 
			this.serialPort1.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(this.SerialPort1DataReceived);
			// 
			// BTNPORTKAPAT
			// 
			this.BTNPORTKAPAT.Location = new System.Drawing.Point(754, 167);
			this.BTNPORTKAPAT.Margin = new System.Windows.Forms.Padding(5);
			this.BTNPORTKAPAT.Name = "BTNPORTKAPAT";
			this.BTNPORTKAPAT.Size = new System.Drawing.Size(276, 72);
			this.BTNPORTKAPAT.TabIndex = 5;
			this.BTNPORTKAPAT.Text = "PORT KAPAT";
			this.BTNPORTKAPAT.UseVisualStyleBackColor = true;
			this.BTNPORTKAPAT.Click += new System.EventHandler(this.BTNPORTKAPATClick);
			// 
			// label3
			// 
			this.label3.Location = new System.Drawing.Point(109, 378);
			this.label3.Margin = new System.Windows.Forms.Padding(5, 0, 5, 0);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(146, 37);
			this.label3.TabIndex = 6;
			this.label3.Text = "giden veri";
			// 
			// textBoxgidecekveri
			// 
			this.textBoxgidecekveri.Location = new System.Drawing.Point(340, 371);
			this.textBoxgidecekveri.Margin = new System.Windows.Forms.Padding(5);
			this.textBoxgidecekveri.Name = "textBoxgidecekveri";
			this.textBoxgidecekveri.Size = new System.Drawing.Size(363, 39);
			this.textBoxgidecekveri.TabIndex = 7;
			// 
			// buttonmikroyagonder
			// 
			this.buttonmikroyagonder.Location = new System.Drawing.Point(756, 363);
			this.buttonmikroyagonder.Margin = new System.Windows.Forms.Padding(5);
			this.buttonmikroyagonder.Name = "buttonmikroyagonder";
			this.buttonmikroyagonder.Size = new System.Drawing.Size(270, 59);
			this.buttonmikroyagonder.TabIndex = 8;
			this.buttonmikroyagonder.Text = "Gönder";
			this.buttonmikroyagonder.UseVisualStyleBackColor = true;
			this.buttonmikroyagonder.Click += new System.EventHandler(this.ButtonmikroyagonderClick);
			// 
			// label4
			// 
			this.label4.Location = new System.Drawing.Point(109, 473);
			this.label4.Name = "label4";
			this.label4.Size = new System.Drawing.Size(146, 56);
			this.label4.TabIndex = 9;
			this.label4.Text = "gelen veri";
			// 
			// textBoxgelenveri
			// 
			this.textBoxgelenveri.Location = new System.Drawing.Point(340, 473);
			this.textBoxgelenveri.Name = "textBoxgelenveri";
			this.textBoxgelenveri.Size = new System.Drawing.Size(298, 39);
			this.textBoxgelenveri.TabIndex = 10;
			// 
			// label5
			// 
			this.label5.Location = new System.Drawing.Point(109, 589);
			this.label5.Name = "label5";
			this.label5.Size = new System.Drawing.Size(196, 40);
			this.label5.TabIndex = 11;
			this.label5.Text = "saat";
			// 
			// textBoxSaat
			// 
			this.textBoxSaat.Location = new System.Drawing.Point(340, 589);
			this.textBoxSaat.Name = "textBoxSaat";
			this.textBoxSaat.Size = new System.Drawing.Size(309, 39);
			this.textBoxSaat.TabIndex = 12;
			this.textBoxSaat.Text = "12:23:54";
			// 
			// button1saatgonder
			// 
			this.button1saatgonder.Location = new System.Drawing.Point(777, 574);
			this.button1saatgonder.Name = "button1saatgonder";
			this.button1saatgonder.Size = new System.Drawing.Size(222, 63);
			this.button1saatgonder.TabIndex = 13;
			this.button1saatgonder.Text = "Saat Gönder";
			this.button1saatgonder.UseVisualStyleBackColor = true;
			this.button1saatgonder.Click += new System.EventHandler(this.Button1saatgonderClick);
			// 
			// MainForm
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(16F, 32F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(1210, 786);
			this.Controls.Add(this.button1saatgonder);
			this.Controls.Add(this.textBoxSaat);
			this.Controls.Add(this.label5);
			this.Controls.Add(this.textBoxgelenveri);
			this.Controls.Add(this.label4);
			this.Controls.Add(this.buttonmikroyagonder);
			this.Controls.Add(this.textBoxgidecekveri);
			this.Controls.Add(this.label3);
			this.Controls.Add(this.BTNPORTKAPAT);
			this.Controls.Add(this.textBoxbaudrate);
			this.Controls.Add(this.label2);
			this.Controls.Add(this.btnPOrtac);
			this.Controls.Add(this.textBoxcomno);
			this.Controls.Add(this.label1);
			this.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(162)));
			this.Margin = new System.Windows.Forms.Padding(5);
			this.Name = "MainForm";
			this.Text = "uart";
			this.ResumeLayout(false);
			this.PerformLayout();

		}
	}
}
