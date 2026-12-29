#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CMessageCharsPanel::vfunc_240 (MessageCharsPanel_GetTextSize).
// ---------------------------------------------------------------------------

namespace
{
struct MessagePanel
{
    struct Methods
    {
        void* slots[26];
        unsigned (*GetScheme)(MessagePanel*);
    }* methods;
};

struct Scheme
{
    struct Methods
    {
        void* slots[3];
        unsigned (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, unsigned);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[88];
        int (*GetFontTall)(Surface*, unsigned);
        void* reserved[110];
        int (*GetTextWidth)(Surface*, unsigned, const wchar_t*);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" Surface* g_TextSurface_14D40B360;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x14074e5d0 symbol=MessageCharsPanel_GetTextSize_14074E5D0 status=cleaned name=CMessageCharsPanel::vfunc_240 subsys=client_entities
extern "C" DECOMP_NOINLINE void MessageCharsPanel_GetTextSize_14074E5D0(MessagePanel* panel, unsigned font, int& width, int& height, const wchar_t* text)
{
    if (!font)
    {
        SchemeManager* manager = g_SchemeManager_14D40B3A8;
        Scheme* scheme = manager->methods->GetScheme(manager, panel->methods->GetScheme(panel));
        font = scheme->methods->GetFont(scheme, "Default", false);
    }

    const int textWidth = g_TextSurface_14D40B360->methods->GetTextWidth(g_TextSurface_14D40B360, font, text);
    Surface* surface = g_Surface_14D40B3B0;
    width = textWidth;
    height = surface->methods->GetFontTall(surface, font);
}

