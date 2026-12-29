// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* gap[289];
        void (*Multiline)(Panel*, bool);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(Panels*, void*, int, int);
        void (*GetSize)(Panels*, void*, int*, int*);
        void* gap[65];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, id);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
struct Tooltip
{
    byte pad[0x38];
    byte flags;
};
extern "C" s64 tip_1417387A8;
extern "C" void SizeToContents_1404FC770(Panel*);
extern "C" void SetSize_1404C3890(Panel*, int, int);
extern "C" void SetToFullHeight_1404FC5D0(Panel*);
extern "C" int LineCount_1404FC5A0(Panel*);
extern "C" double Sqrt_1411CE2F8(double);

static FORCEINLINE Panel* Text()
{
    return Resolve(tip_1417387A8);
}
static FORCEINLINE void Wrap(Panel* panel, bool value)
{
    panel->methods->Multiline(panel, value);
}
static FORCEINLINE void Dimensions(Panel* panel, int& w, int& h)
{
    auto panels = g_Panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), &w, &h);
}
static FORCEINLINE void Resize(Panel* panel, int w, int h)
{
    auto panels = g_Panels_14D40B358;
    panels->methods->SetSize(panels, panel->methods->Handle(panel), w, h);
}
}

// @decomp va=0x1405030E0 symbol=Tooltip_Layout_1405030E0 status=cleaned name=vgui::TextTooltip::SizeTextWindow subsys=vgui_and_input
extern "C" void Tooltip_Layout_1405030E0(Tooltip* self)
{
    if (!Text())
        return;
    if (self->flags & 2)
    {
        Wrap(Text(), false);
        SizeToContents_1404FC770(Text());
    }
    else
    {
        Wrap(Text(), false);
        SizeToContents_1404FC770(Text());
        int width, height;
        Dimensions(Text(), width, height);
        auto h = _mm_cvtsi32_si128(height);
        _ReadBarrier();
        auto w = _mm_cvtsi32_si128(width);
        double wide = _mm_cvtsi128_si32(w);
        double tall = _mm_cvtsd_f64(_mm_cvtepi32_pd(h));
        double desired = Sqrt_1411CE2F8(2.0 * wide * tall);
        double initialHeight = desired * 0.0;
        Wrap(Text(), true);
        SetSize_1404C3890(Text(), int(desired), int(initialHeight));
        SetToFullHeight_1404FC5D0(Text());
        Dimensions(Text(), width, height);
        if (width < 100 && LineCount_1404FC5A0(Text()) == 2)
        {
            Wrap(Text(), false);
            SizeToContents_1404FC770(Text());
        }
        else
        {
            while (float(width) / height < 2.0f)
            {
                Resize(Text(), width + 1, height);
                SetToFullHeight_1404FC5D0(Text());
                Dimensions(Text(), width, height);
            }
        }
        Dimensions(Text(), width, height);
    }
}
