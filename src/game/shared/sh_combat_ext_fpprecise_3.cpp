// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cmath>
#include <intrin.h>

// --- Merged from wc3_titan_task_large.cpp ---
namespace src_u0 {
// Source Engine game/shared: CNPC_Titan::TitanStartTask implementation.

namespace
{
struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Angles { float pitch, yaw, roll; };

template<typename T>
FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
}

extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" void SetActivity_140E96BC0(byte*, int, byte*, byte*, byte*);
extern "C" float GetYaw_140C40E80(byte*);
extern "C" float Floor_141201848(float);
extern "C" float AngleDiff_14042FF30(float, float);
extern "C" void Complete_140E9A020(byte*);
extern "C" void ContinueTurn_140ED5AE0(byte*);
extern "C" void BaseStart_140EF3320(byte*, int*);

// @decomp va=0x14102e6a0 symbol=TitanStartTask_14102E6A0 status=cleaned name=CNPC_Titan::TitanStartTask subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TitanStartTask_14102E6A0(byte* self, int* task)
{
    switch (*task)
    {
    case 0x89:
    {
        byte*& model = Field<byte*>(self, 0xfd8);
        if (!model && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        _ReadWriteBarrier();
        if (model && Field<void*>(model, 8))
        {
            Field<int>(self, 0x5ab0) = 0x198;
            SetActivity_140E96BC0(self, 0x198, self + 0x5ab4, self + 0x5ab8, self + 0x5abc);
        }
        return;
    }
    case 0x88:
    {
        float target = GetYaw_140C40E80(self + 0x6ac8);
        Field<float>(Field<byte*>(self, 0x5c48), 0x9c) = target;
        byte* motor = Field<byte*>(self, 0x5c48);
        Angles angles = Field<Angles>(Field<byte*>(motor, 8), 0x560);
        float turns = angles.yaw / 360.f;
        float yaw = (turns - Floor_141201848(turns)) * 360.f;
        float diff = AngleDiff_14042FF30(Field<float>(motor, 0x9c), yaw);
        if (float(fabs(double(diff))) <= 15.f)
            Complete_140E9A020(self);
        else
            ContinueTurn_140ED5AE0(self);
        return;
    }
    case 0x3f:
    {
        using GetTarget = byte*(*)(byte*);
        byte* target = Field<GetTarget*>(self, 0)[0x3f8 / 8](self);
        Field<int>(self, 0x6ac0) = target ? Field<int>(target, 8) : -1;
        BaseStart_140EF3320(self, task);
        Field<int>(self, 0x6ac0) = -1;
        return;
    }
    case 12:
        Field<int>(self, 0x5cd8) &= ~0x200;
        break;
    }
    BaseStart_140EF3320(self, task);
}
} // namespace src_u0

// --- Merged from wc3_titan_try_ability_large.cpp ---
namespace src_u1 {
// Source Engine game/shared: TitanTryAbility implementation.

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
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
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

extern "C" float* g_Globals_14D4EC368;
extern "C" bool Busy_140B55BB0(Entity*);
extern "C" bool IsRestricted_140B52D20(Entity*, Entity*);
extern "C" bool IsActive_140B531B0(Entity*, int);
extern "C" int CheckWeapon_140E9BB90(Entity*, Entity*);
extern "C" int CheckAbility_140E9BE10(Entity*, Entity*);
extern "C" void UseWeapon_140B53910(Entity*, int, Entity*);
extern "C" void Activate_14100E950(Entity*);

// @decomp va=0x14102e080 symbol=TitanTryAbility_14102E080 status=cleaned name=TitanTryAbility subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int TitanTryAbility_14102E080(Entity* self)
{
    Entity* target = Call<Entity*>(self, 0x480);
    if (!target || Field<float>(target, 0xb54) < 1.f)
        return 0;
    Entity* weapon = Resolve(Field<u32>(self, 0x6abc));
    if (!weapon || Field<float>(weapon, 0x1ca4) == 0.f || !(byte(Field<u32>(self, 0x5a34) >> 20) & 1))
        return 0;
    if (!Call<Entity*>(self, 0x3f8) || Call<bool>(self, 0x6d0, true) || Busy_140B55BB0(self))
        return 0;
    int slot = Field<int>(weapon, 0x2754);
    if (!Field<byte>(weapon, 0x1238))
        return 0;
    float primary = Field<float>(weapon, 0x11f8);
    float secondary = Field<float>(weapon, 0x11fc);
    if ((primary > secondary ? primary : secondary) >= g_Globals_14D4EC368[4])
        return 0;
    if (IsRestricted_140B52D20(Call<Entity*>(self, 0xa58), weapon) || IsActive_140B531B0(self, slot))
        return 0;
    if (!CheckWeapon_140E9BB90(self, weapon) || !CheckAbility_140E9BE10(self, weapon))
        return 0;
    Field<u64>(self, 0x163c) = 0;
    Field<int>(self, 0x1638) = 0;
    UseWeapon_140B53910(self, slot, weapon);
    Activate_14100E950(weapon);
    return 22;
}
} // namespace src_u1

// --- Merged from wc3_trace_volume_bounds_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: SetTraceVolumeBounds implementation.

struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* g_Globals_14D4EC368;
static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

struct Vector { float x, y, z; };
extern "C" void UpdateVolume_140FB19F0(byte*);
extern "C" void Error_1408DDB70(const char*, ...);

static FORCEINLINE void SetBound(byte* self, int offset, Vector value)
{
    Vector& bound = *reinterpret_cast<Vector*>(self + offset);
    if (value.x != bound.x || value.y != bound.y || value.z != bound.z)
    {
        MarkChanged(self);
        bound.x = value.x;
        bound.y = value.y;
        bound.z = value.z;
    }
}

// @decomp va=0x140fb20e0 symbol=SetTraceVolumeBounds_140FB20E0 status=cleaned name=SetTraceVolumeBounds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetTraceVolumeBounds_140FB20E0(byte* self, const Vector& mins, const Vector& maxs)
{
    if (mins.x <= maxs.x && mins.y <= maxs.y && mins.z <= maxs.z)
    {
        int& type = *reinterpret_cast<int*>(self + 0xb10);
        if (type != 1)
        {
            MarkChanged(self);
            type = 1;
        }
        SetBound(self, 0xb18, mins);
        SetBound(self, 0xb24, maxs);
        UpdateVolume_140FB19F0(self);
    }
    else
        Error_1408DDB70("Min values cannot be greater than max values.");
}
} // namespace src_u2

// --- Merged from wc3_trace_volume_radius_large.cpp ---
namespace src_u3 {
// Source Engine game/shared: SetTraceVolumeRadius implementation.

struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* g_Globals_14D4EC368;
static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

extern "C" void UpdateVolume_140FB19F0(byte*);

// @decomp va=0x140fb2060 symbol=SetTraceVolumeRadius_140FB2060 status=cleaned name=SetTraceVolumeRadius subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetTraceVolumeRadius_140FB2060(byte* self, float radius)
{
    int& type = *reinterpret_cast<int*>(self + 0xb10);
    if (type != 0)
    {
        MarkChanged(self);
        type = 0;
    }
    float& current = *reinterpret_cast<float*>(self + 0xb14);
    if (current != radius)
    {
        MarkChanged(self);
        current = radius;
    }
    UpdateVolume_140FB19F0(self);
}
} // namespace src_u3

// --- Merged from wc3_trace_volume_update_large.cpp ---
namespace src_u4 {
// Source Engine game/shared: UpdateVolume implementation.

struct Vector { float x, y, z; };
extern "C" void SetBounds_140B73330(byte*, const Vector&, const Vector&);

// @decomp va=0x140fb19f0 symbol=UpdateVolume_140FB19F0 status=cleaned name=UpdateVolume subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateVolume_140FB19F0(byte* self)
{
    int type = *reinterpret_cast<int*>(self + 0xb10);
    if (!type)
    {
        float radius = *reinterpret_cast<float*>(self + 0xb14);
        Vector mins = { -radius, -radius, -radius };
        Vector maxs = { radius, radius, radius };
        SetBounds_140B73330(self + 0x328, mins, maxs);
    }
    else if (type == 1)
    {
        SetBounds_140B73330(self + 0x328, *reinterpret_cast<Vector*>(self + 0xb18),
                            *reinterpret_cast<Vector*>(self + 0xb24));
    }
}
} // namespace src_u4

// --- Merged from wc3_turret_spawn_large.cpp ---
namespace src_u5 {
// Source Engine game/shared: CTurret::SpawnTurret implementation.

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte data[0x10];
    int tick;
    int lastTick;
};

struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void UpdateThink_140B5D0B0(byte*, bool);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_140B5CCB0(self, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

static FORCEINLINE void Schedule(byte* self, const char* name, void (*callback)(byte*))
{
    int index = GetIndex(self, name);
    Field<ThinkSlot*>(self, 0x98)[index].callback = callback;
    float time = g_ThinkGlobals_14D4EC368->time;
    int tick = time == -1.0f ? -1 : int(0.5f + time / g_ThinkGlobals_14D4EC368->interval);
    index = GetIndex(self, name);
    if (Field<ThinkSlot*>(self, 0x98)[index].tick != tick)
        Field<ThinkSlot*>(self, 0x98)[index].tick = tick;
    UpdateThink_140B5D0B0(self, tick != -1);
}

extern "C" bool g_SendAll_14D4EBF4D;
extern "C" int TurretLookup_140FBDE60(const char*);
extern "C" void BaseSpawn_140CDF910(byte*);
extern "C" void Precache_140CFDCC0(const char*);
extern "C" void SetModel_140B61AB0(byte*, const char*);
extern "C" void SetupTurret_140FBCFC0(byte*);
extern "C" void TurretThink_140FBCE30(byte*);

// @decomp va=0x140fbccb0 symbol=SpawnTurret_140FBCCB0 status=cleaned name=CTurret::SpawnTurret subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SpawnTurret_140FBCCB0(byte* self)
{
    const char* name = Field<const char*>(self, 0x5960);
    if (name && *name)
    {
        int value = TurretLookup_140FBDE60(name);
        if (Field<int>(self, 0x5968) != value)
        {
            short index = Field<short>(self, 0x58);
            if (index != -1)
                _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
            Field<int>(self, 0x5968) = value;
        }
    }
    BaseSpawn_140CDF910(self);
    const char*& model = Field<const char*>(self, 0x68);
    if (!g_SendAll_14D4EBF4D && model && *model)
        Precache_140CFDCC0(model);
    const char* modelName = "";
    if (model)
        modelName = model;
    SetModel_140B61AB0(self, modelName);
    SetupTurret_140FBCFC0(self);
    Schedule(self, "TurretThink", TurretThink_140FBCE30);
}
} // namespace src_u5

// --- Merged from wc3_turret_think_large.cpp ---
namespace src_u6 {
// Source Engine game/shared: TurretThink implementation.

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte data[0x10];
    int tick;
    int lastTick;
};

struct GlobalState
{
    byte pad[0x10];
    float time;
    byte gap1[0x1c];
    float frameTime;
    byte gap2[0x10];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void UpdateThink_140B5D0B0(byte*, bool);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_140B5CCB0(self, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

static FORCEINLINE void Reschedule(byte* self, const char* name)
{
    float time = g_ThinkGlobals_14D4EC368->time;
    int tick = time == -1.0f ? -1 : int(0.5f + time / g_ThinkGlobals_14D4EC368->interval);
    int index = GetIndex(self, name);
    if (Field<ThinkSlot*>(self, 0x98)[index].tick != tick)
        Field<ThinkSlot*>(self, 0x98)[index].tick = tick;
    UpdateThink_140B5D0B0(self, tick != -1);
}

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

extern "C" void AdvanceAnimation_140B44880(byte*, float, bool);
extern "C" void WeaponThink_141005120(Entity*);

// @decomp va=0x140fbce30 symbol=TurretThink_140FBCE30 status=cleaned name=TurretThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TurretThink_140FBCE30(byte* self)
{
    Reschedule(self, "TurretThink");
    if (self[0xdc0])
        AdvanceAnimation_140B44880(self, Field<float>(self, 0xfe4), true);

    int i = 0;
    size_t left = 9;
    for (const u32* weapons = reinterpret_cast<const u32*>(self + 0x1690); left; ++i, ++weapons, --left)
    {
        if (unsigned(i) >= 9)
            continue;
        Entity* weapon = Resolve(*weapons);
        if (weapon)
            WeaponThink_141005120(weapon);
    }
}
} // namespace src_u6

// --- Merged from wc3_vortex_spawn_large.cpp ---
namespace src_u7 {
// Source Engine game/shared: CVortexSphere::SpawnVortexSphere implementation.

namespace
{
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

extern "C" void BaseSpawnVortex_140CFA810(byte*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" void UpdateCollision_140B75390(byte*);
extern "C" void UpdateBounds_140B75090(byte*);
extern "C" void UpdatePartition_140B74D70(byte*);

// @decomp va=0x140fbf830 symbol=SpawnVortexSphere_140FBF830 status=cleaned name=CVortexSphere::SpawnVortexSphere subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SpawnVortexSphere_140FBF830(byte* self)
{
    BaseSpawnVortex_140CFA810(self);
    byte* collision = self + 0x328;
    SetSolid_140B72690(collision, 5);
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) | 15);
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) | 0x1000);
    if (collision[0x34])
    {
        using Notify = void (*)(byte*, byte*);
        Field<Notify>(Field<byte*>(collision, 0), 0x110)(collision, collision + 0x34);
        collision[0x34] = 0;
    }

    byte* entity = Field<byte*>(collision, 8);
    short index = Field<short>(entity, 0x58);
    if ((index == -1 ? false : int(index) != 0) || (byte(Field<u32>(entity, 0x230) >> 9) & 1))
    {
        collision[0x30] = 1;
        UpdateCollision_140B75390(collision);
    }
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) | 0x4000);
    UpdateBounds_140B75090(collision);
    UpdatePartition_140B74D70(collision);

    if ((byte(Field<u32>(self, 0x5b4) >> 3) & 1) && Field<float>(self, 0xb18) == 0.f)
    {
        float diameter = 2.f * Field<float>(self, 0xb14);
        if (Field<float>(self, 0xb18) != diameter)
        {
            MarkChanged(self);
            Field<float>(self, 0xb18) = diameter;
        }
    }
}
} // namespace src_u7

// --- Merged from wc3_weapon_regen_large.cpp ---
namespace src_u8 {
// Source Engine game/shared: ShouldRegenAmmo implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" float WeaponDelay_14101BF40(byte*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

// @decomp va=0x14101ce40 symbol=ShouldRegenAmmo_14101CE40 status=cleaned name=ShouldRegenAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ShouldRegenAmmo_14101CE40(byte* self)
{
    if (Field<float>(self, 0x1b10) <= 0.f || Field<float>(self, 0x11f4) == 0.f)
        return false;

    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    int mode = Field<int>(self, 0x1814);
    if ((mode > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    float delay = mode == 0 ? Field<float>(self, 0x180c) : WeaponDelay_14101BF40(self);
    float next = Field<float>(self, 0x11f4) + delay;
    unsigned clip = Field<u32>(self, 0x1224);
    int size = Field<int>(self, 0x1ac8);
    if (!(self[0x1af7] && next > time))
    {
        if (clip >= unsigned(size <= 0 ? 0 : size))
            return false;
        if (!self[0x1b20])
        {
            if (next + Field<float>(self, 0x1b14) + Field<float>(self, 0x1dd4) >= time)
                return false;
            if (Field<int>(self, 0x1560))
                return false;
        }
    }
    if ((!clip && self[0x266c]) || self[0x123a] || Field<int>(self, 0x12ec))
        return false;
    return true;
}
} // namespace src_u8
