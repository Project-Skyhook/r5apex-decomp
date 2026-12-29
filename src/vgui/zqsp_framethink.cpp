#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Input_14D40B3B8;
extern "C" Object* Manager_14D40B358;
struct Frame
{
    void** methods;
    byte pad[0x204 - 8];
    float alpha;
    byte gap[0x378 - 0x208];
    float duration;
    byte rest[0x39c - 0x37c];
    byte unused : 2;
    byte active : 1;
    byte spare : 3;
    byte opening : 1;
    byte closing : 1;
    byte reserved : 1;
    byte noFade : 1;
    byte other : 3;
    byte changed : 1;
};
extern "C" void BaseThink_1404C6A70(Frame*);
extern "C" void Close_1404A7580(Frame*);
extern "C" void* Animations_1404847A0();
extern "C" void Animate_140487790(void*, Frame*, const char*, float, float, float, int, float);
extern "C" void Activate_1404A5640(Frame*, bool);
}

// @decomp va=0x1404a5470 symbol=FrameThink_1404A5470 status=cleaned name=Frame::OnThink subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameThink_1404A5470(Frame* self)
{
    BaseThink_1404C6A70(self);
    if (Call<0x138, bool>(self))
    {
        float duration = self->duration;
        if (duration > 0.f && !self->noFade)
        {
            if (self->closing)
            {
                if (int(self->alpha) < 1)
                    Close_1404A7580(self);
            }
            else if (!self->opening)
            {
                self->opening = true;
                self->alpha = 0.f;
                Animate_140487790(Animations_1404847A0(), self, "alpha", 255.f, 0.f, duration, 0, 0.f);
            }
        }
    }
    bool active = false;
    if (Input_14D40B3B8)
    {
        void* focus = Call<0x20, void*>(Input_14D40B3B8);
        if (focus)
        {
            auto* manager = Manager_14D40B358;
            auto** methods = manager->methods;
            using HasParent = bool (*)(Object*, void*, void*);
            if (reinterpret_cast<HasParent>(methods[0x150 / 8])(manager, focus, Call<0, void*>(self)))
            {
                if (!Call<0xa8, void*>(Input_14D40B3B8) ||
                    Call<0xa8, void*>(Input_14D40B3B8) == Call<0, void*>(self))
                    active = true;
            }
        }
    }
    if (active != self->active)
    {
        if (!self->changed)
            self->changed = true;
        else
        {
            self->active = active;
            self->changed = false;
            Activate_1404A5640(self, self->active);
        }
    }
    else
        self->changed = false;
}
