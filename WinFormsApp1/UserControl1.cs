using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Windows.Forms;
using System.Diagnostics;

using GUICLR;

namespace WinFormsApp1
{
    public partial class UserControl1 : UserControl
    {
        public UserControl1()
        {
            InitializeComponent();

            IntPtr hInstance = Process.GetCurrentProcess().Handle;
            IntPtr HWND = Handle;

            ManagedContext context = new ManagedContext();
            context.createContext(hInstance, HWND);
            
        }
    }
}
