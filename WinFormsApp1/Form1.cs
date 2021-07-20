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
            //guiBase.AddWindow();

            vec3 color = new vec3(Rand.randomFloat(0.0f, 1.0f), Rand.randomFloat(0.0f, 1.0f), Rand.randomFloat(0.0f, 1.0f));
            BaseWindow window = new BaseWindow("Window", "add.png", new vec2(120.0f,70.0f), new vec2(Rand.randomFloat(-640.0f,640.0f), Rand.randomFloat(-640.0f,640.0f)), color, 0.001f);

            for (int i = 0; i < Rand.randomInt(1, 7); i++) {
                window.AddSlider("Slider " + i, Rand.randomFloat(0.0f,150.0f), 0.0f, 150.0f);
            }
        }


    }
}


public static class Rand {
    public static float randomFloat(float lowerBound, float upperBound)
    {
        var rand = new Random();

        return (float)rand.NextDouble() * (upperBound - lowerBound) + lowerBound;
    }

    public static int randomInt(int lowerBound, int upperBound)
    {
        var rand = new Random();
        return rand.Next(lowerBound, upperBound);
    }
}
