// @decomp-flags /fp:precise
#include <intrin.h>
#include <float.h>
#include "tier0/platform.h"

namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    const char* arg = *args;
    SetText_1404FEE10(label->text, token, &arg, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Clock {
    byte pad[16];
    float now;
};
extern "C" Clock* clock_14171F448;
extern "C" __declspec(noalias) float Floor_141201848(float);
struct String;
extern "C" void Grow_1401C8320(String*, s64);
struct String {
    char* data;
    s64 capacity, grow, length;
    FORCEINLINE const char* Get()
    {
        if (!length)
        {
            length = 1;
            _ReadWriteBarrier();
            if (capacity < 1)
                Grow_1401C8320(this, 1 - capacity);
            if (capacity < 1)
                length = capacity;
            data[0] = 0;
        }
        return data;
    }
};
struct Hud {
    byte pad[32];
    Label* label;
    byte space[8];
    String token;
    float start, end, from, to, last;
};
static FORCEINLINE float Remap(float t, float start, float end, float from, float to)
{
    if (start == end)
        return t - end >= 0 ? to : from;
    float f = (t - start) / (end - start);
    f = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(f), _mm_setzero_ps()), _mm_set_ss(1)));
    return from + (to - from) * f;
}
}

// @decomp va=0x1409729a0 symbol=Hud_Timer_1409729A0 status=cleaned name=HudAutoText::UpdateTimer subsys=hud_and_rui
extern "C" void Hud_Timer_1409729A0(Hud* self)
{
    float value = Remap(clock_14171F448->now, self->start, self->end, self->from, self->to);
    value = Floor_141201848(value * 10 + 0.5f) / 10;
    if (self->last == FLT_MAX || value != self->last)
    {
        auto token = self->token.Get();
        char text[32];
        Format_14047CBE0(text, sizeof(text), "%.1f", value);
        const char* arg = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)text)));
        Update(self->label, token, &arg, 1);
        self->last = value;
    }
}
