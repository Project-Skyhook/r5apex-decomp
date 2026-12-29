// CWin32Surface panel window show/hide helper (SW_SHOWNA / SW_HIDE).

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

// @decomp va=0x140517120 symbol=CWin32Surface_SetPanelVisible status=cleaned name=CWin32Surface::SetPanelVisible subsys=vgui_and_input
extern "C" void CWin32Surface_SetPanelVisible(void* self, Win32SurfPanelSC* panel, bool bVisible)
{
    (void)self;
    if (panel->GetCtx())
    {
        // SW_SHOWNA (8) shows without activating; SW_HIDE (0) hides the window.
        if (bVisible)
            ShowWindow(panel->GetCtx()->m_hwnd, 8);
        else
            ShowWindow(panel->GetCtx()->m_hwnd, 0);
    }
}
