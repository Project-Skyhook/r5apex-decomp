#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle))) != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        return entry.serial == handle >> 16 ? entry.entity : nullptr;
    }
    return nullptr;
}

struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" Vector* NpcEyePosition_140E9B940(byte*, Vector*);
extern "C" void FireGrapple_140F97770(byte*, const Vector*, const Vector*);
extern "C" void DispatchByPhase_14103EAB0(byte*, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

}

// @decomp va=0x141031120 size=252 symbol=StartTitanGrapple_141031120 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool StartTitanGrapple_141031120(byte* self, const Vector* target)
{
    if (self[0x6b68])
        return false;

    MarkChanged(self);
    self[0x6b68] = 1;
    Vector position;
    FireGrapple_140F97770(self + 0x6ae8, NpcEyePosition_140E9B940(self, &position), target);
    DispatchByPhase_14103EAB0(self, "Pilot_Grapple_Fire");
    byte* owner = reinterpret_cast<byte*>(Resolve(*reinterpret_cast<u32*>(self + 0x6ae0)));
    int& state = *reinterpret_cast<int*>(owner + 0x4c4);
    if (state != 7)
    {
        MarkChanged(owner);
        state = 7;
    }
    return true;
}
