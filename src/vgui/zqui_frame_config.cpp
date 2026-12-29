#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
static FORCEINLINE int GetInt(KeyValues* keys, const char* name, int fallback)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : fallback;
}
struct Frame
{
    struct Methods {
        void* (*Handle)(Frame*);
        void* slots1[270];
        void (*MoveToCenter)(Frame*);
        void* slots272[30];
        bool (*GetDefaultBounds)(Frame*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x394];
    byte flags;
};
struct Surface {
    struct Methods {
        void* slots[117];
        void (*GetWorkspaceBounds)(Surface*, int&, int&, int&, int&);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[3];
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[3];
        void (*GetMinimumSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
extern "C" void SetBounds_1404C3930(Frame*, int, int, int, int);
extern "C" void BaseApplyConfig_14049F3D0(Frame*, KeyValues*);
}

// @decomp va=0x1404a61e0 symbol=Frame_Config_1404A61E0 status=cleaned name=vgui::Frame::ApplyUserConfigSettings subsys=vgui_and_input
extern "C" void Frame_Config_1404A61E0(Frame* self, KeyValues* config)
{
    int left, top, wide, tall;
    surface_14D40B3B0->methods->GetWorkspaceBounds(surface_14D40B3B0, left, top, wide, tall);
    int x, y, w, h;
    auto system = panels_14D40B358;
    system->methods->GetPos(system, self->methods->Handle(self), x, y);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->methods->Handle(self), w, h);
    bool center = false;
    if (self->flags & 2)
    {
        if (!FindKey_1404744E0(config, "xpos", false))
            center = true;
        x = GetInt(config, "xpos", x);
        y = GetInt(config, "ypos", y);
    }
    if (self->flags & 1)
    {
        w = GetInt(config, "wide", w);
        h = GetInt(config, "tall", h);
        if (w > wide) w = wide;
        if (h > tall) h = tall;
    }
    if (center && self->methods->GetDefaultBounds(self, x, y, w, h))
        center = false;
    int minW, minH;
    system = panels_14D40B358;
    system->methods->GetMinimumSize(system, self->methods->Handle(self), minW, minH);
    if (w < minW) w = minW;
    if (h < minH) h = minH;
    if (x + _mm_cvtsi128_si32(_mm_cvtsi32_si128(w)) > wide) x = left - w + wide;
    if (y + _mm_cvtsi128_si32(_mm_cvtsi32_si128(h)) > tall) y = top - h + tall;
    if (x < left) x = left;
    if (y < top) y = top;
    SetBounds_1404C3930(self, x, y, w, h);
    if (center)
        self->methods->MoveToCenter(self);
    BaseApplyConfig_14049F3D0(self, config);
}
