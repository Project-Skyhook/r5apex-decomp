// @decomp-ltcg
#include "game/shared/grapple_movement.h"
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
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        return entry.serial == handle >> 16 ? entry.entity : nullptr;
    }
    return nullptr;
}

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(GrappleMovement::g_Global_14D4EC368->flags + 32 + index, 0x200);
}

using GrappleMovement::CMoveData;
using GrappleMovement::CBaseEntity;

static DECOMP_NOINLINE bool Func_140F9DCF0(CMoveData* md, void* trace, CBaseEntity* entity, u64 target, u64 reserved, u64 offset)
{
    return GrappleMovement::Simulate(md, trace, entity, target, reserved, offset);
}

struct GrappleTrace
{
    byte pad[0x18];
    float distance, startFraction, endFraction;
    u32 reserved;
    const char* name;
    u64 pad30;
    const char* tags[4];
};

extern "C" void ZeroMemory_14119FFD0(void*, int, size_t);
extern "C" byte* g_GrappleConfig_142342238;
extern "C" Vector g_GrappleOffset_167215060;

}

// @decomp va=0x141030fa0 size=282 symbol=UpdateTitanGrapple_141030FA0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateTitanGrapple_141030FA0(byte* self)
{
    if (!self[0x6b68])
        return;
    GrappleTrace trace;
    ZeroMemory_14119FFD0(&trace, 0, sizeof(trace));
    trace.startFraction = trace.endFraction = *reinterpret_cast<float*>(g_GrappleConfig_142342238 + 0x68);
    trace.distance = 100.f;
    trace.name = "";
    trace.tags[0] = "";
    trace.tags[1] = "";
    trace.tags[2] = "";
    trace.tags[3] = "";
    Vector offset = g_GrappleOffset_167215060;
    Entity* target = Resolve(*reinterpret_cast<u32*>(self + 0x6ae0));
    bool active = Func_140F9DCF0(reinterpret_cast<CMoveData*>(self + 0x6ae8), &trace,
        reinterpret_cast<CBaseEntity*>(self), reinterpret_cast<u64>(target), 0, reinterpret_cast<u64>(&offset));
    if (self[0x6b68] != active)
    {
        MarkChanged(self);
        self[0x6b68] = active;
    }
}
