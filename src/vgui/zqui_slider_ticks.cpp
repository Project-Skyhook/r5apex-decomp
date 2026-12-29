// VGUI: draws tick marks along a vgui::Slider track.
#include "tier0/platform.h"

namespace
{
struct Slider
{
    struct Methods
    {
        void* slots[63];
        bool (*Enabled)(Slider*);
        void* slots2[197];
        void (*GetTrackRect)(Slider*, int&, int&, int&, int&);
    }* methods;
    byte pad[0x2b8];
    float thumbWidth;
    byte pad2[0x14];
    unsigned tickColor, reserved, highlight, shadow;
    int ticks;
};
struct Surface
{
    struct Methods
    {
        void* slots[13];
        void (*SetColor)(Surface*, unsigned);
        void* slots2[2];
        void (*Fill)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

static FORCEINLINE void DrawTicks(Slider* self, int& top, float spacing, float start, unsigned color, int offset)
{
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
    for (int i = 0; i <= self->ticks; ++i)
    {
        int x = int(i * spacing + start);
        g_Surface_14D40B3B0->methods->Fill(g_Surface_14D40B3B0, x + offset, top + offset, x + offset + 1, top + offset + 5);
    }
}
}

// @decomp va=0x1404ed350 symbol=Slider_DrawTicks_1404ED350 status=cleaned name=vgui::Slider::DrawTicks subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_DrawTicks_1404ED350(Slider* self)
{
    int x, y, width, height;
    self->methods->GetTrackRect(self, x, y, width, height);
    float start = self->thumbWidth * 0.5f;
    float spacing = (width - self->thumbWidth) / self->ticks;
    y += int(self->thumbWidth);
    if (self->methods->Enabled(self))
        DrawTicks(self, y, spacing, start, self->tickColor, 0);
    else
    {
        DrawTicks(self, y, spacing, start, self->highlight, 1);
        DrawTicks(self, y, spacing, start, self->shadow, 0);
    }
}
