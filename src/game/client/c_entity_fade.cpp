#include "tier0/platform.h"

namespace
{
struct RenderSlot
{
    u32 pad : 5;
    u32 flags : 4;
    u32 rest : 23;
    int reserved;
    float start;
    float duration;
};
struct RenderList
{
    byte pad[0xa2c40];
    RenderSlot slots[0x10000];
};
struct FadeState
{
    byte pad[0x421];
    byte transition;
    byte gap[0xf];
    byte mode;
    byte reserved[0x722 - 0x432];
    u16 index;
    byte pad724[0x800 - 0x724];
    byte list[0x12e0 - 0x800];
    bool pending;
    byte tail[0x12f8 - 0x12e1];
    void* entry;
};
struct Globals
{
    byte pad[16];
    float time;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" RenderList g_RenderList_16434FF20;
extern "C" void UpdateRenderSlot_1405C5430(RenderSlot*, int, float, float);
extern "C" void Remove_1409045F0(void*, void*, int, int, bool, bool);

static FORCEINLINE void Release(byte* self)
{
    using Fn = void (*)(void*);
    (*reinterpret_cast<Fn**>(self - 8))[2](self - 8);
}
}

// @decomp va=0x1407ed980 symbol=UpdateFadingEntity_1407ED980 status=cleaned name=UpdateFadingEntity subsys=animation
extern "C" DECOMP_NOINLINE void UpdateFadingEntity_1407ED980(FadeState* self)
{
    if (self->pending)
    {
        Release(reinterpret_cast<byte*>(self));
        return;
    }

    if (self->mode != 4)
    {
        const u16 slotIndex = self->index;
        self->mode = 4;
        g_RenderList_16434FF20.slots[slotIndex].flags = 4;
    }

    Globals* globals = g_Globals_14171F448;
    if (self->transition != 6)
    {
        float time = globals->time;
        self->transition = 6;
        UpdateRenderSlot_1405C5430(&g_RenderList_16434FF20.slots[self->index], 6, time, 0.0f);
    }

    const RenderSlot& slot = g_RenderList_16434FF20.slots[self->index];
    float now = globals->time;
    if (now > slot.start + slot.duration)
    {
        void*& entry = self->entry;
        if (entry)
        {
            Remove_1409045F0(self->list, entry, 0, 0, true, false);
            entry = nullptr;
        }
        Release(reinterpret_cast<byte*>(self));
        return;
    }
    using Think = void (*)(void*, float);
    byte* owner = reinterpret_cast<byte*>(self) - 0x20;
    (*reinterpret_cast<Think**>(owner))[0x3a0 / 8](owner, now + 1.0f);
}

// @decomp va=0x14063c8a0 symbol=UpdateClientFadeTime_14063C8A0 status=cleaned name=UpdateClientFadeTime subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClientFadeTime_14063C8A0(FadeState* self)
{
    if (self->mode != 4)
    {
        const u16 slotIndex = self->index;
        self->mode = 4;
        g_RenderList_16434FF20.slots[slotIndex].flags = 4;
    }

    Globals* globals = g_Globals_14171F448;
    if (self->transition != 6)
    {
        float time = globals->time;
        self->transition = 6;
        UpdateRenderSlot_1405C5430(&g_RenderList_16434FF20.slots[self->index], 6, time, 0.0f);
    }

    const RenderSlot& slot = g_RenderList_16434FF20.slots[self->index];
    float now = globals->time;
    if (now > slot.start + slot.duration)
    {
        Release(reinterpret_cast<byte*>(self));
        return;
    }
    using Think = void (*)(void*, float);
    byte* owner = reinterpret_cast<byte*>(self) - 0x20;
    (*reinterpret_cast<Think**>(owner))[0x3a0 / 8](owner, now + 1.0f);
}
