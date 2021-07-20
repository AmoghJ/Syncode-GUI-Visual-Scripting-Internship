using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Threading;
using System.Windows.Forms;

namespace WinFormsApp1
{
    public partial class Form1 : Form
    {
        ThreadStart guiThreadRef;
        Thread guiThread;
        GuiBase guiBase;
        public void initializeGUI()
        {
            guiBase.StartGui();
            return;
        }
        public Form1()
        {
            InitializeComponent();
            guiBase = new GuiBase();
            guiThreadRef = new ThreadStart(initializeGUI);
        }

        private void button1_Click(object sender, EventArgs e)
        {
            guiThread = new Thread(guiThreadRef);
            guiThread.Start();
        }

        private void button2_Click(object sender, EventArgs e)
        {
            guiBase.StopGui();
        }

        private void button3_Click(object sender, EventArgs e)
        {
            guiBase.AddWindow();

            //Call imported function like any other function
            AddClass.add(2, 3);
            //new BaseWindow("Hello", "add.png");
        }
    }
}
