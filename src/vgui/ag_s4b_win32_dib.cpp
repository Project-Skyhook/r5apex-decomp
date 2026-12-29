// Win32 GDI DIB bitmap allocation helper for CWin32Surface textures.

#include "tier0/platform.h"

namespace AgS4bWin32Dib
{

struct BITMAPINFOHEADER_40
{
    u32 biSize;
    s32 biWidth;
    s32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    s32 biXPelsPerMeter;
    s32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

extern "C"
{
    extern void* (*__imp_CreateDIBSection)(void* hDC, const void* pbmi, u32 usage, void** ppvBits, void* hSection, u32 offset);
    void Warning_Msg(const char* fmt, ...);
}

// @decomp va=0x140516380 symbol=Win32Surface_CreateDIB status=cleaned name=staticCreateBitmapHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Win32Surface_CreateDIB(s32 wide, s32 tall, void* hDC, void* unusedR9, void** outBits)
{
    BITMAPINFOHEADER_40 bmi = {};
    bmi.biSize = sizeof(BITMAPINFOHEADER_40);
    bmi.biWidth = wide;
    bmi.biHeight = -tall;
    bmi.biPlanes = 1;
    bmi.biBitCount = 32;
    bmi.biCompression = 0;

    void* hBmp = __imp_CreateDIBSection(hDC, &bmi, 0, outBits, nullptr, 0);
    if (!hBmp)
        Warning_Msg("staticCreateBitmapHandle: can't create DIB");
    return hBmp;
}

} // namespace AgS4bWin32Dib
