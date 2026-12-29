#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Rect { int left, top, right, bottom; };
struct Display
{
    byte pad[8];
    int width, height;
    byte tail[24];
};
struct Config
{
    int width, height;
    byte gap[12];
    byte flags, pad, buffers, reserved, display;
};
struct Mode
{
    int width, height;
    u32 numerator, denominator, format, scanline, scaling;
};
struct Samples { u32 count, quality; };
struct Desc
{
    Mode mode;
    Samples samples;
    u32 usage, buffers;
    void* window;
    int windowed;
    u32 effect, flags;
};
extern "C"
{
extern void* MainWindow_1671FC580;
extern Display Displays_14171AC70[];
extern int Width_1671FC5A8, Height_1671FC5AC, ScreenWidth_14D3F7F58;
extern Object* Factory_14D3F7EF8;
extern Object* Device_14D3F7F00;
extern Object* SwapChain_1671FC598;
extern Object* Adapter_163F0EA30;
extern bool Fullscreen_1671FC5B0, Switching_1671FC591;
extern void* (*GetDC_141296C78)(void*);
extern int (*ReleaseDC_141296AB8)(void*, void*);
extern int (*EnumMonitors_141296D90)(void*, Rect*, int (*)(void*, void*, Rect*, s64), s64);
extern int (*GetClientRect_141296AF0)(void*, Rect*);
extern int (*ShowWindow_141296C38)(void*, int);
extern void* (*SetFocus_141296D88)(void*);
extern void* (*SetActiveWindow_141296C88)(void*);
extern void (*Sleep_1412968F8)(u32);
int Monitor_140403C30(void*, void*, Rect*, s64);
bool Valid_140405E40(u8);
void Update_140405710();
}
static FORCEINLINE int SetFullscreen()
{
    Object* output = nullptr;
    int result = Call<0x38, int>(Adapter_163F0EA30, 0, &output);
    Object* selected = output;
    if (result == int(0x887a0002))
        selected = nullptr;
    return Call<0x50, int>(SwapChain_1671FC598, 1, selected);
}
}

// @decomp va=0x140406400 symbol=CreateSwapChain_140406400 status=cleaned name=CreateSwapChain subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CreateSwapChain_140406400(void* hwnd, Config* __restrict config)
{
    auto* dc = GetDC_141296C78(MainWindow_1671FC580);
    EnumMonitors_141296D90(dc, nullptr, Monitor_140403C30, 0);
    ReleaseDC_141296AB8(MainWindow_1671FC580, dc);

    u8 monitor = config->display;
    int width, height;
    if (Valid_140405E40(monitor))
    {
        width = Displays_14171AC70[monitor].width;
        height = Displays_14171AC70[monitor].height;
    }
    else
    {
        width = Displays_14171AC70[0].width;
        height = Displays_14171AC70[0].height;
    }
    Height_1671FC5AC = height;

    Samples samples = {1, 0};
    Desc desc;
    desc.mode.width = config->width;
    desc.mode.height = config->height;
    Width_1671FC5A8 = width;
    ScreenWidth_14D3F7F58 = width;
    desc.mode.format = 29;
    desc.mode.scanline = 0;
    desc.mode.scaling = 0;
    desc.mode.numerator = 0;
    desc.mode.denominator = 0;

    Rect rect;
    GetClientRect_141296AF0(hwnd, &rect);
    desc.mode.width = rect.right - rect.left;
    desc.mode.height = rect.bottom - rect.top;
    desc.samples = samples;
    desc.usage = 0x70;
    desc.buffers = config->buffers + 1;
    desc.window = hwnd;
    desc.windowed = 1;
    desc.effect = 0;
    desc.flags = 2;
    Call<0x50, int>(Factory_14D3F7EF8, Device_14D3F7F00, &desc, &SwapChain_1671FC598);
    Call<0x40, int>(Factory_14D3F7EF8, hwnd, 3);

    Fullscreen_1671FC5B0 = !(config->flags & 1);
    if (!(config->flags & 1))
    {
        Mode mode;
        mode.width = config->width;
        int h = config->height;
        Switching_1671FC591 = true;
        mode.format = 29;
        mode.scanline = 0;
        mode.scaling = 0;
        mode.numerator = 0;
        mode.denominator = 0;
        mode.height = h;
        Call<0x70, int>(SwapChain_1671FC598, &mode);
        SetFullscreen();

        bool success;
        {
            int fullscreen = 0;
            Call<0x58, int>(SwapChain_1671FC598, &fullscreen, nullptr);
            success = fullscreen == 1;
        }
        if (!success)
        {
            u32 retries = 0;
            int status;
            do
            {
                ShowWindow_141296C38(hwnd, 6);
                ShowWindow_141296C38(hwnd, 9);
                SetFocus_141296D88(hwnd);
                SetActiveWindow_141296C88(hwnd);
                status = SetFullscreen();
                if (status)
                {
                    ++retries;
                    Sleep_1412968F8(100);
                }
            }
            while (retries < 5 && status);
            if (retries == 5)
                Fullscreen_1671FC5B0 = false;
        }
        else
        {
            Call<0x70, int>(SwapChain_1671FC598, &mode);
            Call<0x68, int>(SwapChain_1671FC598, 0, mode.width, mode.height, 29, 2);
        }
        Switching_1671FC591 = false;
    }
    Update_140405710();
}
