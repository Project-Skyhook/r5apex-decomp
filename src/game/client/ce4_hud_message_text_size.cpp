#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CHudMessage::vfunc_15 (HudMessage_GetTextSize).
// ---------------------------------------------------------------------------

namespace
{
struct Surface
{
    struct Methods
    {
        void* slots[88];
        int (*GetFontTall)(Surface*, int);
        void* reserved[110];
        int (*GetTextWidth)(Surface*, int, const wchar_t*);
    }* methods;
};

struct HudMessage
{
    byte reserved[0x4d8];
    int font;
};

extern "C" Surface* g_Surface_14D40B360;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1407284d0 symbol=HudMessage_GetTextSize_1407284D0 status=cleaned name=CHudMessage::vfunc_15 subsys=client_entities
extern "C" DECOMP_NOINLINE void HudMessage_GetTextSize_1407284D0(HudMessage* hud, int& width, int& height, const wchar_t* text)
{
    const int textWidth = g_Surface_14D40B360->methods->GetTextWidth(g_Surface_14D40B360, hud->font, text);
    Surface* surface = g_Surface_14D40B3B0;
    width = textWidth;
    height = surface->methods->GetFontTall(surface, hud->font);
}

