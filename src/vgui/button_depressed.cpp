#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Surface
{
    struct Methods
    {
        void* pad[103];
        void (*PlaySound)(Surface*, const char*);
    }* methods;
};
struct SoundName { byte reserved[8]; u16 page, offset; };
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" SoundName* g_Names_1641E4FB8;
extern "C" char** g_Pages_1641E4FF0;

struct Listener
{
    struct Methods
    {
        void* pad;
        void (*SetState)(Listener*, int);
    }* methods;
};
struct Button
{
    struct Methods
    {
        void* pad[72];
        void (*Invalidate)(Button*, bool, int);
        void* pad248[212];
        void (*Change)(Button*);
        void* pad8F0[14];
        void (*Update)(Button*);
    }* methods;
    byte pad08[0x148];
    Listener* listeners[2];
    byte pad160[0x1c0];
    u16 flags;
    byte pad322[0x4e];
    u16 depressed;
    u16 released;
    u16 sound;
};

static FORCEINLINE void Play(u16 id)
{
    if (id == 0xffff)
        return;
    auto surface = g_Surface_14D40B3B0;
    const auto& name = g_Names_1641E4FB8[id];
    const char* sound = g_Pages_1641E4FF0[name.page] + (size_t(name.offset) + 0x12);
    auto m = surface->methods;
    _ReadBarrier();
    m->PlaySound(surface, sound);
}
}

// @decomp va=0x140497d60 symbol=Button_SetDepressed status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_SetDepressed(Button* self, bool value)
{
    if (bool(self->flags & 1) == value)
        return;
    static_cast<volatile Button*>(self)->flags = value ? self->flags | 1 : self->flags & ~1;

    static_cast<volatile Button*>(self)->methods->Change(self);
    self->methods->Invalidate(self, false, 0);
    if (value)
        Play(self->depressed);
}

// @decomp va=0x140497e40 symbol=Button_PlaySound status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_PlaySound(Button* self)
{
    Play(self->sound);
}

// @decomp va=0x140497e90 symbol=Button_UpdateSound status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_UpdateSound(Button* self)
{
    self->methods->Update(self);
    for (int i = 0; i < 2; ++i)
    {
        auto listener = self->listeners[i];
        if (listener)
            listener->methods->SetState(listener, 2);
    }
    Play(self->sound);
}
