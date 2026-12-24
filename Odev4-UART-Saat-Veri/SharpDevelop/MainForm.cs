/*
 * Created by SharpDevelop.
 * User: merty
 * Date: 26.11.2026
 * Time: 18:22
 * 
 * To change this template use Tools | Options | Coding | Edit Standard Headers.
 */
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace uart
{
	/// <summary>
	/// Description of MainForm.
	/// </summary>
	public partial class MainForm : Form
	{
		string gelenveri;
		
		public MainForm()
		{
			//
			// The InitializeComponent() call is required for Windows Forms designer support.
			//
			InitializeComponent();
			
			//
			// TODO: Add constructor code after the InitializeComponent() call.
			//
		}
		void Button1Click(object sender, EventArgs e)
		{
			if(serialPort1.IsOpen==false)
			{
				serialPort1.PortName = textBoxcomno.Text;
				serialPort1.BaudRate = Convert.ToInt32(textBoxbaudrate.Text);
				serialPort1.Open();
			}
		}
		void BTNPORTKAPATClick(object sender, EventArgs e)
		{
			if(serialPort1.IsOpen==true)
			{
				serialPort1.Close();
			}			
		}
		void ButtonmikroyagonderClick(object sender, EventArgs e)
		{
			serialPort1.Write(textBoxgidecekveri.Text);
		}
		
		void SerialPort1DataReceived(object sender, System.IO.Ports.SerialDataReceivedEventArgs e)
		{
			gelenveri = serialPort1.ReadExisting();
			this.Invoke(new EventHandler(displaytext));
		}
		
		void displaytext(object sender, EventArgs e)
		{
			textBoxgelenveri.Text = gelenveri;
		}
		void Button1saatgonderClick(object sender, EventArgs e)
		{
			serialPort1.Write("#" + textBoxSaat.Text + "\n");
		}
	}
}
