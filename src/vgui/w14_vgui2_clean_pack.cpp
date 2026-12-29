// VGUI2 clean single-return helpers: ScrollBar, CSystem, and ImageBorder.

#include <stdint.h>

struct ScrollBarBtnCP
{
    void** vtable;
    uint8_t pad008[0x36f];
    uint8_t m_b377; // +0x377

    void SetEnabled(bool state)
    {
        typedef void (*Fn)(ScrollBarBtnCP*, bool);
        (*(Fn*)((uint8_t*)vtable + 0x1f0))(this, state);
    }
};

struct ScrollBarCP
{
    uint8_t pad000[0x280];
    ScrollBarBtnCP* m_pButtons[2]; // +0x280
};

// @decomp va=0x1404e4ca0 symbol=ScrollBar_SetButtonsEnabled status=cleaned name=vgui::ScrollBar::SetButtonsEnabled subsys=vgui_and_input
extern "C" void ScrollBar_SetButtonsEnabled(ScrollBarCP* self, bool bState)
{
    for (int i = 0; i < 2; ++i)
    {
        if (self->m_pButtons[i])
        {
            self->m_pButtons[i]->m_b377 = bState;
            self->m_pButtons[i]->SetEnabled(bState);
        }
    }
}

extern "C" __declspec(dllimport) void* __stdcall GetClipboardData(uint32_t format);
extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) void* __stdcall GetActiveWindow();
extern "C" __declspec(dllimport) size_t __stdcall GlobalSize(void* hMem);

// @decomp va=0x140511e90 symbol=CSystem_GetClipboardTextCount status=cleaned name=CSystem::GetClipboardTextCount subsys=vgui_and_input
extern "C" size_t CSystem_GetClipboardTextCount(void* self)
{
    (void)self;
    size_t count = 0;
    if (OpenClipboard(GetActiveWindow()))
    {
        void* hMem = GetClipboardData(1);
        if (hMem)
        {
            count = GlobalSize(hMem);
        }
        CloseClipboard();
    }
    return count;
}

struct ImageBorderCP
{
    uint8_t pad00[0x18];
    const char* m_pszName; // +0x18
};

// @decomp va=0x14051aac0 symbol=ImageBorder_GetName status=cleaned name=ImageBorder::GetName subsys=vgui_and_input
extern "C" const char* ImageBorder_GetName(ImageBorderCP* self)
{
    if (self->m_pszName)
        return self->m_pszName;
    return "";
}
