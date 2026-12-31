// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"

namespace
{
struct Surface
{
    struct Methods
    {
        void* pad0[0x140 / 8];
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* pad1[3];
        void (*GetTextureSize)(Surface*, int, int&, int&);
        void* pad2[7];
        int (*CreateTexture)(Surface*, bool);
        void* pad3[35];
        int (*GetFontTall)(Surface*, int);
        void* pad4[3];
        int (*GetCharacterWidth)(Surface*, int, int);
    }* methods;
};
union IconContext { void* context; int width; };
struct HudIcon
{
    byte reserved[0x40];
    char filename[0x40];
    bool fontBased;
    byte pad;
    signed char character;
    int font;
    int texture;
    float u0, v0, u1, v1;
    byte reserved2[4];
    int left, right, top, bottom;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1406f1c10 symbol=InitializeHudIcon_1406F1C10 status=cleaned name=InitializeHudIcon subsys=client_entities
extern "C" DECOMP_NOINLINE void InitializeHudIcon_1406F1C10(IconContext slot, HudIcon* icon)
{
    auto surface = g_Surface_14D40B3B0;
    if (icon->fontBased)
    {
        icon->left = icon->top = 0;
        int width = surface->methods->GetCharacterWidth(surface, icon->font, icon->character);
        surface = g_Surface_14D40B3B0;
        icon->right = width;
        icon->bottom = surface->methods->GetFontTall(surface, icon->font);
        return;
    }
    const int& texture = surface->methods->CreateTexture(surface, false);
    surface = g_Surface_14D40B3B0;
    icon->texture = texture;
    surface->methods->SetTextureFile(surface, icon->texture, icon->filename, 0, false);
    surface = g_Surface_14D40B3B0;
    int height;
    surface->methods->GetTextureSize(surface, icon->texture, slot.width, height);
    icon->u0 = (PointerOps::ThroughCarry(icon)->left + 0.5f) / slot.width;
    icon->v0 = (icon->top + 0.5f) / height;
    _WriteBarrier();
    icon->u1 = (icon->right - 0.5f) / slot.width;
    _WriteBarrier();
    icon->v1 = (icon->bottom - 0.5f) / height;
}
