using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Drawing.Imaging;
using System.Text;
using System.Windows.Forms;
using System.Diagnostics;
using System.IO;
using System.Runtime.InteropServices;

using GUICLR;

namespace WinFormsApp1
{

    public partial class UserControl1 : UserControl
    {
        byte[] pixelData;
        ManagedContext context;

        int windowWidth;
        int windowHeight;
        bool initializedContext = false;
        public UserControl1()
        {
            InitializeComponent();

            windowWidth = this.Size.Width;
            windowHeight = this.Size.Height;

            pixelData = new byte[4*windowWidth*windowHeight];
        }

        protected override void OnResize(EventArgs e)
        {
            base.OnResize(e);

            windowWidth = this.Size.Width;
            windowHeight = this.Size.Height;

            pixelData = new byte[4 * windowWidth*windowHeight];

            if (!initializedContext)
            {
                context = new ManagedContext();
                context.createContext(windowWidth, windowHeight);
                initializedContext = true;
            } else {
                context.resize(this.Size.Width, this.Size.Height);
            }

        }

        protected override void OnMouseHover(EventArgs e)
        {
            base.OnMouseHover(e);

            this.Invalidate();
        }

        protected override void OnPaint(PaintEventArgs e)
        {

            base.OnPaint(e);

            var area = new Rectangle(new Point(0, 0), new Size(windowWidth, windowHeight));

            context.getPixelData(ref pixelData);

            Image screenImage = CreateBitmap(pixelData, windowWidth, windowHeight,PixelFormat.Format32bppArgb);

            e.Graphics.DrawImage(screenImage, area);
        }


        private static Image CreateBitmap(byte[] arr, int width, int height, PixelFormat pixelFormat)
        {
            var output = new Bitmap(width, height, pixelFormat);
            var rect = new Rectangle(0, 0, width, height);
            var bmpData = output.LockBits(rect, ImageLockMode.ReadWrite, output.PixelFormat);

            // Row-by-row copy
            var arrRowLength = width * Image.GetPixelFormatSize(output.PixelFormat) / 8;
            var ptr = bmpData.Scan0;
            for (var i = height-1; i >= 0; i--)
            {
                Marshal.Copy(arr, i * arrRowLength, ptr, arrRowLength);
                ptr += bmpData.Stride;
            }
            //output.Save("test.png");
            output.UnlockBits(bmpData);
            return output;
        }


    }
}
