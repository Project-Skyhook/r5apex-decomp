// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerWeaponImpact
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


struct Vector { float x, y, z; };
struct alignas(16) Effect
{
    Vector origin, start, normal;
    float padding[3];
    unsigned flags;
    unsigned entity, source;
    float scale;
    int value[2];
    int color[2];
    byte attachment;
    int params[2];
    int count;
    int extra[2];
    int effect;
    byte enabled;
    int index;
    byte unused[12];
    byte custom;
    byte tail[12];
};
struct Trace
{
    Vector start;
    float pad;
    Vector end;
    float pad2;
    Vector normal;
    byte reserved[28];
    byte surface;
    byte spare[11];
    int kind;
    byte extra[8];
    Weapon* target;
    int part;
};
extern "C" void DispatchTempEffect_140E1EEB0(const char*, const Effect*, u64);
extern "C" bool IsSpecial_140F924A0(Weapon*, Weapon*, int, int, int);

// @decomp va=0x141017800 symbol=MissileImpact_141017800 status=cleaned name=MissileImpact subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileImpact_141017800(const Trace& trace, const Vector& offset, int effect, Weapon* source, unsigned flags)
{
    Effect data;
    data.scale = 1.f;
    data.padding[0] = 0;
    data.padding[1] = 0;
    data.padding[2] = 0;
    data.color[0] = data.color[1] = 0;
    data.attachment = 0;
    data.value[0] = data.value[1] = 0;
    data.params[0] = data.params[1] = 0;
    data.extra[0] = data.extra[1] = 0;
    data.enabled = false;
    data.custom = false;
    data.count = 1;
    data.index = -1;
    data.origin.x = trace.end.x;
    data.origin.y = trace.end.y;
    data.origin.z = trace.end.z;
    if (trace.end.x == trace.start.x && trace.end.y == trace.start.y && trace.end.z == trace.start.z)
    {
        data.start.x = trace.end.x - offset.x;
        data.start.y = trace.end.y - offset.y;
        data.start.z = trace.end.z - offset.z;
    }
    else
    {
        data.start.x = trace.start.x;
        data.start.y = trace.start.y;
        data.start.z = trace.start.z;
    }
    data.normal.x = trace.normal.x;
    data.normal.y = trace.normal.y;
    data.normal.z = trace.normal.z;
    data.effect = effect;
    data.attachment = trace.surface;
    Weapon* hit = trace.target;
    data.entity = hit ? hit->Field<unsigned>(8) : ~0u;
    data.source = source ? source->Field<unsigned>(8) : ~0u;
    using Check = bool (*)(Weapon*);
    using Get = Weapon* (*)(Weapon*);
    u64 bits = 0;
    if (hit)
    {
        Weapon* target = hit;
        if (hit->Field<byte>(0x4ac))
        {
            Weapon* other = reinterpret_cast<Weapon*>(Resolve(hit->Field<unsigned>(0x310)));
            target = !other ? hit : other;
        }
        else if (!hit->Field<Check*>(0)[0x2e8 / 8](hit))
        {
            Weapon* other = reinterpret_cast<Weapon*>(Resolve(hit->Field<unsigned>(0x310)));
            if (other && other->Field<Check*>(0)[0x2e8 / 8](other))
                target = other;
        }
        Weapon* parent = target->Field<Get*>(0)[0x480 / 8](target);
        bits = (!parent ? target->Field<int>(0xab8) : parent->Field<int>(0xab8)) > 0;
        if (target->Field<Check*>(0)[0x330 / 8](target))
            bits |= 2;
        if (target->Field<Check*>(0)[0x2e8 / 8](target))
        {
            Weapon* player = target->Field<Check*>(0)[0x2e8 / 8](target) ? target : nullptr;
            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(player->Field<unsigned>(0x6128) >> 15)) & 1)
                bits |= 4;
        }
        if (IsSpecial_140F924A0(source, hit, trace.part, 10, 32))
            bits |= 8;
        if (trace.kind == 1)
            bits |= hit->Field<Check*>(0)[0x2d0 / 8](hit) ? 32 : 16;
    }
    data.flags = unsigned(bits) | flags;
    DispatchTempEffect_140E1EEB0("MissileImpact", &data, source ? source->Field<u64>(0xae8) : ~0ull);
}
}




