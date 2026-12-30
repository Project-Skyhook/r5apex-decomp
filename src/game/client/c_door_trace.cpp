// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Slot
{
    u8* entity;
    u32 serial;
    u8 reserved[20];
};
struct Globals
{
    u8 pad[0x10];
    float curtime;
    u8 gap[0x30];
    float interval;
};
extern "C" Slot g_ClientEntList_141F33F58[];
extern "C" Globals* g_pClientGlobals_14171F448;
extern "C" void Anim_UpdateAbsOrigin_140620060(u8*);
extern "C" float EvaluateDoorMotion_1407F4740(const void*, float, float*, float*);

static FORCEINLINE bool CheckParents(u8* entity)
{
    while (entity)
    {
        if (u8(*reinterpret_cast<u32*>(entity + 0x394) >> 7) & 1)
            return true;
        if (u8(*reinterpret_cast<u32*>(entity + 0x480) >> 17) & 1)
            return true;
        u32 handle = *reinterpret_cast<u32*>(entity + 0x118);
        if (handle == ~0u)
            return false;
        const auto& slot = g_ClientEntList_141F33F58[u16(handle)];
        entity = slot.serial == (handle >> 16) ? slot.entity : nullptr;
        _ReadWriteBarrier();
    }
    return false;
}
}

// @decomp va=0x14080f240 symbol=Client_ShouldSkipTrace_14080F240 status=cleaned name=Client_ShouldSkipTrace subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_ShouldSkipTrace_14080F240(u8* self, u8* other)
{
    if (!self || !*reinterpret_cast<int*>(self + 0x38))
        return true;
    Anim_UpdateAbsOrigin_140620060(other);
    using Test = bool (*)(u8*, void*);
    if (!(*reinterpret_cast<Test**>(self))[0x660 / 8](self, other + 0x140))
        return false;
    if (self[0x58] & 1)
        return false;
    if (!CheckParents(self))
        return false;

    using Query = bool (*)(u8*);
    auto* renderable = self + 0x10;
    if (!(*reinterpret_cast<Query**>(renderable))[0x160 / 8](renderable))
        return true;
    int tick = *reinterpret_cast<int*>(self + 0x50c);
    if (tick == -1 || float(tick) * g_pClientGlobals_14171F448->interval == -1.0f)
        return true;
    float angle = EvaluateDoorMotion_1407F4740(self, g_pClientGlobals_14171F448->curtime + 100000.0f, nullptr, nullptr);
    return angle * 57.2957763671875f == *reinterpret_cast<float*>(self + 0x1374);
}
