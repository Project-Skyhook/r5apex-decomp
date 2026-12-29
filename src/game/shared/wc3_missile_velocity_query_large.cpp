// Source Engine game/shared: GetMissileVelocity implementation.
#include "tier0/platform.h"
#include <intrin.h>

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
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

struct Vector
{
    float x, y, z;
};

extern "C" void UpdateVelocity_140D00F10(byte*);
extern "C" __declspec(noalias) void ComputeVelocity_140FCA990(byte*, Vector*, float, float, float*);

// @decomp va=0x140fcaec0 symbol=GetMissileVelocity_140FCAEC0 status=cleaned name=GetMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* GetMissileVelocity_140FCAEC0(byte* self, Vector* result, float first, float second)
{
    if (Resolve(*reinterpret_cast<u32*>(self + 0x24c8)))
    {
        if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
            UpdateVelocity_140D00F10(self);
        *result = *reinterpret_cast<Vector*>(self + 0x3dc);
    }
    else
        ComputeVelocity_140FCA990(self, result, first, second, reinterpret_cast<float*>(self + 0x24f4));
    return result;
}
