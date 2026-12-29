// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>
#include <string.h>
#include <math.h>
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
struct Setting
{
    byte pad[0x58];
    const char* text;
    u64 capacity;
    float number;
};
struct Variable
{
    void* methods;
    struct Slot { Setting* data; u64 extra; } slots[4];
};
struct String
{
    const char* data;
    u64 capacity, grow, length;
    FORCEINLINE const char* Get() const
    {
        const char* text = "";
        if (length)
            text = data;
        return text;
    }
};
struct Option { String label, value; u64 flags; };
struct Grid
{
    byte pad[0x150];
    Object* listeners[2];
    byte gap[0x4a8 - 0x160];
    int selected;
    byte pad2[0x518 - 0x4ac];
    Variable* variable;
    String name;
    byte player;
    byte padding[7];
    Option* options;
    u64 capacity, grow;
    int count;
};
extern "C" byte g_Empty_1423323C0[];
extern "C" int g_Slot_14D4DCF8C;
extern "C" Object* g_Engine_14D415040;
extern "C" double Number_1411B2F0C(const char*);
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" void Select_140948CB0(Grid*, int);
}

// @decomp va=0x1409495a0 symbol=GridReadValue_1409495A0 status=cleaned name=GridButton::ReadValue subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void GridReadValue_1409495A0(Grid* self)
{
    auto* variable = self->variable;
    if (variable && variable->methods != g_Empty_1423323C0)
    {
        auto* data = variable->slots[g_Slot_14D4DCF8C].data;
        const char* text = data->text;
        float number = data->number;
        self->selected = 0;
        float best = FLT_MAX;
        for (int i = 0; i < self->count; ++i)
        {
            if (!strcmp(self->options[i].value.Get(), text))
            {
                self->selected = i;
                break;
            }
            float value = float(Number_1411B2F0C(self->options[i].value.Get()));
            if (number != 0 || value != 0)
            {
                float error = float(fabs(double(value - number)));
                if (error < best)
                {
                    best = error;
                    self->selected = i;
                }
            }
            else if (!number && !value && Find_14119E548(self->options[i].value.Get(), text))
            {
                best = 0;
                self->selected = i;
            }
        }
    }
    if (!self->name.length || _mm_cvtsi128_si64(_mm_cvtsi64_si128(self->name.length)) == 1 || Call<0x260, bool>(g_Engine_14D415040))
        return;
    auto* text = Call<0x310, const char*>(g_Engine_14D415040, self->player, self->name.Get(), true);
    if (!text)
        return Select_140948CB0(self, 0);
    for (int i = 0; i < self->count; ++i)
    {
        if (!strcmp(self->options[i].value.Get(), text))
        {
            if (self->selected != i)
            {
                self->selected = i;
                for (int j = 0; j < 2; ++j)
                    if (self->listeners[j])
                        Call<8, void>(self->listeners[j], 3);
            }
            return;
        }
    }
}
