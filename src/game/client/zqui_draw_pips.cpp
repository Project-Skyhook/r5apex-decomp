// Client UI: draws loading progress pips with optional partial fill.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Rect
{
    int left, top, right, bottom;
    float uv[4];
    int texture;
    float angle;
};
struct Color { byte r, g, b, a; };
struct Surface
{
    struct Methods
    {
        void* slots[13];
        void (*SetColor)(Surface*, Color);
        void* pad[29];
        void (*SetTexture)(Surface*, int);
        void* pad2[138];
        void (*DrawRect)(Surface*, Rect*);
    }* methods;
};
struct LoadingProgress
{
    byte reserved[0x768];
    int texture;
    int unused;
    float fraction;
    byte pad[0x5c];
    int x, y, count, spacing, width, height;
};
struct Variable
{
    byte reserved[0x6c];
    int value;
};
extern "C" Variable* g_AllowPartial_1423328C8;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x14094cfc0 symbol=DrawProgress_14094CFC0 status=cleaned name=DrawProgress subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void DrawProgress_14094CFC0(LoadingProgress* self)
{
    float value = self->fraction;
    float progress = value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
    if (progress >= 0.97f && !g_AllowPartial_1423328C8->value)
        progress = 1;
    g_Surface_14D40B3B0->methods->SetTexture(g_Surface_14D40B3B0, self->texture);
    Rect rect;
    rect.top = self->y;
    rect.bottom = self->y + self->height;
    rect.uv[0] = rect.uv[1] = 0;
    rect.uv[2] = rect.uv[3] = 1;
    rect.texture = -1;
    rect.angle = 0;
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, Color{255, 255, 255, 255});
    int x = self->x;
    for (int i = 0; i < self->count; ++i)
    {
        rect.left = x;
        rect.right = x + self->width;
        rect.uv[0] = 0;
        rect.uv[2] = 0.5f;
        g_Surface_14D40B3B0->methods->DrawRect(g_Surface_14D40B3B0, &rect);
        x += self->spacing + self->width;
    }
    int filled = int(self->count * progress);
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, Color{255, 255, 255, 255});
    x = self->x;
    for (int i = 0; i < filled; ++i)
    {
        rect.left = x;
        rect.right = x + self->width;
        rect.uv[0] = 0.5f;
        rect.uv[2] = 1;
        g_Surface_14D40B3B0->methods->DrawRect(g_Surface_14D40B3B0, &rect);
        x += self->spacing + self->width;
    }
}

