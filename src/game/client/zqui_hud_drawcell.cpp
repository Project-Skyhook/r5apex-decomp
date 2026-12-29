// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Setting { byte pad[0x68]; float value; };
struct Globals { byte pad[16]; float time; };
struct Offset { float x, y; };
struct Panel
{
    byte pad[0x1490];
    float amounts[5];
    float alpha[5];
    bool fixedAlpha[5];
    byte gap[3];
    float size[5];
    bool fixedSize[5];
    byte spare[3];
    Offset offsets[5];
};
extern "C" Setting* duration_142334F88;
extern "C" Setting* pulse_142336888;
extern "C" Setting* expand_1423363F8;
extern "C" Setting* boost_142334B48;
extern "C" Globals* globals_14171F448;
extern "C" float Pow_1411C57C0(float, float);
extern "C" void Draw_1409682C0(void*, int, int, float, float, float, float);
static FORCEINLINE float Clamp(float n)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(n), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}
}

// @decomp va=0x1409683E0 symbol=Hud_DrawCell_1409683E0 status=cleaned name=HudPanel::DrawCell subsys=hud_and_rui
extern "C" void Hud_DrawCell_1409683E0(void* target, Panel* self, int index, int column, int row, float start, float progress, float delay, float weight, float base)
{
    float alpha = Clamp(progress * 5.0f) * weight;
    if (self->fixedAlpha[index])
        alpha = self->alpha[index];
    double left = 1.0 - progress;
    int dx = 1 - column;
    int dy = 2 - row;
    double amount = left >= 0.0 ? left > 1.0 ? 1.0 : left : 0.0;
    float curve = Pow_1411C57C0(float(amount), 6.0f);
    float x = float(dx * curve * 0.5 + 0.5) + self->offsets[index].x;
    float y = float(dy * curve * 0.5 + 0.5) + self->offsets[index].y;
    float remaining = duration_142334F88->value - delay + start - globals_14171F448->time;
    float size = float(Clamp(remaining) * pulse_142336888->value + expand_1423363F8->value * left);
    size += Clamp(self->amounts[index] / 1000.0f) * boost_142334B48->value;
    size += base;
    if (self->fixedSize[index])
        size = self->size[index];
    Draw_1409682C0(target, column, row, 1.0f - alpha, size, x, y);
}
