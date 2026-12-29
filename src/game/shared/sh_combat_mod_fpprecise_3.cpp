// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <float.h>

// --- Merged from zqwc_server_projectile_hit.cpp ---
namespace src_m0 {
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
} // namespace src_m0

// --- Merged from zqwc_smart_filter.cpp ---
namespace src_m1 {
// Smart ammo trace filter.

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
    byte pad[20];
};

extern "C" EntityEntry g_Entries_141F33F58[];

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


template<class T>
static FORCEINLINE T& Field(Entity* entity, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}

extern "C" bool SameTeam_14082D9C0(int, int);

}

extern "C" bool BaseFilter_1408AE210(Entity*, Entity*, int);
extern "C" bool SpecialTarget_1407BE620(Entity*);
extern "C" int Compare_1411C3A50(const char*, const char*);

// @decomp va=0x1409f5340 symbol=SmartAmmoTraceFilter_1409F5340 status=cleaned name=SmartAmmoTraceFilter subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmoTraceFilter_1409F5340(Entity* self, Entity* handle, int mask)
{
    if (!BaseFilter_1408AE210(self, handle, mask))
        return false;
    Entity* target = Call<Entity*>(handle, 0x30);
    if (!target)
        return false;
    if (Call<bool>(target, 0x4d8))
        return false;
    if (!Call<bool>(target, 0x4c0))
    {
        Entity* parent = Resolve(Field<u32>(target, 0x118));
        if (parent && Call<bool>(parent, 0x4c0))
            target = parent;
    }
    if (Call<bool>(target, 0x4c0))
    {
        Entity* weapon = Field<Entity*>(self, 0xd8);
        return Field<byte*>(weapon, 0x16b8)[0x2a9] != 0;
    }
    if (SpecialTarget_1407BE620(target))
        return true;
    if (!(Field<byte>(target, 0x4dc) & 2))
    {
        int group = Field<int>(target, 0x4d8);
        if (group == 19)
            return true;
        if (group == 20)
            return true;
        int team = Field<int>(Field<Entity*>(self, 0xd0), 0x3f0);
        if (!SameTeam_14082D9C0(Call<int>(target, 0x2c0), team))
            return true;
    }
    if (!Compare_1411C3A50(Call<const char*>(target, 0x450), "trace_volume"))
        return true;
    if (!Compare_1411C3A50(Call<const char*>(target, 0x450), "prop_script"))
        return true;
    return !Compare_1411C3A50(Call<const char*>(target, 0x450), "class C_ScriptProp");
}
} // namespace src_m1

// --- Merged from zqwc_smart_target.cpp ---
namespace src_m2 {
// Shared weapons: evaluates whether SmartAmmo can lock onto a target.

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
    byte pad[20];
};

extern "C" EntityEntry g_Entries_141F33F58[];

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


template<class T>
static FORCEINLINE T& Field(Entity* entity, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}

extern "C" bool SameTeam_14082D9C0(int, int);

}

// @decomp va=0x1409f4e60 symbol=SmartAmmoCanTarget_1409F4E60 status=cleaned name=SmartAmmoCanTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmoCanTarget_1409F4E60(Entity* self, Entity* entity)
{
    Entity* target = Call<Entity*>(entity, 0x3b8);
    if (target)
        entity = target;
    Entity* owner = Resolve(Field<u32>(self, 0x1300));
    if (!owner || entity == owner || Field<byte>(entity, 0x730) || (byte(Field<u32>(entity, 0x394) >> 8) & 1))
        return false;
    if (!Call<bool>(owner, 0x4c0) && (byte(Field<u32>(entity, 0x394) >> 9) & 1))
        return false;
    if (Field<u32>(entity, 0x758) > 0 || !Field<byte>(entity, 0x754))
        return false;
    if (!(Field<u64>(entity, 0x9e8) & Field<u64>(owner, 0x9e8)) || Call<bool>(entity, 0x6b8))
        return false;
    if (!Field<byte>(self, 0x23ff) && Call<bool>(entity, 0x6a0, true))
        return false;
    if (Call<bool>(entity, 0x3c0))
        return false;
    if (Call<bool>(entity, 0x620) && Field<byte>(entity, 0x2490) && !Field<byte>(entity, 0x1fcd))
        return false;
    if (byte(Field<u32>(entity, 0x394) >> 4) & 1)
    {
        if (SameTeam_14082D9C0(Call<int>(entity, 0x2c0), Call<int>(owner, 0x2c0)))
            return false;
        Entity* actor = Call<Entity*>(entity, 0x110);
        if (actor && !Call<bool>(actor, 0x7e8, owner, self, Field<int>(self, 0x27fc)))
            return false;
    }
    else
    {
        Entity* actor = Call<Entity*>(entity, 0x110);
        if (!actor || !Call<bool>(actor, 0x7e8, owner, self, Field<int>(self, 0x27fc)))
            return false;
    }
    return true;
}
} // namespace src_m2

// --- Merged from zqwc_smart_trackers.cpp ---
namespace src_m3 {
// Shared weapons: SmartAmmo_GetNumTrackersOnEntity script binding.

namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
extern "C" Slot g_EntityList_141F33F58[];

static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Slot& slot = g_EntityList_141F33F58[handle & 0xffff];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

struct Entity
{
    struct Methods
    {
        void* slots[118];
        Entity* (*TrackingTarget)(Entity*);
    }* methods;
};
struct Weapon
{
    byte reserved[0x1560];
    int count;
    unsigned targets[8];
    int trackers[8];
    float expire[8];
};
struct Globals
{
    byte reserved[16];
    float time;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1409f8bd0 symbol=SmartAmmo_GetNumTrackersOnEntity_1409F8BD0 status=cleaned name=SmartAmmo_GetNumTrackersOnEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SmartAmmo_GetNumTrackersOnEntity_1409F8BD0(Weapon* weapon, Entity* entity)
{
    if (!weapon)
    {
        Warning_1408DDB70("SmartAmmo_GetNumTrackersOnEntity(): no weapon given.\n");
        return 0;
    }
    if (!entity)
    {
        Warning_1408DDB70("SmartAmmo_GetNumTrackersOnEntity(): no entity given.\n");
        return 0;
    }
    if (Entity* target = entity->methods->TrackingTarget(entity))
        entity = target;

    int count = 0;
    for (int i = 0; i < weapon->count; ++i)
    {
        if (Resolve(weapon->targets[i]) != entity)
            continue;
        if (g_Globals_14171F448->time > weapon->expire[i])
            continue;
        count += weapon->trackers[i];
    }
    return count;
}
} // namespace src_m3

// --- Merged from zqwc_titan_reset.cpp ---
namespace src_m4 {
// Titan NPC: stops active behavior and resets CNPC_Titan animation/activity state.

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* ResolveSlot(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

namespace
{
struct Handle
{
    unsigned int value;
    FORCEINLINE int GetIndex() const { return int(value & 65535); }
    FORCEINLINE byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const EntityEntry& entry = g_Entries_14241F1A8[GetIndex()];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};

struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};

using Inventory = byte*(*)(byte*);
using Clear = void(*)(byte*, int);
}
extern "C" void Fire_140D0D140(byte*, Variant, byte*, byte*, float);
extern "C" void Stop_140EDD280(byte*);
extern "C" void NotifyCharge_140B53D70(byte*, byte*);
extern "C" int FindActivity_140CCEBD0(byte*, int);
extern "C" void StartActivity_140CCED40(byte*, int, float, float);
extern "C" byte g_Fallback_1427C0300[];
extern "C" void Reset_140EC8D90(byte*, float);
extern "C" void Detach_140CA3DE0(byte*, byte*, bool);

static FORCEINLINE byte* WeaponAt(byte* self, int offset, size_t slot)
{
    byte* table = Field<Inventory*>(self, 0)[offset / 8](self);
    byte* weapon = ResolveSlot(Field<u32>(table, slot));
    return weapon && unsigned(Field<int>(weapon, 0x2750) - 1) <= 4 ? weapon : nullptr;
}

// @decomp va=0x141031780 symbol=TitanReset_141031780 status=cleaned name=CNPC_Titan::vfunc_387 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TitanReset_141031780(byte* self)
{
    if (Field<float>(self, 0x6aa4) > 0.f)
    {
        Field<volatile float>(self, 0x6aa4) = 0.f;
        byte* active = Field<Handle>(self, 0x6ab4).Get();
        size_t slot = 0x44 + size_t(Field<int>(active, 0x2754)) * 4;
        byte* weapon = WeaponAt(self, 0xa58, slot);
        if (weapon && WeaponAt(self, 0xa60, slot))
            NotifyCharge_140B53D70(self, weapon);
        int activity = FindActivity_140CCEBD0(self, 0x31a);
        if (activity != -1)
            StartActivity_140CCED40(self, activity, 0.2f, 0.f);
    }
    if (Field<void*>(self, 0x5a08))
        Field<void*>(self, 0x5a08) = nullptr;
    for (int i = 0; i < Field<int>(self, 0x5a28); ++i)
    {
        byte* item = Field<byte**>(self, 0x5a10)[i];
        Field<Clear*>(item, 0)[0x98 / 8](item, 0);
    }
    if (!self[0x5dfd])
    {
        int index = Field<int>(self, 0x5df4);
        self[0x5dfd] = 1;
        if (index != -1)
        {
            byte* info = Field<byte*>(Field<byte*>(self, 0x5c28), 0x38);
            byte* entry;
            if (index >= 0 && index < Field<int>(info, 0x1068))
                entry = Field<byte**>(info, 0x1070)[index];
            else if (!Field<int>(info, 0x1068))
                entry = g_Fallback_1427C0300;
            else
                entry = Field<byte**>(info, 0x1070)[0];
            Field<float>(entry, 0x84) = Field<float>(g_WeaponGlobals_14D4EC368, 0x10);
            Field<int>(self, 0x5df4) = -1;
        }
        if (!(byte(Field<u32>(self, 0x230) >> 3) & 1))
        {
            Variant value;
            Fire_140D0D140(self + 0x4f0, value, nullptr, self, 0.f);
        }
        Stop_140EDD280(self);
        if (Field<byte*>(self, 0x5dd0))
        {
            Reset_140EC8D90(self, 0.f);
            Detach_140CA3DE0(Field<byte*>(self, 0x5dd0), self, true);
            Field<byte*>(self, 0x5dd0) = nullptr;
        }
    }
}
} // namespace src_m4

// --- Merged from zqwc_travel_time.cpp ---
namespace src_m5 {
// Shared weapons: computes missile travel time along its trajectory.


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
    byte pad[20];
};

extern "C" EntityEntry g_Entries_141F33F58[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

struct Vector
{
    float x, y, z;
};

extern "C" void UpdateVelocity_140620060(byte*);

extern "C" byte* g_Globals_14171F448;
extern "C" byte* g_MissileScale_142339ED8;

}

// @decomp va=0x140a064e0 symbol=MissileTravelTime_140A064E0 status=cleaned name=MissileTravelTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float MissileTravelTime_140A064E0(byte* self)
{
    byte* data = *reinterpret_cast<byte**>(self + 0x1330);
    float limit = *reinterpret_cast<float*>(data + 0x670);
    if (!(limit > 0.f))
        limit = FLT_MAX;
    if (self[0x452] != 5 && self[0x2504])
    {
        float rate;
        if (!self[0x2880])
        {
            Entity* target = Resolve(*reinterpret_cast<u32*>(self + 0x2864));
            if (!target)
                return limit;
            using GetPlayer = byte* (*)(Entity*);
            byte* player = reinterpret_cast<GetPlayer*>(target->methods)[0x550 / 8](target);
            if (player && player[0x3094])
                rate = *reinterpret_cast<float*>(self + 0x2854);
            else
                rate = *reinterpret_cast<float*>(self + 0x2850);
        }
        else
            rate = *reinterpret_cast<float*>(self + 0x2850);
        UpdateVelocity_140620060(self);
        const Vector& v = *reinterpret_cast<Vector*>(self + 0x140);
        float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v.x*v.x + v.y*v.y + v.z*v.z)));
        rate *= *reinterpret_cast<float*>(g_MissileScale_142339ED8 + 0x68);
        float remaining = rate != 0.f ? speed / rate : 0.f;
        return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(remaining), _mm_set_ss(limit)));
    }
    else
    {
        int tick = *reinterpret_cast<int*>(self + 0x50c);
        float finish = tick == -1 ? -1.f : tick * *reinterpret_cast<float*>(g_Globals_14171F448 + 0x44);
        float remaining = finish - *reinterpret_cast<float*>(g_Globals_14171F448 + 0x10);
        return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(remaining), _mm_set_ss(limit)));
    }
}
} // namespace src_m5

// --- Merged from zqwc_weapon_kick.cpp ---
namespace src_m6 {
// Weapons and combat: applies randomized view/weapon kick impulse to the owning player.


namespace
{
struct Vector { float x, y, z; };
struct Random
{
    virtual void Seed(int);
    virtual void Reserved();
    virtual float Uniform(float, float);
    virtual int Integer(int, int);
};
struct Axis { float base, high, low; };
struct Settings { Axis pitch, yaw; float angleScale, velocityScale, zoomScale; };
}
extern "C" byte* GetPlayer_1410193E0(byte*);
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" float Zoom_140BEE700(byte*);
extern "C" void Punch_140BE7F90(byte*, const Vector&, const Vector&);

static FORCEINLINE float Kick(Random& random, const Axis& axis, int flipKey, int amountKey)
{
    int seed = MakeSeed_140C40FC0(g_Seed_141725118, flipKey, 0);
    random.Seed(seed);
    int flip = random.Integer(0, 1);
    seed = MakeSeed_140C40FC0(g_Seed_141725118, amountKey, 0);
    random.Seed(seed);
    using Fn = float(*)(Random*, float, float);
    Fn* table = *reinterpret_cast<Fn**>(&random);
    float fraction = table[2](&random, 0.f, 1.f);
    float min = axis.low * 0.5f;
    float max = axis.high * 0.5f;
    float offset = (max - min) * fraction + min;
    if (flip)
        offset *= -1.f;
    return offset + axis.base;
}

// @decomp va=0x141019b90 symbol=ApplyWeaponKick_141019B90 status=cleaned name=ApplyWeaponKick subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ApplyWeaponKick_141019B90(byte* weapon, float amount)
{
    byte* player = GetPlayer_1410193E0(weapon);
    if (player)
    {
        const Settings& data = *reinterpret_cast<Settings*>(weapon + 0x1ecc);
        float pitch = Kick(g_Random_14241D000, data.pitch, 0x434b5846, 0x77434b58);
        float yaw = Kick(g_Random_14241D000, data.yaw, 0x434b5946, 0x77434b59);
        float zoom = Zoom_140BEE700(player);
        float strength = ((data.zoomScale - 1.f) * zoom + 1.f) * amount;
        float a = strength * data.angleScale;
        float v = strength * data.velocityScale;
        Vector angles = {a * pitch, a * yaw, 0.f};
        Vector velocity = {v * pitch, v * yaw, 0.f};
        Punch_140BE7F90(player, angles, velocity);
    }
}
} // namespace src_m6

// --- Merged from zqwc_weapon_regen.cpp ---
namespace src_m7 {
// Shared weapons: checks whether weapon ammo should regenerate.

extern "C" byte* g_WeaponGlobals_14171F448;
extern "C" float WeaponDelay_140A58FB0(byte*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

// @decomp va=0x140a59ac0 symbol=ShouldRegenAmmo_140A59AC0 status=cleaned name=ShouldRegenAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ShouldRegenAmmo_140A59AC0(byte* self)
{
    if (Field<float>(self, 0x1ba0) <= 0.f || Field<float>(self, 0x1304) == 0.f)
        return false;

    float time = Field<float>(g_WeaponGlobals_14171F448, 0x28);
    int mode = Field<int>(self, 0x18a4);
    if ((mode > 0 || (!Field<int>(self, 0x27e0) && !self[0x19f1])) && Field<int>(self, 0x2a4c) > 0)
        time = Field<float>(self, 0x1310);
    float delay = mode == 0 ? Field<float>(self, 0x189c) : WeaponDelay_140A58FB0(self);
    float next = Field<float>(self, 0x1304) + delay;
    unsigned clip = Field<u32>(self, 0x1334);
    int size = Field<int>(self, 0x1b58);
    if (!(self[0x1b87] && next > time))
    {
        if (clip >= unsigned(size <= 0 ? 0 : size))
            return false;
        if (!self[0x1bb0])
        {
            if (next + Field<float>(self, 0x1ba4) + Field<float>(self, 0x1e64) >= time)
                return false;
            if (Field<int>(self, 0x1670))
                return false;
        }
    }
    if ((!clip && self[0x26fc]) || self[0x134a] || Field<int>(self, 0x13fc))
        return false;
    return true;
}
} // namespace src_m7

// --- Merged from zqwc_weapon_turret_init.cpp ---
namespace src_m8 {
// Turret: initializes a server turret entity and inserts it into the turret list.

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct TurretList
{
    Node* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" void* g_TurretTable_1415A4978[];
extern "C" TurretList g_Turrets_1427CFF18;
extern "C" void BaseInit_140CD4970(byte*);
extern "C" u16 Allocate_140FE4840(TurretList*);
struct Vector { float x, y, z; };
extern "C" Vector g_Default_167215070;

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<volatile short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

static FORCEINLINE void Unlink(TurretList& list, u16 index)
{
    bool linked;
    if (index < list.capacity && index <= list.last)
        linked = list.nodes[index].prev != index;
    else
        linked = false;
    if (!linked)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}
}

template<class T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

// @decomp va=0x140fbc8a0 symbol=TurretInit_140FBC8A0 status=cleaned name=TurretInit subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* TurretInit_140FBC8A0(byte* self)
{
    BaseInit_140CD4970(self);
    Field<void**>(self, 0) = g_TurretTable_1415A4978;
    Field<int>(self, 0x5960) = 0;
    Field<int>(self, 0x5964) = 0;
    Field<volatile u32>(self, 0x5968) = 0;
    MarkChanged(self);
    Field<u64>(self, 0x596c) = ~0ull;
    Field<u64>(self, 0x5974) = ~0ull;
    Field<int>(self, 0x597c) = 0;
    Field<Vector>(self, 0x5980) = g_Default_167215070;
    Field<volatile u64>(self, 0x598c) = 0;
    if (Field<volatile float>(self, 0x598c) != FLT_MAX)
    {
        MarkChanged(self);
        Field<float>(self, 0x598c) = FLT_MAX;
    }
    if (Field<float>(self, 0x5990) != FLT_MAX)
    {
        MarkChanged(self);
        Field<float>(self, 0x5990) = FLT_MAX;
    }
    if (self[0xda0] != 1)
    {
        MarkChanged(self);
        self[0xda0] = 1;
    }
    TurretList& list = g_Turrets_1427CFF18;
    u16 index = Allocate_140FE4840(&list);
    if (index != 0xffff)
    {
        Unlink(list, index);
        Node& entry = list.nodes[index];
        entry.next = 0xffff;
        const u16 tail = list.tail;
        entry.prev = tail;
        list.tail = index;
        if (tail == 0xffff)
            list.head = index;
        else
            list.nodes[tail].next = index;
        ++list.count;
        list.nodes[index].object = self;
    }
    return self;
}
} // namespace src_m8

// --- Merged from zqwc_zipline_path.cpp ---
namespace src_m9 {
// Shared movement: selects whether a zipline uses its primary path.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Zipline
{
    byte pad[0x230];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Vector origin;
    byte reserved[0xe80 - 0x45c];
    Vector points[16];
    int count;
};
extern "C" void UpdateOrigin_140D00790(Zipline*);
extern "C" const Vector& GetOrigin_140B38600(Zipline*);
extern "C" Zipline* GetOtherEnd_140FD89F0(Zipline*);

static FORCEINLINE bool SamePoint(const Vector& a, const Vector& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
}

// @decomp va=0x140fd2ee0 symbol=UsePrimaryPath_140FD2EE0 status=cleaned name=UsePrimaryPath subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool UsePrimaryPath_140FD2EE0(Zipline* line)
{
    if (!line->count)
        return false;
    if (byte(line->flags >> 11) & 1)
        UpdateOrigin_140D00790(line);
    if (!SamePoint(line->origin, line->points[0]))
        return false;
    const Vector& last = line->points[line->count - 1];
    Zipline* other = GetOtherEnd_140FD89F0(line);
    if (!other)
        return false;
    if (!SamePoint(GetOrigin_140B38600(other), last))
        return false;
    return true;
}
} // namespace src_m9
