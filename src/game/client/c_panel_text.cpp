// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct PanelRef { u8 reserved[0x28]; u8* panel; };
extern "C" wchar_t g_Wide_16A2F50C0[];
extern "C" char g_Text_16A2F66F0[];
extern "C" __declspec(dllimport) int WideCharToMultiByte(u32, u32, const wchar_t*, int, char*, int, const char*, int*);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140987670 symbol=GetPanelText_140987670 status=cleaned name=GetPanelText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* GetPanelText_140987670(PanelRef* self)
{
    using Query = bool (*)(u8*);
    using Read = void (*)(u8*, wchar_t*, int);
    using GetName = const char* (*)(u8*);
    if ((*reinterpret_cast<Query**>(self->panel))[0x648 / 8](self->panel))
        (*reinterpret_cast<Read**>(self->panel))[0x788 / 8](self->panel, g_Wide_16A2F50C0, 4096);
    else if ((*reinterpret_cast<Query**>(self->panel))[0x610 / 8](self->panel))
        (*reinterpret_cast<Read**>(self->panel))[0x778 / 8](self->panel, g_Wide_16A2F50C0, 4096);
    else if ((*reinterpret_cast<Query**>(self->panel))[0x608 / 8](self->panel))
        (*reinterpret_cast<Read**>(self->panel))[0x778 / 8](self->panel, g_Wide_16A2F50C0, 4096);
    else
    {
        Warning_1408DDB70("No button, text entry, or label element with name '%s'.",
            (*reinterpret_cast<GetName**>(self->panel))[0xc0 / 8](self->panel));
        return "";
    }
    g_Text_16A2F66F0[0] = 0;
    WideCharToMultiByte(65001, 0, g_Wide_16A2F50C0, -1, g_Text_16A2F66F0, 2048, nullptr, nullptr);
    g_Text_16A2F66F0[2047] = 0;
    return g_Text_16A2F66F0;
}
