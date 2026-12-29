// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerProjectileHit
{
struct Entity
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};
struct Vector {float x,y,z;};
struct Entry {Entity* entity; unsigned serial; byte pad[36];};
extern "C" Entry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle>>16) ? entry.entity : nullptr;
}

// Keep both serial values in registers across the handle lookup.
static FORCEINLINE unsigned Serial(unsigned value)
{
    __m128i serial = _mm_cvtsi32_si128(value);
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(_mm_cvtsi128_si32(serial)));
}

struct Damage
{
    float force;
    Vector direction;
    Vector position;
    byte pad[0x30-0x1c];
    unsigned weapon;
    u16 id;
    byte gap[6];
    float impulse, maxImpulse;
    byte unused[0x54-0x44];
    int hitgroup, part;
    int flags[2];
    int extra;
    float distance;
    int index;
    byte reserved[8];
    int source;
    int tail;
};

extern "C" float ProjectileDamage_140FAC400(Entity*, Entity*, const Vector*);
extern "C" void BeginDamage_140C37B90();
extern "C" void EndDamage_140C37D50();
extern "C" void InitDamage_140C37940(Damage*, Entity*, Entity*, float, int);

// @decomp va=0x140fac690 symbol=ProjectileHit_140FAC690 status=cleaned name=ProjectileHit subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileHit_140FAC690(Entity* self, Entity* target, const Vector* direction, Entity* trace)
{
    Vector& pos = trace->Field<Vector>(0x10);
    float amount = ProjectileDamage_140FAC400(self, target, &pos);
    if (amount <= 0.f)
        return;

    BeginDamage_140C37B90();
    if (target && target->Field<bool>(0x4ac))
        if (auto parent = Resolve(target->Field<unsigned>(0x310)))
            target = parent;
    using Check = bool(*)(Entity*);
    Entity* owner;
    int type;
    unsigned handle = self->Field<unsigned>(0x3a0);
    if (handle != ~0u)
    {
        const auto& entry = g_Entries_14241F1A8[int((u16)handle)];
        if (Serial(entry.serial) == Serial(handle >> 16))
        {
            owner = entry.entity;
            if (!owner || !owner->Field<Check*>(0)[0x2e8/8](owner) || !target->Field<Check*>(0)[0x230/8](target))
                goto ordinary;
            type = 0;
            goto hit;
        }
    }
    {
        unsigned zero;
        _addcarry_u32(0, 0, 0, &zero);
        owner = reinterpret_cast<Entity*>(size_t(zero));
    }
ordinary:
    type = 2;
hit:
    Damage info;
    InitDamage_140C37940(&info, self, owner, amount, type);
    info.force = self->Field<float>(0x2488);
    info.direction.x = direction->x;
    info.direction.y = direction->y;
    info.direction.z = direction->z;
    Vector& origin = self->Field<Vector>(0x238c);
    float x = pos.x - origin.x;
    float y = pos.y - origin.y;
    float z = pos.z - origin.z;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    if (self->Field<bool>(0x2388))
    {
        info.impulse = self->Field<float>(0x160c);
        info.maxImpulse = self->Field<float>(0x15e4);
    }
    info.hitgroup = trace->Field<int>(0x54);
    info.part = trace->Field<int>(0x68);
    *reinterpret_cast<u64*>(info.flags) = self->Field<u64>(0x2478);
    info.flags[0] = self->Field<int>(0x2480);
    info.id = self->Field<u16>(0x1230);
    info.position.x = pos.x;
    info.position.y = pos.y;
    info.position.z = pos.z;
    info.distance = distance;
    info.index = 0;
    if (auto weapon = Resolve(self->Field<unsigned>(0x1224)))
    {
        info.weapon = weapon->Field<unsigned>(8);
        using Get = Entity*(*)(Entity*);
        if (auto base = weapon->Field<Get*>(0)[0x250/8](weapon))
            info.id = base->Field<u16>(0x2948);
    }
    else
        info.weapon = ~0u;
    int source = self->Field<Check*>(0)[0x3a8/8](self) ? self->Field<int>(0x90) : -1;
    info.source = _mm_cvtsi128_si32(_mm_cvtsi32_si128(source));
    using Apply = void(*)(Entity*, Damage*, byte*, byte*);
    target->Field<Apply*>(0)[0x1f0/8](target, &info, &trace->Field<byte>(0x70), &trace->Field<byte>(0x110));
    EndDamage_140C37D50();
}
}


