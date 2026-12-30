// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StatueProp
{
    byte pad[0x20];
    int entity;
    byte gap[0x37c - 0x24];
    unsigned flags;
    byte gap1[0xa16 - 0x380];
    bool active;
    byte gap2[0x12f2 - 0xa17];
    bool enabled;
    int sound;
    int previous;
    byte reserved;
    bool playing;
    const char* name;
};
struct Entity
{
    struct Table { void* pad[116]; void (*SetTime)(Entity*, float); }* methods;
};
struct SoundSystem
{
    struct Table { void* pad[13]; bool (*Lookup)(SoundSystem*, int, const char**); }* methods;
};
extern "C" SoundSystem* g_Sound_14D415038;
extern "C" int g_nSoundMode_1655B9644, g_nSoundEnt_1655B9660;
extern "C" void SetName_14095B420(const char*);
extern "C" void Dispatch_140956660(int);
extern "C" void OnDataChanged_14061DF10(StatueProp*, int);
}

// @decomp va=0x1406484b0 symbol=StatueDataChanged_1406484B0 status=cleaned name=StatueDataChanged subsys=client_entities
extern "C" DECOMP_NOINLINE void StatueDataChanged_1406484B0(StatueProp* self, s32 mode)
{
    if (self->previous != self->sound)
    {
        self->previous = self->sound;
        if (self->sound > 0)
            g_Sound_14D415038->methods->Lookup(g_Sound_14D415038, self->sound, &self->name);
    }
    if (self->name)
    {
        if (self->playing)
        {
            if (!self->enabled)
            {
                g_nSoundMode_1655B9644 = 3;
                _WriteBarrier();
                g_nSoundEnt_1655B9660 = self->entity;
                SetName_14095B420(self->name);
                Dispatch_140956660(2);
                self->playing = false;
            }
        }
        else if (self->enabled)
        {
            SetName_14095B420(self->name);
            static_cast<volatile int&>(g_nSoundMode_1655B9644) = 3;
            g_nSoundEnt_1655B9660 = static_cast<volatile int&>(self->entity);
            Dispatch_140956660(1);
            self->playing = true;
        }
    }
    OnDataChanged_14061DF10(self, mode);
    bool flag = self->active && !(u8(self->flags >> 2) & 1);
    Entity* outer = reinterpret_cast<Entity*>(reinterpret_cast<u8*>(self) - 0x18);
    outer->methods->SetTime(outer, static_cast<float>(flag ? -1293 : -1));
}
