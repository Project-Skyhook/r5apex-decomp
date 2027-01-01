// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>
#include "tier0/index_bits.h"

namespace
{
struct Change { float current, previous, start, duration; };
struct Panel
{
    struct Methods
    {
        void* (*GetVPanel)(Panel*);
        void* reserved[76];
        void (*SetPaintBackgroundEnabled)(Panel*, bool);
    }* methods;
    byte pad[0xe4 - 8];
    u32 color;
    byte pad2[0x2ac - 0xe8];
    int mode;
    byte pad2b0[4];
    float duration;
    byte pad3[0x2cd - 0x2b8];
    bool custom;
    byte pad4[0x2f0 - 0x2ce];
    float value, previous, start;
    byte pad5[0x314 - 0x2fc];
    Change history[10];
    int next;
};
static_assert(offsetof(Panel, history) == 0x314, "HUD bar change history");
static_assert(offsetof(Panel, next) == 0x3b4, "HUD bar history index");

struct Panels
{
    struct Methods
    {
        void* pad[12];
        void (*GetSize)(Panels*, void*, int*, int*);
    }* methods;
};
struct Globals { byte pad[16]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" Panels* g_Panels_14D40B358;
extern "C" float GetHudFraction_140978C10(Panel*);
extern "C" void PaintCustom_140979150(Panel*);
extern "C" void PaintBar_140977AC0(Panel*, float, float, float, bool);

static FORCEINLINE float Progress(float time, float start, float duration)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss((time - start) / duration), _mm_set_ss(1.0f)));
}
}

// @decomp va=0x140978320 symbol=PaintHudBar_140978320 status=cleaned name=PaintHudBar subsys=hud_and_rui
extern "C" void PaintHudBar_140978320(Panel* self)
{
    self->methods->SetPaintBackgroundEnabled(self, u8(IndexOps::ThroughCarry(self->color) >> 24) != 0);
    if (self->custom)
    {
        PaintCustom_140979150(self);
        return;
    }
    int wide, tall;
    Panels* panels = g_Panels_14D40B358;
    panels->methods->GetSize(panels, self->methods->GetVPanel(self), &wide, &tall);
    const float fraction = GetHudFraction_140978C10(self);
    Globals* globals = g_Globals_14171F448;
    float end = fraction;

    // Keep a fading trail of the last ten changes larger than one percent.
    if (fraction != self->value && float(fabs(double(fraction - self->value))) > 0.01f)
    {
        Change& item = self->history[self->next];
        item.duration = self->duration * 2.0f;
        item.start = globals->time;
        item.current = fraction;
        item.previous = self->value;
        self->next = (self->next + 1) % 10;
    }
    float alpha = 1.0f;
    switch (self->mode)
    {
    case 1:
        if (fraction != self->value)
        {
            self->previous = self->value;
            self->start = globals->time;
        }
        end = self->previous + Progress(globals->time, self->start, self->duration) * (fraction - self->previous);
        break;
    case 2:
    case 3:
        if (fraction != self->value)
        {
            self->previous = self->value;
            self->start = globals->time;
        }
        end = self->previous;
        alpha = 1.0f - Progress(globals->time, self->start, self->duration);
        break;
    }
    PaintBar_140977AC0(self, fraction, end, alpha, false);
    for (int i = 0; i < 10; ++i)
    {
        const Change& item = self->history[i];
        const Globals* frame = g_Globals_14171F448;
        if (item.duration != 0.0f && !(frame->time > item.start + item.duration))
        {
            float fade = 1.0f - Progress(frame->time, item.start, item.duration);
            PaintBar_140977AC0(self, item.current, item.previous, fade, true);
        }
    }
    self->value = fraction;
}
