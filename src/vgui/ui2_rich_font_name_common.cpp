// Source Engine vgui: vgui::RichTextCommon::SetRichFontByName implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[160];
        u16 (*GetFont)(Surface*, const char*);
    }* methods;
};

struct RichText
{
    struct Methods
    {
        void* reserved[245];
        void (*SetFont)(RichText*, u16);
    }* methods;
};
}

extern "C" Surface* g_Surface_14D40B3B0;

// @decomp va=0x1404dee70 symbol=SetRichFontByName_1404DEE70 status=cleaned name=vgui::RichTextCommon::SetRichFontByName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetRichFontByName_1404DEE70(RichText* text, const char* name)
{
    Surface* surface = g_Surface_14D40B3B0;
    auto* surfaceMethods = surface->methods;
    _ReadBarrier();
    const auto* methods = text->methods;
    const u16 font = surfaceMethods->GetFont(surface, name);
    methods->SetFont(text, font);
}
