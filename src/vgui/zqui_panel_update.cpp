// VGui: pair disable, tooltip reset, build-mode text copy, and property setter.
#include "tier0/platform.h"

extern "C" size_t strlen(const char*);
namespace
{
struct Panel
{
    struct Methods
    {
        void* slot0;
        void (*Update)(Panel*, int);
        void* slots[70];
        void (*Invalidate)(Panel*, bool, bool);
    }* methods;
    byte pad[0x364];
    int property;
};

struct System
{
    struct Methods
    {
        void* slots0[6];
        int (*Time)(System*);
        void* slots1[2];
        void (*Clipboard)(System*, const char*, size_t);
    }* methods;
};
extern "C" System* g_System_14D40B370;

struct Tooltip
{
    byte pad[0x30];
    int deadline, delay;
    byte flags;
};
}

// @decomp va=0x1404c94c0 symbol=Panel_DisablePair_1404C94C0 status=cleaned name=Panel_DisablePair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_DisablePair_1404C94C0(byte* self)
{
    auto current = reinterpret_cast<Panel**>(self + 0x150);
    for (size_t i = 0; i < 2; ++i, ++current)
        if (*current)
            (*current)->methods->Update(*current, 0);
}

// @decomp va=0x1404c8650 symbol=Panel_ResetTooltip_1404C8650 status=cleaned name=Panel_ResetTooltip subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ResetTooltip_1404C8650(byte* self)
{
    if (auto tip = *reinterpret_cast<Tooltip**>(self + 0x40))
    {
        auto system = g_System_14D40B370;
        tip->flags |= 4;
        tip->deadline = system->methods->Time(system) + tip->delay;
    }
}

// @decomp va=0x140495990 symbol=BuildMode_CopyText_140495990 status=cleaned name=BuildMode_CopyText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildMode_CopyText_140495990(void*, const char* text)
{
    auto system = g_System_14D40B370;
    system->methods->Clipboard(system, text, strlen(text));
}

// @decomp va=0x1404989a0 symbol=Panel_SetProperty_1404989A0 status=cleaned name=Panel_SetProperty subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetProperty_1404989A0(Panel* self, int property)
{
    if (self->property != property)
    {
        static_cast<volatile int&>(self->property) = property;
        static_cast<volatile Panel*>(self)->methods->Invalidate(self, false, false);
    }
}
