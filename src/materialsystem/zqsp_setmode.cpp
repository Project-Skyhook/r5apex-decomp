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
struct Config
{
    u32 width, height, numerator, denominator;
    u32 pad;
    byte flags;
    byte gap[7];
    float gamma;
};
struct Mode
{
    u32 width, height, numerator, denominator;
    u32 format, scanline, scaling;
};
struct Modes
{
    u32 capacity, count;
    Mode* data;
    Modes* next;
};
extern "C"
{
extern byte __ImageBase[];
extern bool Initialized_14D3F143C;
extern int (*QueryPerformanceFrequency_1412968A8)(s64*);
extern s64 Frequency_1671FC7B0;
extern Object Keys_141F105C0;
extern void* MainWindow_1671FC580;
extern void* ActiveWindow_1671FC588;
extern bool Hidden_1671FC590;
extern u32 ClientWidth_1671FC5B4, ClientHeight_1671FC5B8;
extern u32 Width_14D3F7F50, Height_14D3F7F54;
extern u64 State_14D3FBF68;
extern u32 Count_14D3FBF70;
extern Object* Device_14D3F7F08;
extern Object* Context_14D3F7F10;
extern void* Frames_1671FC660[16][2];
extern void* Extra_1671FC760;
extern u32 FrameNumbers_1671FC768[];
extern u32 Current_1671FC7A8;
extern bool Fullscreen_1671FC5B0;
void Update_140405710();
void Size_140405FC0(u32, u32);
void CreateSwapChain_140406400(void*, Config*);
void Setup_140406270();
void Set_1404057D0(bool);
void Apply_140405B50(bool);
void Init_14040C030();
void Gamma_140403F20(float);
}
static FORCEINLINE bool Valid(int adapter, Config* config)
{
    auto* tables = reinterpret_cast<Modes**>(__ImageBase + 0x23f0ea50);
    for (auto* list = tables[adapter]; list; list = list->next)
    {
        for (u64 i = 0; i < list->count; ++i)
        {
            auto& mode = list->data[i];
            if (mode.width == config->width && mode.height == config->height &&
                ((!config->numerator && !config->denominator) ||
                 (mode.numerator == config->numerator && mode.denominator == config->denominator)))
                return true;
        }
    }
    return false;
}
}

// @decomp va=0x140406fa0 symbol=SetMode_140406FA0 status=cleaned name=SetMode subsys=rendering
extern "C" DECOMP_NOINLINE int SetMode_140406FA0(void* hwnd, int adapter, Config* config)
{
    if (!(config->flags & 1) && !Valid(adapter, config))
        return 0;
    Initialized_14D3F143C = true;
    QueryPerformanceFrequency_1412968A8(&Frequency_1671FC7B0);
    Call<0x40, void>(&Keys_141F105C0, "WIN32WIDE", true);
    Call<0x40, void>(&Keys_141F105C0, "WIN32HIDEF", true);
    Call<0x40, void>(&Keys_141F105C0, "WIN32LODEF", false);
    Call<0x40, void>(&Keys_141F105C0, "GAMECONSOLEWIDE", false);
    Call<0x40, void>(&Keys_141F105C0, "GAMECONSOLEHIDEF", false);
    Call<0x40, void>(&Keys_141F105C0, "GAMECONSOLELODEF", false);
    Call<0x40, void>(&Keys_141F105C0, "ANAMORPHIC", false);
    Call<0x40, void>(&Keys_141F105C0, "DURANGO", false);
    MainWindow_1671FC580 = hwnd;
    Hidden_1671FC590 = false;
    ActiveWindow_1671FC588 = hwnd;
    Update_140405710();
    Size_140405FC0(config->width, config->height);
    u32 width, height;
    if (ClientWidth_1671FC5B4 && ClientHeight_1671FC5B8)
    {
        width = Width_14D3F7F50 = ClientWidth_1671FC5B4;
        height = Height_14D3F7F54 = ClientHeight_1671FC5B8;
    }
    else
    {
        height = Height_14D3F7F54;
        width = Width_14D3F7F50;
    }
    State_14D3FBF68 = 0;
    Count_14D3FBF70 = 1;
    Call<0x40, void>(&Keys_141F105C0, "WIDESCREEN_16_9", float(width) / float(height) > 1.77f);
    CreateSwapChain_140406400(hwnd, config);

    auto* queries = reinterpret_cast<void**>(__ImageBase + 0x271fc5e0);
    for (u32 i = 0; i < 1; ++i)
    {
        u64 desc = 0;
        Call<0xc0, int>(Device_14D3F7F08, &desc, &queries[i]);
        for (int j = 0; j < 2; ++j)
            Call<0xc0, int>(Device_14D3F7F08, &desc, &Frames_1671FC660[i][j]);
        if (!i)
            Call<0xc0, int>(Device_14D3F7F08, &desc, &Extra_1671FC760);
        Call<0xe0, void>(Context_14D3F7F10, Frames_1671FC660[i][0]);
        FrameNumbers_1671FC768[i] = 1;
    }
    Current_1671FC7A8 = 0;
    Setup_140406270();
    Set_1404057D0((config->flags >> 3) & 1);
    Apply_140405B50((config->flags >> 3) & 1);
    Init_14040C030();
    Gamma_140403F20(config->gamma);
    return Fullscreen_1671FC5B0 != (u8(~config->flags) & 1) ? 2 : 1;
}
