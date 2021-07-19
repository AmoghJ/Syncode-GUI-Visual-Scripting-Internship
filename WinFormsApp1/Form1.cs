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
        public static void initializeGUI()
        {
            UnsafeNativeMethods.initGui();
            return;
        }
        public Form1()
        {
            InitializeComponent();

            guiThreadRef = new ThreadStart(initializeGUI);
        }

        private void button1_Click(object sender, EventArgs e)
        {
            guiThread = new Thread(guiThreadRef);
            guiThread.Start();
        }

        private void button2_Click(object sender, EventArgs e)
        {
            UnsafeNativeMethods.deinitGui();

        }

        private void button3_Click(object sender, EventArgs e)
        {
            UnsafeNativeMethods.addExternalWindow();
        }
    }
}
