// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CMissile::MissileTravelTime implementation.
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

#include <float.h>
extern "C" byte* g_Globals_14D4EC368;
extern "C" byte* g_MissileScale_142339ED8;

// @decomp va=0x140fca2c0 symbol=MissileTravelTime_140FCA2C0 status=cleaned name=CMissile::MissileTravelTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float MissileTravelTime_140FCA2C0(byte* self)
{
    byte* data = *reinterpret_cast<byte**>(self + 0x1228);
    float limit = *reinterpret_cast<float*>(data + 0x684);
    if (!(limit > 0.f))
        limit = FLT_MAX;
    if (self[0x308] != 5 && self[0x2400])
    {
        float rate;
        if (!self[0x24e4])
        {
            Entity* target = Resolve(*reinterpret_cast<u32*>(self + 0x24c8));
            if (!target)
                return limit;
            using IsPlayer = bool (*)(Entity*);
            if (reinterpret_cast<IsPlayer*>(target->methods)[0x2e8 / 8](target) && reinterpret_cast<byte*>(target)[0x6945])
                rate = *reinterpret_cast<float*>(self + 0x24b8);
            else
                rate = *reinterpret_cast<float*>(self + 0x24b4);
        }
        else
            rate = *reinterpret_cast<float*>(self + 0x24b4);
        if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
            UpdateVelocity_140D00F10(self);
        const Vector& v = *reinterpret_cast<Vector*>(self + 0x3dc);
        float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v.x*v.x + v.y*v.y + v.z*v.z)));
        rate *= *reinterpret_cast<float*>(g_MissileScale_142339ED8 + 0x68);
        float remaining = rate != 0.f ? speed / rate : 0.f;
        return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(remaining), _mm_set_ss(limit)));
    }
    else
    {
        int tick = *reinterpret_cast<int*>(self + 0xc4);
        float finish = tick == -1 ? -1.f : tick * *reinterpret_cast<float*>(g_Globals_14D4EC368 + 0x44);
        float remaining = finish - *reinterpret_cast<float*>(g_Globals_14D4EC368 + 0x10);
        return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(remaining), _mm_set_ss(limit)));
    }
}
