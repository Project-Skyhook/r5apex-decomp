// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Variable
{
    struct Slot { Object* data; u64 extra; };
    union { void* methods; Slot slots[4]; };
};
struct Slider
{
    byte pad[0x150];
    Object* listeners[2];
    byte gap[0x2d3 - 0x160];
    bool silent;
    byte gap2[0x2e8 - 0x2d4];
    Object* track;
    byte pad2[32];
    bool inverted;
    byte gap3[7];
    float minimum, maximum, value, step;
    bool snap;
    byte pad3[7];
    Variable* variable;
    u64 reserved;
    const char* name;
    u64 capacity, grow, length;
};
extern "C" byte empty_1423323C0[];
extern "C" int slot_14D4DCF8C;
extern "C" Object* g_Surface_14D40B3B0;
extern "C" Object* g_Engine_14D415040;
extern "C" size_t FormatCount_32(char*, const char*, ...);
extern "C" void SetFloat_140938730(void*, Object*, const char*, float);
extern "C" void Hud_SliderText_14094FF80(Slider*, float);
}

// @decomp va=0x14094dd90 symbol=SetSliderValue_14094DD90 status=cleaned name=HudSlider::SetValue subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetSliderValue_14094DD90(Slider* self, float value, bool force)
{
    if (self->snap && self->step != 0)
        value = float(int(value / self->step + 0.5)) * self->step;
    float maximum = self->maximum;
    float upper;
    if (value < maximum)
    {
        upper = value;
        _ReadWriteBarrier();
    }
    else
        upper = maximum;
    value = upper > self->minimum
        ? (value < maximum ? value : maximum) : self->minimum;
    if (!force)
    {
        if (value == self->value)
            return;
        if (!self->silent)
            Call<0x338, void>(g_Surface_14D40B3B0, "UI_Menu_Accept");
    }
    bool changed = self->value != value;
    if (changed)
    {
        if (!force && self->length && _mm_cvtsi128_si64(_mm_cvtsi64_si128(self->length)) != 1)
        {
            char text[32];
            FormatCount_32(text, "%f", value);
            const char* name = "";
            if (self->length) name = self->name;
            Call<0x278, void>(g_Engine_14D415040, name, text);
        }
        else
            self->value = value;
    }
    float progress = (self->value - self->minimum) / (self->maximum - self->minimum);
    if (self->inverted)
        progress = 1.0f - progress;
    if (self->track)
    {
        if (Call<0x630, bool>(self->track))
            Call<0x778, void>(self->track, progress);
        else if (Call<0x658, bool>(self->track))
            SetFloat_140938730(reinterpret_cast<byte*>(self->track) + 0x280, self->track, "progress", progress);
    }
    Variable* variable = self->variable;
    if (variable && variable->methods != empty_1423323C0)
        Call<0x10, void>(variable->slots[slot_14D4DCF8C].data, self->value);
    Hud_SliderText_14094FF80(self, progress);
    if (changed)
    {
        for (int i = 0; i < 2; ++i)
            if (self->listeners[i])
                Call<8, void>(self->listeners[i], 3);
    }
}
