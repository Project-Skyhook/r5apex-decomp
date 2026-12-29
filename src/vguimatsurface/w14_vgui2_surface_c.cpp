// W14 VGUI2 CWin32Surface window flash helper.

#include <stdint.h>

extern "C" __declspec(dllimport) void __stdcall ShowWindow(void* hwnd, int nCmdShow);

struct Win32SurfCtxSC
{
    void* m_hwnd; // +0x00
};

struct Win32SurfPanelSC
{
    void** vtable;
    Win32SurfCtxSC* GetCtx()
    {
        typedef Win32SurfCtxSC* (*Fn)(Win32SurfPanelSC*);
        return (*(Fn*)((uint8_t*)vtable + 0x10))(this);
    }
};

// @decomp va=0x140517120 symbol=CWin32Surface_vfunc_58 status=matched name=CWin32Surface::vfunc_58 subsys=vgui_and_input
extern "C" void CWin32Surface_vfunc_58(void* self, Win32SurfPanelSC* panel, bool bFlash)
{
    (void)self;
    if (panel->GetCtx())
    {
        if (bFlash)
            ShowWindow(panel->GetCtx()->m_hwnd, 8);
        else
            ShowWindow(panel->GetCtx()->m_hwnd, 0);
    }
}
