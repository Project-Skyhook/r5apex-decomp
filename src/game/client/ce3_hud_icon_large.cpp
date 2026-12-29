#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DrawIcon.
// ---------------------------------------------------------------------------

namespace
{
struct Icon
{
    byte name[128];
    bool useFont;
    byte reserved;
    char glyph;
    unsigned font;
    int texture;
    float u0, v0, u1, v1;
};
struct Surface
{
    struct Methods
    {
        void* unused0[13];
        void (*SetColor)(Surface*, unsigned);
        void* unused1[8];
        void (*SetFont)(Surface*, unsigned);
        void* unused2;
        void (*SetTextColor)(Surface*, unsigned);
        void* unused3;
        void (*SetTextPos)(Surface*, int, int);
        void* unused4[8];
        void (*DrawChar)(Surface*, int);
        void* unused5[7];
        void (*SetTexture)(Surface*, int);
        void* unused6[84];
        void (*DrawSubRect)(Surface*, int, int, int, int, float, float, float, float);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1406f1580 symbol=DrawIcon_1406F1580 status=cleaned name=DrawIcon subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawIcon_1406F1580(const Icon* icon, int x, int y, int w, int h, const unsigned& color)
{
    if (icon->useFont)
    {
        g_Surface_14D40B3B0->methods->SetFont(g_Surface_14D40B3B0, icon->font);
        g_Surface_14D40B3B0->methods->SetTextColor(g_Surface_14D40B3B0, color);
        g_Surface_14D40B3B0->methods->SetTextPos(g_Surface_14D40B3B0, x, y);
        g_Surface_14D40B3B0->methods->DrawChar(g_Surface_14D40B3B0, icon->glyph);
    }
    else if (icon->texture != -1)
    {
        g_Surface_14D40B3B0->methods->SetTexture(g_Surface_14D40B3B0, icon->texture);
        g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
        g_Surface_14D40B3B0->methods->DrawSubRect(g_Surface_14D40B3B0, x, y, x + w, y + h,
            icon->u0, icon->v0, icon->u1, icon->v1);
    }
}
