// @decomp-flags /fp:precise
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Panel;
struct Panels
{
    struct Methods
    {
        void* slots[78];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, id);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
struct Value { float x, y, z, w; };
struct Animation
{
    s64 target;
    u16 event, variable;
    bool started;
    Value from, to;
    int curve;
    float parameter, start, end;
    byte pad[8];
};
struct Controller
{
    byte pad[0x27c];
    float time;
    byte gap[32];
    Animation* data;
    s64 capacity, grow;
    int count;
};
struct Random
{
    struct Methods
    {
        void* gap[2];
        float (*Uniform)(Random*, float, float);
    }* methods;
};
extern "C" Random random_141739BF8;
extern "C" float Sqrt_141203A58(float);
extern "C" double Cos_141200A70(double);
extern "C" double Sin_141202DF0(double);
extern "C" Value* Read_1404887C0(Controller*, Value*, Animation*, Panel*, u16);
extern "C" void Write_140489000(Controller*, Animation*, Panel*, u16, const Value*);

static FORCEINLINE float Curve(float t, int curve, float parameter)
{
    const double pi = 3.141592653589793;
    switch (curve)
    {
    case 1:
        t *= t;
        break;
    case 2:
        t = Sqrt_141203A58(t);
        break;
    case 5:
        t = (3.f - 2.f * t) * (t * t);
        break;
    case 3:
        t = float(Cos_141200A70(2.f * t * pi * parameter) * 0.5 + 0.5);
        break;
    case 4:
        t = parameter > random_141739BF8.methods->Uniform(&random_141739BF8, 0.f, 1.f) ? 1.f : 0.f;
        break;
    case 6:
        if (t < .33f)
            t = float(1.0 - Sin_141202DF0(t * pi / .33f));
        else if (t < .67f)
            t = float((1.0 - Sin_141202DF0((t - .33f) * pi / .34f)) * 0.5 + 0.5);
        else
            t = float((1.0 - Sin_141202DF0((t - .67f) * pi / (1.f - .67f))) * .2f + .8f);
        break;
    }
    return t;
}
}

// @decomp va=0x140487110 symbol=Animation_Update_140487110 status=cleaned name=vgui::AnimationController::UpdateActiveAnimations subsys=vgui_and_input
extern "C" void Animation_Update_140487110(Controller* self, bool force)
{
    for (int i = 0; i < self->count; ++i)
    {
        Animation& anim = self->data[i];
        if (anim.start > self->time && !force)
            continue;
        if (Resolve(anim.target))
        {
            if (!anim.started && !force)
            {
                Value initial;
                anim.from = *Read_1404887C0(self, &initial, &anim, Resolve(anim.target), anim.variable);
                anim.started = true;
            }
            Value value;
            if (self->time >= anim.end || force)
            {
                value = anim.to;
            }
            else
            {
                float t = Curve((self->time - anim.start) / (anim.end - anim.start), anim.curve, anim.parameter);
                value = {
                    anim.from.x + (anim.to.x - anim.from.x) * t,
                    anim.from.y + (anim.to.y - anim.from.y) * t,
                    anim.from.z + (anim.to.z - anim.from.z) * t,
                    anim.from.w + (anim.to.w - anim.from.w) * t
                };
            }
            Write_140489000(self, &anim, Resolve(anim.target), anim.variable, &value);
            if (!(self->time >= anim.end || force))
                continue;
        }
        int n = self->count;
        s64 move = n - i - 1;
        if (move > 0)
        {
            memmove(&self->data[i], &self->data[i + 1], move * sizeof(Animation));
            n = self->count;
        }
        --i;
        self->count = n - 1;
    }
}
