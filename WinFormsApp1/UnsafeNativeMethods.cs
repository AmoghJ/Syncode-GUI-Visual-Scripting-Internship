using System;
using System.Runtime.InteropServices;
using System.ComponentModel;

internal static class Import
{
    public const string lib = "GuiBase.dll";
}


public static class AddClass
{   
    //Import add function from dll, wrapped in a class for now
    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern int add(int a, int b);
}

public abstract class UnmanagedClass : IDisposable
{
    protected IntPtr m_nativeObject;

    public void Dispose()
    {
        Dispose(true);
    }

    public abstract void Delete(IntPtr ptr);

    protected virtual void Dispose(bool bDisposing)
    {
        if (this.m_nativeObject != IntPtr.Zero)
        {
            // Call the DLL Export to dispose this class
            //DisposeTestClass(this.m_nativeObject);
            Delete(this.m_nativeObject);
            this.m_nativeObject = IntPtr.Zero;
        }

        if (bDisposing)
        {
            // No need to call the finalizer since we've now cleaned
            // up the unmanaged memory
            GC.SuppressFinalize(this);
        }
    }

    ~UnmanagedClass()
    {
        Dispose(false);
    }

}

public class GuiBase : UnmanagedClass
{

    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern IntPtr createClass();
    public GuiBase()
    {
        this.m_nativeObject = createClass();
    }

    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern void startGui(IntPtr ptr);
    public void StartGui()
    {
        startGui(this.m_nativeObject);
    }

    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern void stopGui(IntPtr ptr);
    public void StopGui()
    {
        stopGui(this.m_nativeObject);
    }

    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern void addWindow(IntPtr ptr);
    public void AddWindow()
    {
        addWindow(this.m_nativeObject);
    }


    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern void destroyClass(IntPtr ptr);
    public override void Delete(IntPtr ptr)
    {
        destroyClass(ptr);
    }
}

public struct vec2
{
    float x;
    float y;

    public vec2(float _x, float _y)
    {
        x = _x;
        y = _y;
    }

    public vec2(float a)
    {
        x = a;
        y = a;
    }
}

public struct vec3
{
    float x;
    float y;
    float z;

    public vec3(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }

    public vec3(float a)
    {
        x = a;
        y = a;
        z = a;
    }
}

public class BaseWindow : UnmanagedClass
{
    [DllImport(Import.lib, CharSet = CharSet.Ansi,CallingConvention = CallingConvention.StdCall)]
    internal static extern IntPtr createWindow([MarshalAs(UnmanagedType.LPStr)] string title, [MarshalAs(UnmanagedType.LPStr)] string icon, vec2 size, vec2 pos, vec3 color, float layer);
    public BaseWindow(string title, string icon, vec2 size, vec2 pos, vec3 color, float layer)
    {
        this.m_nativeObject = createWindow(title,icon, size, pos, color, layer);
    }


    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern void destroyWindow(IntPtr ptr);
    public override void Delete(IntPtr ptr)
    {
        destroyWindow(ptr);
    }

    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern void addSlider(IntPtr ptr, [MarshalAs(UnmanagedType.LPStr)] string title, float currentValue, float startValue, float endValue);
    public void AddSlider(string title, float currentValue, float startValue, float endValue)
    {
        addSlider(this.m_nativeObject, title, currentValue, startValue, endValue);
    }
}