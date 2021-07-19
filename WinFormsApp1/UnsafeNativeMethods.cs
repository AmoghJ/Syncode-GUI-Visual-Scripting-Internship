using System.Runtime.InteropServices;


internal static class Import
{
    public const string lib = "GuiBase.dll";
}

internal static class UnsafeNativeMethods
{
    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern int initGui();

    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern void deinitGui();

    [DllImport(Import.lib, CallingConvention = CallingConvention.Cdecl)]
    internal static extern void addExternalWindow();
}