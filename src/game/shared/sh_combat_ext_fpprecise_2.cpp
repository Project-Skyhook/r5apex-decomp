// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <cmath>
#include <cfloat>
#include "mathlib/vector.h"
#include <intrin.h>
#include <cstring>
#include <float.h>

// --- Merged from wc1_expanded_volume_intersection.cpp ---
namespace src_u0 {
// Source Engine game/shared: IntersectExpandedVolumes implementation.

namespace
{
struct Vector
{
    float x, y, z;
};
extern "C" bool ComputeInterval_140318E00(const Vector*, const Vector*, const Vector*, float, float*, float*);

}

// @decomp va=0x1409fcc50 symbol=IntersectExpandedVolumes_1409FCC50 status=cleaned name=IntersectExpandedVolumes subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool IntersectExpandedVolumes_1409FCC50(
    const Vector* start, const Vector* direction, const Vector* center, float radius, float* entry)
{
    float exit;
    if (ComputeInterval_140318E00(start, direction, center, radius, entry, &exit))
    {
        const float fraction = *entry;
        if (!(fraction > 1.0f) && !(0.0f > exit))
        {
            if (fraction < 0.0f)
                *entry = 0.0f;
            return true;
        }
    }
    if (ComputeInterval_140318E00(start, direction, center, radius * 1.25f, entry, &exit))
    {
        const float fraction = *entry;
        if (!(fraction > 1.0f) && !(0.0f > exit))
        {
            if (fraction < 0.0f)
                *entry = 0.0f;
            return true;
        }
    }
    if (ComputeInterval_140318E00(start, direction, center, radius * 1.5f, entry, &exit))
    {
        const float fraction = *entry;
        if (!(fraction > 1.0f) && !(0.0f > exit))
        {
            if (fraction < 0.0f)
                *entry = 0.0f;
            return true;
        }
    }
    return false;
}
} // namespace src_u0

// --- Merged from wc1_projected_segment_fraction.cpp ---
namespace src_u1 {
// Source Engine game/shared: ProjectedSegmentFraction implementation.

namespace
{
struct Vector
{
    float x, y, z;

    FORCEINLINE Vector operator-(const Vector& other) const
    {
        return {x - other.x, y - other.y, z - other.z};
    }

    FORCEINLINE float Dot(const Vector& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
};
}

// @decomp va=0x1409dfc40 symbol=ProjectedSegmentFraction_1409DFC40 status=cleaned name=ProjectedSegmentFraction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ProjectedSegmentFraction_1409DFC40(
    float rangeBegin, float rangeEnd, const Vector* origin, const Vector* direction,
    float projectionLength, float firstSample, float lastSample, const Vector* firstPoint, const Vector* lastPoint)
{
    float range = rangeEnd - rangeBegin;
    float first = (*firstPoint - *origin).Dot(*direction) / projectionLength * range + rangeBegin;
    float last = (*lastPoint - *origin).Dot(*direction) / projectionLength * range + rangeBegin;
    float difference = (lastSample - firstSample) - (last - first);
    if (difference == 0.0f)
        return 0.5f;

    __m128 value = _mm_set_ss((first - firstSample) / difference);
    value = _mm_max_ss(value, _mm_setzero_ps());
    return _mm_cvtss_f32(_mm_min_ss(value, _mm_set_ss(1.0f)));
}
} // namespace src_u1

// --- Merged from wc1_zipline_path_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: UsePrimaryPath implementation.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Zipline
{
    struct Methods
    {
        void* pad[8];
        const Vector& (*GetOrigin)(Zipline*);
        void* rest[147];
        bool (*HasPath)(Zipline*);
    }* methods;
    byte pad[0xd60];
    Vector points[16];
    int count;
    byte reserved[20];
    int altCount;
    Vector altPoints[16];
};
static_assert(offsetof(Zipline, altPoints) == 0xe44, "alternate path");
extern "C" Zipline* GetOtherEnd_140A13FF0(Zipline*);

static FORCEINLINE bool SamePoint(const Vector& a, const Vector& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
}

// @decomp va=0x140a0eda0 symbol=UsePrimaryPath_140A0EDA0 status=cleaned name=UsePrimaryPath subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool UsePrimaryPath_140A0EDA0(Zipline* line)
{
    if (!line->count)
        return false;
    if (!SamePoint(line->methods->GetOrigin(line), line->points[0]))
        return false;
    const Vector& last = line->points[line->count - 1];
    Zipline* other = GetOtherEnd_140A13FF0(line);
    if (!other)
        return false;
    if (!SamePoint(other->methods->GetOrigin(other), last))
        return false;
    return true;
}
} // namespace src_u2

// --- Merged from wc2_ammo_fraction_large.cpp ---
namespace src_u3 {
// Source Engine game/shared: GetAmmoFraction implementation.

namespace
{
struct Weapon
{
    byte pad[0x1658];
    float regenStart;
    byte reserved[0x1b58 - 0x165c];
    int maxAmmo;
    byte padding[0x1ba0 - 0x1b5c];
    float regenRate;
};
struct Time
{
    byte pad[0x28];
    float current;
};
extern "C" Time* g_Time_14171F448;
extern "C" void GetWeapon_140A61020(void*, Weapon**, void**);
extern "C" float AmmoFraction_140A61230(Weapon*, void*);
extern "C" bool Regenerates_140A59AC0(Weapon*);
extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" unsigned Capacity_140A5A880(Weapon*, int);
}

// @decomp va=0x140a612e0 symbol=GetAmmoFraction_140A612E0 status=cleaned name=GetAmmoFraction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float GetAmmoFraction_140A612E0(void* context)
{
    Weapon* result;
    void* owner;
    GetWeapon_140A61020(context, &result, &owner);
    Weapon* weapon = result;
    if (!weapon)
        return 0;
    float fraction = AmmoFraction_140A61230(weapon, owner);
    float extra = 0;
    if (Regenerates_140A59AC0(weapon) && weapon->regenStart >= 0)
    {
        unsigned capacity = weapon->maxAmmo > 0 ? weapon->maxAmmo :
            Capacity_140A5A880(weapon, AmmoType_140A5A6A0(weapon));
        extra = (g_Time_14171F448->current - weapon->regenStart) * weapon->regenRate / capacity;
    }
    return extra + fraction;
}
} // namespace src_u3

// --- Merged from wc2_contact_copy.cpp ---
namespace src_u4 {
// Source Engine game/shared: CopyValidContacts implementation.


namespace
{
struct StoredContact
{
    u8 pad_00[0x10];
    f32 position[3];
    f32 normal[3];
    f32 depth;
    u8 pad_2c[0x14];
    bool valid;
    u8 pad_41[0x4f];
};

struct ContactWorkspace
{
    u8 pad_00[0x1480];
    const StoredContact* contacts;
    s32 count;
};

struct ContactRecord
{
    f32 position[4];
    f32 normal[4];
    f32 depth;
};
}

// @decomp va=0x140a91430 symbol=CopyValidContacts_140A91430 status=cleaned name=CopyValidContacts subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 CopyValidContacts_140A91430(
    const ContactWorkspace* workspace, u8* output, s32 stride)
{
    s32 count = workspace->count;
    if (count > 12)
        count = 12;
    s32 invalidCount = 0;
    for (s32 i = 0; i < count; ++i)
    {
        const auto& entry = workspace->contacts[i];
        if (!entry.valid)
        {
            ++invalidCount;
        }
        else
        {
            auto* contact = reinterpret_cast<ContactRecord*>(output);
            contact->position[0] = entry.position[0];
            contact->position[1] = entry.position[1];
            contact->position[2] = entry.position[2];
            contact->normal[0] = entry.normal[0];
            contact->normal[1] = entry.normal[1];
            contact->normal[2] = entry.normal[2];
            contact->depth = static_cast<f32>(std::fabs(static_cast<double>(entry.depth)));
            output += stride;
        }
    }
    return count - invalidCount;
}
} // namespace src_u4

// --- Merged from wc2_lunge_large.cpp ---
namespace src_u5 {
// Source Engine game/shared: PlayerMelee_LungeConeTrace implementation.

namespace
{
struct Weapon
{
    byte pad[0x1a0c];
    float targetAngle;
};
struct Entity
{
    struct Methods
    {
        void* pad[74];
        Weapon* (*GetWeapon)(Entity*);
        void* reserved[18];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x5f08 - 8];
    byte* settings;
};
extern "C" unsigned g_RangeOffset_142386148;
extern "C" unsigned g_AngleOffset_142335648;
extern "C" float GetLungeRange_14101E740(Weapon*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" Entity* TraceCone_140FA2F60(Entity*, float, float, int);
}

// @decomp va=0x140fa3580 symbol=PlayerMelee_LungeConeTrace_140FA3580 status=cleaned name=PlayerMelee_LungeConeTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Entity* PlayerMelee_LungeConeTrace_140FA3580(Entity* player, Entity* entity, int callback)
{
    if (!player || !player->methods->IsPlayer(player))
    {
        Warning_1408DDB70("PlayerMelee_LungeConeTrace(): First argument is not a player\n");
        return nullptr;
    }
    if (callback != 33 && callback != 34)
    {
        Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Second argument needs to be either SHARED_CB_IS_VALID_MELEE_EXECUTION_TARGET or SHARED_CB_IS_VALID_MELEE_ATTACK_TARGET\n");
        return nullptr;
    }
    float range = *reinterpret_cast<float*>(player->settings + g_RangeOffset_142386148);
    if (range <= 0)
    {
        Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Player's melee_cone_trace_range must be greater than zero\n");
        return nullptr;
    }
    float angle = *reinterpret_cast<float*>(player->settings + g_AngleOffset_142335648);
    if (angle <= 0)
    {
        Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Player's melee_cone_trace_angle must be greater than zero\n");
        return nullptr;
    }
    if (entity)
    {
        if (Weapon* weapon = entity->methods->GetWeapon(entity))
        {
            range = GetLungeRange_14101E740(weapon);
            if (range <= 0)
            {
                Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Melee weapons's melee_lunge_target_range must be greater than zero\n");
                return nullptr;
            }
            angle = weapon->targetAngle;
            if (angle <= 0)
            {
                Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Melee weapons's melee_lunge_target_angle must be greater than zero\n");
                return nullptr;
            }
        }
    }
    return TraceCone_140FA2F60(player, range, angle, callback);
}
} // namespace src_u5

// --- Merged from wc2_particle_remap.cpp ---
namespace src_u6 {
// Source Engine game/shared: C_INIT_RemapScalar::ValidateScalarRemap and C_INIT_RemapCPtoScalar::ValidateComponentRemap helpers.


namespace
{
struct ScalarRemap
{
    u8 pad_00[0x7c];
    u32 outputAttribute;
    u8 pad_80[8];
    f32 minimum;
    f32 maximum;
};

struct ComponentRemap
{
    u8 pad_00[0x7c];
    u32 outputAttribute;
    s32 component;
    u8 pad_84[8];
    f32 minimum;
    f32 maximum;
};

FORCEINLINE f32 ClampNormalized(f32 value)
{
    if (value < 0.0f)
        return 0.0f;
    return 1.0f < value ? 1.0f : value;
}

template <typename Remap>
FORCEINLINE void ClampNormalizedRange(volatile Remap* remap)
{
    constexpr u32 kNormalizedAttributes = 0x10080;
    if ((1u << remap->outputAttribute) & kNormalizedAttributes)
    {
        remap->minimum = ClampNormalized(remap->minimum);
        remap->maximum = ClampNormalized(remap->maximum);
    }
}
}

// @decomp va=0x140ab8d50 symbol=ValidateScalarRemap_140AB8D50 status=cleaned name=C_INIT_RemapScalar::ValidateScalarRemap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ValidateScalarRemap_140AB8D50(ScalarRemap* remap)
{
    ClampNormalizedRange(remap);
}

// @decomp va=0x140abbb60 symbol=ValidateComponentRemap_140ABBB60 status=cleaned name=C_INIT_RemapCPtoScalar::ValidateComponentRemap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ValidateComponentRemap_140ABBB60(volatile ComponentRemap* remap)
{
    s32 component = remap->component;
    if (component < 0)
        component = 0;
    else if (component > 2)
        component = 2;
    remap->component = component;
    ClampNormalizedRange(remap);
}
} // namespace src_u6

// --- Merged from wc2_segment_clip.cpp ---
namespace src_u7 {
// Source Engine game/shared: ClipSegmentEndpoint implementation.

// @decomp va=0x140a919f0 symbol=ClipSegmentEndpoint_140A919F0 status=cleaned name=ClipSegmentEndpoint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClipSegmentEndpoint_140A919F0(
    Vector* first, const Vector* second, float firstDistance, float secondDistance)
{
    if (firstDistance >= 0.0f)
        return true;
    if (firstDistance < 0.0f && secondDistance < 0.0f)
        return false;
    const float difference = secondDistance - firstDistance;
    if (static_cast<float>(std::fabs(static_cast<double>(difference))) <= FLT_EPSILON)
        return false;
    const float fraction = -(firstDistance / difference);
    first->x += (second->x - first->x) * fraction;
    first->y += (second->y - first->y) * fraction;
    first->z += (second->z - first->z) * fraction;
    return true;
}
} // namespace src_u7

// --- Merged from wc2_shape_support.cpp ---
namespace src_u8 {
// Source Engine game/shared: UpdateShapeCollectionSupport implementation.

namespace
{
struct SweepShape
{
    u8 pad_00[0x10];
    s32 type;
    u8 pad_14[0x2e4c];
    u8 support[0x30];
    f32 dimension[7];
};

struct ShapeCollection
{
    u8 pad_00[0xd0];
    SweepShape** shapes;
    u32 count;
};
}

extern "C" void UpdateShapeSupport_140A9C2F0(SweepShape*, f32, void*);

// @decomp va=0x140a870e0 symbol=UpdateShapeCollectionSupport_140A870E0 status=cleaned name=UpdateShapeCollectionSupport subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateShapeCollectionSupport_140A870E0(ShapeCollection** collection)
{
    ShapeCollection* shapes = *collection;
    for (u32 i = 0; i < shapes->count; ++i)
    {
        SweepShape* shape = shapes->shapes[i];
        f32 extent = -1.0f;
        switch (shape->type)
        {
        case 1:
        {
            const f32 y = shape->dimension[1];
            const f32 x = shape->dimension[0];
            const f32 z = shape->dimension[2];
            const f32 width = x < y ? x : y;
            extent = (width < z ? width : z) * 0.5f;
            break;
        }
        case 2:
            extent = shape->dimension[0];
            break;
        case 4:
            extent = shape->dimension[6];
            break;
        }
        UpdateShapeSupport_140A9C2F0(shape, extent, shape->support);
    }
}
} // namespace src_u8

// --- Merged from wc3_constrain_weapon_large.cpp ---
namespace src_u9 {
// Source Engine game/shared: ConstrainWeapon implementation.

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

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void StopMotion_140B5D750(byte*);
extern "C" void SetMoveType_140CFA4A0(byte*, int, int);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetFlags_140B72A90(byte*, int);

// @decomp va=0x140ffc740 symbol=ConstrainWeapon_140FFC740 status=cleaned name=ConstrainWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ConstrainWeapon_140FFC740(byte* self)
{
    if (Resolve(Field<u32>(self, 0x11f0)) || Field<int>(self, 0x1220))
        return Error_1408DDB70("Cannot constrain a carried weapon!");

    StopMotion_140B5D750(self);
    int flags = Field<int>(self, 0x5b4) | 1;
    if (Field<int>(self, 0x5b4) != flags)
    {
        MarkChanged(self);
        Field<int>(self, 0x5b4) = flags;
    }
    SetMoveType_140CFA4A0(self, 0, 0);
    SetSolid_140B72690(self + 0x328, 2);
    byte* collision = self + 0x328;
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) | 8);
}
} // namespace src_u9

// --- Merged from wc3_create_weapon_large.cpp ---
namespace src_u10 {
// Source Engine game/shared: CreateWeapon implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
}
extern "C" byte* Create_140CF9780(const char*, const Vector*, const Vector*, byte*);
extern "C" void Remove_140E37010(byte*);
extern "C" void InitWeapon_140FFB010(byte*, const char*);
extern "C" void UpdateWeapon_14101E1E0(byte*);
extern "C" void Spawn_140E39180(byte*);
extern "C" void WeaponTouch_140FFC660(byte*, byte*);
extern "C" void ChangeModel_140B61AB0(byte*, const char*);
extern "C" void AngleMatrix_14042CFC0(const Vector*, Matrix*);
extern "C" void RotateBounds_14042F4C0(const Matrix*, const Vector*, const Vector*, Vector*, Vector*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetBounds_140B73330(byte*, const Vector*, const Vector*);

static FORCEINLINE void SetInt(byte* self, size_t offset, int value)
{
    if (Field<int>(self, offset) != value)
    {
        Changed(self);
        Field<int>(self, offset) = value;
    }
}

// @decomp va=0x140feaff0 symbol=CreateWeapon_140FEAFF0 status=cleaned name=CreateWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* CreateWeapon_140FEAFF0(const char* name, int index,
    const Vector* origin, const Vector* angles, byte* owner, bool first, bool second)
{
    using GetWeapon = byte*(*)(byte*);
    byte* entity = Create_140CF9780("weaponx", origin, angles, owner);
    byte* weapon = entity ? Field<GetWeapon*>(entity, 0)[0x250 / 8](entity) : nullptr;
    if (!weapon)
    {
        if (entity)
            Remove_140E37010(entity + 0x40);
        return nullptr;
    }
    InitWeapon_140FFB010(weapon, name);
    SetInt(weapon, 0x1578, index);
    SetInt(weapon, 0x157c, index);
    UpdateWeapon_14101E1E0(weapon);
    if (first)
        SetInt(weapon, 0x5b4, Field<int>(weapon, 0x5b4) | 1);
    if (second)
        SetInt(weapon, 0x5b4, Field<int>(weapon, 0x5b4) | 4);
    Spawn_140E39180(weapon);
    if (!owner)
    {
        Field<void(*)(byte*, byte*)>(weapon, 0x490) = WeaponTouch_140FFC660;
        byte* data = Field<byte*>(weapon, 0x15a8);
        u16 offset = Field<u16>(data, 0x56);
        const char* model = reinterpret_cast<char*>(data + 0x6f8) + (offset ? offset : Field<u16>(weapon, 0x2776));
        ChangeModel_140B61AB0(weapon, model);
        Vector mins = Field<Vector>(weapon, 0x338);
        Vector maxs = Field<Vector>(weapon, 0x344);
        Matrix rotation;
        AngleMatrix_14042CFC0(angles, &rotation);
        RotateBounds_14042F4C0(&rotation, &mins, &maxs, &mins, &maxs);
        SetSolid_140B72690(weapon + 0x328, 2);
        SetBounds_140B73330(weapon + 0x328, &mins, &maxs);
    }
    return weapon;
}
} // namespace src_u10

// --- Merged from wc3_missile_schedule_large.cpp ---
namespace src_u11 {
// Source Engine game/shared: ScheduleMissileVelocity implementation.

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

struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        void* unused;
        float (*RandomFloat)(RandomStream*, float, float);
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;

extern "C" void MissileVelocityThink_140FCA470(byte*);

// @decomp va=0x140fca7d0 symbol=ScheduleMissileVelocity_140FCA7D0 status=cleaned name=ScheduleMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScheduleMissileVelocity_140FCA7D0(byte* self, const float* first, const float* second)
{
    self[0x24f0] = 1;
    RandomStream* rng = &g_Random_14241D000;
    Field<float>(self, 0x24f4) = rng->methods->RandomFloat(rng, 0.0f, 1.0f);
    Field<float>(self, 0x238c) = first[0];
    Field<float>(self, 0x2390) = first[1];
    Field<float>(self, 0x2394) = first[2];
    Field<float>(self, 0x24bc) = second[0];
    Field<float>(self, 0x24c0) = second[1];
    Field<float>(self, 0x24c4) = second[2];
    Schedule(self, "MissileVelocityThink", MissileVelocityThink_140FCA470);
}
} // namespace src_u11

// --- Merged from wc3_missile_spawn_large.cpp ---
namespace src_u12 {
// Source Engine game/shared: CMissile::SpawnMissile implementation.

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

using Think = void (*)(byte*);
extern "C" void SetMoveType_140CFA4A0(byte*, int, int);
extern "C" void MissileIgnite_140FC9010(byte*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

extern "C" void ProjectileSpawn_140FAA330(byte*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void MissileTouch_140FC8DC0(byte*, void*);
extern "C" void UpdateTransform_140D00790(byte*);

template<class Fn>
static FORCEINLINE Fn Method(byte* self, int offset)
{
    return Field<Fn>(Field<byte*>(self, 0), offset);
}

// @decomp va=0x140fc83c0 symbol=SpawnMissile_140FC83C0 status=cleaned name=CMissile::SpawnMissile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SpawnMissile_140FC83C0(byte* self)
{
    Method<Think>(self, 0xc0)(self);
    ProjectileSpawn_140FAA330(self);
    SetSolid_140B72690(self + 0x328, 2);
    if (Field<int>(self, 0x3a4) != 15)
    {
        MarkChanged(self);
        Field<int>(self, 0x3a4) = 15;
    }
    Field<decltype(&MissileTouch_140FC8DC0)>(self, 0x490) = MissileTouch_140FC8DC0;
    SetMoveType_140CFA4A0(self, 5, 3);
    Field<Think>(self, 0x38) = MissileIgnite_140FC9010;
    SetNextThink_140B5CEC0(self, g_ThinkGlobals_14D4EC368->time + 0.3f, nullptr);
    Method<void (*)(byte*, float)>(self, 0x4a0)(self, 200.f);

    if (self[0x4a4])
    {
        MarkChanged(self);
        self[0x4a4] = 0;
    }
    using Notify = void (*)(byte*, byte*);
    int flags = Field<int>(self, 0x234) & ~0x800;
    if (Field<int>(self, 0x234) != flags)
    {
        Method<Notify>(self, 0x6f8)(self, self + 0x234);
        Field<int>(self, 0x234) = flags;
    }
    if (Field<int>(self, 0x4a8))
    {
        MarkChanged(self);
        Field<int>(self, 0x4a8) = 0;
    }
    if (Field<int>(self, 0x488) != 100)
    {
        Method<Notify>(self, 0x7a0)(self, self + 0x488);
        Field<int>(self, 0x488) = 100;
    }
    if (Field<int>(self, 0x48c) != Field<int>(self, 0x488))
    {
        Method<Notify>(self, 0x7b8)(self, self + 0x48c);
        Field<int>(self, 0x48c) = Field<int>(self, 0x488);
    }
    Field<float>(self, 0x24ec) = 0.f;
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        UpdateTransform_140D00790(self);
    Field<float>(self, 0x238c) = Field<float>(self, 0x450);
    Field<float>(self, 0x2390) = Field<float>(self, 0x454);
    Field<float>(self, 0x2394) = Field<float>(self, 0x458);
}
} // namespace src_u12

// --- Merged from wc3_missile_time_large.cpp ---
namespace src_u13 {
// Source Engine game/shared: CMissile::MissileTravelTime implementation.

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
} // namespace src_u13

// --- Merged from wc3_regen_update_large.cpp ---
namespace src_u14 {
// Source Engine game/shared: UpdateAmmoRegen implementation.

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}


namespace
{
struct ScriptArg
{
    union { void* object; byte value; };
    int pad;
    int type;
};
struct Random
{
    void (**methods)(Random*, int);
};
}
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(byte*);
extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, ScriptArg*, void*);

extern "C" int g_RegenSeed_14172CC8C;
extern "C" int RegenAmmo_14101CFC0(byte*);
extern "C" int RegenContinuous_14101D3F0(byte*);

static FORCEINLINE void SetTime(byte* self, size_t offset, float value, byte*& globals)
{
    if (Field<float>(self, offset) != value)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, 0x200);
            globals = g_WeaponGlobals_14D4EC368;
        }
        _ReadWriteBarrier();
        Field<float>(self, offset) = value;
    }
}

// @decomp va=0x14101d800 symbol=UpdateAmmoRegen_14101D800 status=cleaned name=UpdateAmmoRegen subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int UpdateAmmoRegen_14101D800(byte* self)
{
    if (Field<volatile float>(self, 0x1548) == -2.f)
    {
        byte* globals = g_WeaponGlobals_14D4EC368;
        float time = Field<float>(globals, 0x28);
        if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
            time = Field<float>(self, 0x1200);
        SetTime(self, 0x11f4, time - Field<float>(self, 0x180c), globals);
        if (Field<float>(self, 0x1548) != -1.f)
        {
            int size = Field<int>(self, 0x1ac8);
            if (Field<int>(self, 0x1224) == (size <= 0 ? 0 : size) && Field<void*>(self, 0x1790))
            {
                if (g_Seed_141725118 != -1)
                {
                    int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_RegenSeed_14172CC8C, 0);
                    g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
                }
                ScriptArg arg;
                void* object = ScriptHandle_140B5EB70(self);
                arg.type = 0x230000;
                arg.object = object;
                InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, Field<void*>(self, 0x1790), &arg, 1, nullptr, nullptr);
                globals = g_WeaponGlobals_14D4EC368;
            }
        }
        SetTime(self, 0x1548, -1.f, globals);
    }
    if (Field<float>(self, 0x1b18) == 0.f)
        return RegenAmmo_14101CFC0(self);
    else
        return RegenContinuous_14101D3F0(self);
}
} // namespace src_u14

// --- Merged from wc3_sentry_disable_large.cpp ---
namespace src_u15 {
// Source Engine game/shared: DisableSentry implementation.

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

using Think = void (*)(byte*);
extern "C" void SentryLowerThink_14103B350(byte*);
extern "C" void SetSentryState_14103CE20(byte*, int);
extern "C" float g_SentryDelay_14172BC60;
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

extern "C" void EmptyThink_1401B3280(byte*);
extern "C" void UpdateTransform_140D00790(byte*);
extern "C" void ResetSentry_140E8F860(byte*, int);
extern "C" void SetEnemy_140EA3E40(byte*, byte*, bool);

// @decomp va=0x14103ccf0 symbol=DisableSentry_14103CCF0 status=cleaned name=DisableSentry subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DisableSentry_14103CCF0(byte* self)
{
    Field<volatile byte>(self, 0x6669) = 0;
    int flags = Field<volatile int>(self, 0x234) | 0x8000;
    if (Field<int>(self, 0x234) != flags)
    {
        using Notify = void (*)(byte*, byte*);
        Field<Notify>(Field<byte*>(self, 0), 0x6f8)(self, self + 0x234);
        Field<int>(self, 0x234) = flags;
    }
    if (Field<int>(self, 0x6654) == 1)
        Field<Think>(self, 0x38) = EmptyThink_1401B3280;
    else
    {
        if (byte(Field<u32>(self, 0x230) >> 11) & 1)
            UpdateTransform_140D00790(self);
        float pitch = Field<volatile float>(self, 0x45c);
        Field<volatile float>(self, 0x6684) = pitch;
        Field<volatile float>(self, 0x6688) = Field<volatile float>(self, 0x460);
        Field<volatile float>(self, 0x668c) = Field<volatile float>(self, 0x464);
        Field<volatile float>(self, 0x6690) = pitch;
        Field<volatile float>(self, 0x6694) = Field<volatile float>(self, 0x6688);
        Field<volatile float>(self, 0x6698) = Field<volatile float>(self, 0x668c);
        ResetSentry_140E8F860(self, 1);
        Field<Think>(self, 0x38) = SentryLowerThink_14103B350;
        SetSentryState_14103CE20(self, 4);
    }
    SetEnemy_140EA3E40(self, nullptr, true);
    SetNextThink_140B5CEC0(self, g_SentryDelay_14172BC60 + g_ThinkGlobals_14D4EC368->time, nullptr);
}
} // namespace src_u15

// --- Merged from wc3_sentry_enable_large.cpp ---
namespace src_u16 {
// Source Engine game/shared: EnableSentry implementation.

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

using Think = void (*)(byte*);
extern "C" void SentryThink_14103B470(byte*);
extern "C" void SetSentryState_14103CE20(byte*, int);
extern "C" float g_SentryDelay_14172BC60;
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

// @decomp va=0x14103cc50 symbol=EnableSentry_14103CC50 status=cleaned name=EnableSentry subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EnableSentry_14103CC50(byte* self)
{
    Field<volatile byte>(self, 0x6669) = 1;
    int flags = Field<volatile int>(self, 0x234) & ~0x8000;
    if (Field<int>(self, 0x234) != flags)
    {
        using Notify = void (*)(byte*, byte*);
        Field<Notify>(Field<byte*>(self, 0), 0x6f8)(self, self + 0x234);
        Field<int>(self, 0x234) = flags;
    }
    int state = Field<int>(self, 0x6654);
    if (state == 1 || state == 4)
    {
        Field<Think>(self, 0x38) = SentryThink_14103B470;
        SetSentryState_14103CE20(self, 3);
    }
    SetNextThink_140B5CEC0(self, g_SentryDelay_14172BC60 + g_ThinkGlobals_14D4EC368->time, nullptr);
}
} // namespace src_u16

// --- Merged from wc3_sentry_finish_large.cpp ---
namespace src_u17 {
// Source Engine game/shared: FinishSentryThink implementation.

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

using Think = void (*)(byte*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

template<class Fn>
static FORCEINLINE Fn Method(byte* self, int offset)
{
    return Field<Fn>(Field<byte*>(self, 0), offset);
}

struct SentryCallbacks
{
    void* slots[0x8b0 / 8];
    bool (*Done)(byte*);
};
extern "C" void Advance_140B466F0(byte*);
extern "C" void SentryUpdate_14103AD00(byte*);
extern "C" void StopSequence_140CCCCA0(byte*);
extern "C" void Finish_140B4E700(byte*);

// @decomp va=0x14103c820 symbol=FinishSentryThink_14103C820 status=cleaned name=FinishSentryThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FinishSentryThink_14103C820(byte* self)
{
    SetNextThink_140B5CEC0(self, g_ThinkGlobals_14D4EC368->time, nullptr);
    if (self[0x5bfc] & 0x20)
        return;
    if (self[0xdc0])
        Advance_140B466F0(self);
    Method<Think>(self, 0x8a8)(self);
    Method<void (*)(byte*, byte*)>(self, 0x8f8)(self, self);
    if (Field<int>(self, 0x6654) == 6)
        return;
    SentryUpdate_14103AD00(self);
    if (Field<SentryCallbacks*>(self, 0)->Done(self))
    {
        if (Field<float>(self, 0xff4) != 0.f)
        {
            MarkChanged(self);
            Field<float>(self, 0xff4) = 0.f;
        }
        StopSequence_140CCCCA0(self);
        Finish_140B4E700(self);
        Field<Think>(self, 0x38) = nullptr;
    }
}
} // namespace src_u17

// --- Merged from wc3_sentry_lower_large.cpp ---
namespace src_u18 {
// Source Engine game/shared: SentryLowerThink implementation.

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

using Think = void (*)(byte*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

template<class Fn>
static FORCEINLINE Fn Method(byte* self, int offset)
{
    return Field<Fn>(Field<byte*>(self, 0), offset);
}

namespace SentryOutputs
{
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
struct Output { void* methods; Variant value; void* connections; };
extern void Fire_140D0D140(Output*, Variant, byte*, byte*, float);
}
using namespace SentryOutputs;

struct SentryCallbacks
{
    void* slots[0x8b0 / 8];
    bool (*Done)(byte*);
    void* other[(0xd30 - 0x8b8) / 8];
    void (*SetActivity)(byte*, int);
};
extern "C" void Advance_140B466F0(byte*);
extern "C" void SentryUpdate_14103AD00(byte*);
extern "C" void StopSequence_140CCCCA0(byte*);
extern "C" void Finish_140B4E700(byte*);

extern "C" void EmptyThink_1401B3280(byte*);
extern "C" void SetSentryState_14103CE20(byte*, int);

// @decomp va=0x14103b350 symbol=SentryLowerThink_14103B350 status=cleaned name=SentryLowerThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SentryLowerThink_14103B350(byte* self)
{
    SetNextThink_140B5CEC0(self, g_ThinkGlobals_14D4EC368->time, nullptr);
    if (self[0x5bfc] & 0x20)
        return;
    if (self[0xdc0])
        Advance_140B466F0(self);
    Method<Think>(self, 0x8a8)(self);
    Method<void (*)(byte*, byte*)>(self, 0x8f8)(self, self);
    if (Field<int>(self, 0x6654) == 6)
        return;
    SentryUpdate_14103AD00(self);
    if (Field<int>(self, 0xd04) != 0x101)
        return Field<SentryCallbacks*>(self, 0)->SetActivity(self, 0x101);
    if (Field<SentryCallbacks*>(self, 0)->Done(self))
    {
        Variant value;
        Fire_140D0D140(reinterpret_cast<Output*>(self + 0x66d0), value, nullptr, self, 0.f);
        self[0x6668] = 0;
        Field<SentryCallbacks*>(self, 0)->SetActivity(self, 2);
        Field<Think>(self, 0x38) = EmptyThink_1401B3280;
        SetSentryState_14103CE20(self, 1);
    }
}
} // namespace src_u18

// --- Merged from wc3_sentry_state_large.cpp ---
namespace src_u19 {
// Source Engine game/shared: SetSentryState implementation.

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

using Think = void (*)(byte*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

template<class Fn>
static FORCEINLINE Fn Method(byte* self, int offset)
{
    return Field<Fn>(Field<byte*>(self, 0), offset);
}

namespace SentryOutputs
{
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
struct Output { void* methods; Variant value; void* connections; };
extern void Fire_140D0D140(Output*, Variant, byte*, byte*, float);
}
using namespace SentryOutputs;

// @decomp va=0x14103ce20 symbol=SetSentryState_14103CE20 status=cleaned name=SetSentryState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetSentryState_14103CE20(byte* self, int state)
{
    if (state == Field<int>(self, 0x6654))
        return;
    Variant value;
    Fire_140D0D140(reinterpret_cast<Output*>(self + 0x66f8), value, self, self, 0.f);
    if (Field<int>(self, 0x6654) != state)
    {
        MarkChanged(self);
        Field<int>(self, 0x6654) = state;
    }
    Field<bool>(self, 0x63f4) = state == 0 || state == 2 || state == 3;
}
} // namespace src_u19

// --- Merged from wc3_smart_can_target_large.cpp ---
namespace src_u20 {
// Source Engine game/shared: SmartAmmoCanTarget implementation.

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

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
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

extern "C" bool SameTeam_140BB6A40(int, int);

// @decomp va=0x140fb7d80 symbol=SmartAmmoCanTarget_140FB7D80 status=cleaned name=SmartAmmoCanTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmoCanTarget_140FB7D80(Entity* self, Entity* entity)
{
    Entity* target = Call<Entity*>(entity, 0x488);
    if (target)
        entity = target;
    Entity* owner = Resolve(Field<u32>(self, 0x11f0));
    if (!owner || entity == owner || Field<byte>(entity, 0x499) || (byte(Field<u32>(entity, 0xd8) >> 8) & 1))
        return false;
    if (!Call<bool>(owner, 0x2f0) && (byte(Field<u32>(entity, 0xd8) >> 9) & 1))
        return false;
    if (Field<u32>(entity, 0x4a8) > 0 || !Field<byte>(entity, 0x4a4))
        return false;
    if (!(Field<u64>(entity, 0xae8) & Field<u64>(owner, 0xae8)) || Call<bool>(entity, 0x6e8))
        return false;
    if (!Field<byte>(self, 0x236f) && Call<bool>(entity, 0x6d0, true))
        return false;
    if (Call<bool>(entity, 0x368) && Field<byte>(entity, 0x2388) && !Field<byte>(entity, 0x1ec5))
        return false;
    if (byte(Field<u32>(entity, 0xd8) >> 4) & 1)
    {
        if (SameTeam_140BB6A40(Field<int>(entity, 0x594), Field<int>(owner, 0x594)))
            return false;
        Entity* actor = Call<Entity*>(entity, 0x188);
        if (actor && !Call<bool>(actor, 0x8c0, owner, self, Field<int>(self, 0x276c)))
            return false;
    }
    else
    {
        Entity* actor = Call<Entity*>(entity, 0x188);
        if (!actor || !Call<bool>(actor, 0x8c0, owner, self, Field<int>(self, 0x276c)))
            return false;
    }
    return true;
}
} // namespace src_u20

// --- Merged from wc3_smart_tracker_count_large.cpp ---
namespace src_u21 {
// Source Engine game/shared: SmartAmmoTrackerCount implementation.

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

namespace
{
struct Trackers
{
    byte padding[0x1450];
    int count;
    u32 targets[8];
    int trackers[8];
    float expire[8];
};
}
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" float* g_Globals_14D4EC368;

// @decomp va=0x140fbb8d0 symbol=SmartAmmoTrackerCount_140FBB8D0 status=cleaned name=SmartAmmoTrackerCount subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SmartAmmoTrackerCount_140FBB8D0(const Trackers* self, Entity* entity)
{
    if (!self)
    {
        Error_1408DDB70("SmartAmmo_GetNumTrackersOnEntity(): no weapon given.\n");
        return 0;
    }
    if (!entity)
    {
        Error_1408DDB70("SmartAmmo_GetNumTrackersOnEntity(): no entity given.\n");
        return 0;
    }
    using GetTarget = Entity* (*)(Entity*);
    Entity* target = reinterpret_cast<GetTarget*>(entity->methods)[0x480 / 8](entity);
    if (target)
        entity = target;
    int total = 0;
    for (int i = 0; i < self->count; ++i)
    {
        if (Resolve(self->targets[i]) == entity && !(g_Globals_14D4EC368[4] > self->expire[i]))
            total += self->trackers[i];
    }
    return total;
}
} // namespace src_u21

// --- Merged from wc3_spread_increase_large.cpp ---
namespace src_u22 {
// Source Engine game/shared: IncreaseWeaponSpread implementation.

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

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}
namespace
{
struct State
{
    virtual void Changed(float*) = 0;
};
}
extern "C" float Zoom_140BEE700(byte*);
extern "C" bool IsDisabled_1410189A0(byte*);

static FORCEINLINE void Assign(byte* self, size_t offset, float value)
{
    float& previous = Field<float>(self, offset);
    if (previous != value)
    {
        Field<State>(self, 0x1258).Changed(&previous);
        previous = value;
    }
}

static FORCEINLINE void Increase(byte* self, byte* player, size_t offset)
{
    float delta, maximum;
    if (!Resolve(Field<u32>(player, 0x3c4)))
    {
        delta = Field<float>(self, 0x1f78 + offset);
        maximum = Field<float>(self, 0x1f90 + offset);
    }
    else if (Field<int>(player, 0x65f0) == 2)
    {
        delta = Field<float>(self, 0x1f70 + offset);
        maximum = Field<float>(self, 0x1f88 + offset);
    }
    else
    {
        delta = Field<float>(self, 0x1f68 + offset);
        maximum = Field<float>(self, 0x1f80 + offset);
    }
    float next = Field<float>(self, 0x1270 + offset) + delta;
    Assign(self, 0x1270 + offset, _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(maximum), _mm_set_ss(next))));
}

// @decomp va=0x141009030 symbol=IncreaseWeaponSpread_141009030 status=cleaned name=IncreaseWeaponSpread subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void IncreaseWeaponSpread_141009030(byte* self, byte* player)
{
    if (IsDisabled_1410189A0(self))
        return;
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    Assign(self, 0x1278, time);
    if (Zoom_140BEE700(player) < 0.5f)
        Increase(self, player, 0);
    Increase(self, player, 4);
}
} // namespace src_u22

// --- Merged from wc3_titan_goal_large.cpp ---
namespace src_u23 {
// Source Engine game/shared: CheckTitanMoveGoal implementation.

struct Vector { float x, y, z; };
struct Goal
{
    byte pad[0xb14];
    float radius;
    float expires;
    byte gap[8];
    Vector point;
};

extern "C" float* g_Globals_14D4EC368;
extern "C" void UpdatePosition_140D00790(byte*);

// @decomp va=0x14102e410 symbol=CheckTitanMoveGoal_14102E410 status=cleaned name=CheckTitanMoveGoal subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CheckTitanMoveGoal_14102E410(byte* self)
{
    using GetGoal = Goal* (*)(byte*);
    Goal* goal = (*reinterpret_cast<GetGoal**>(self))[0x480 / 8](self);
    if (goal && goal->expires > g_Globals_14D4EC368[4])
    {
        if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            UpdatePosition_140D00790(self);
        const Vector& origin = *reinterpret_cast<const Vector*>(self + 0x450);
        float x = goal->point.x - origin.x;
        float y = goal->point.y - origin.y;
        float z = goal->point.z - origin.z;
        if (x*x + y*y + z*z > goal->radius * goal->radius)
        {
            Vector& point = *reinterpret_cast<Vector*>(self + 0x5e4c);
            point.x = goal->point.x;
            point.y = goal->point.y;
            point.z = goal->point.z;
            return 90;
        }
    }
    else if (self[0x5a96])
    {
        self[0x5a96] = 0;
    }
    return 0;
}
} // namespace src_u23
