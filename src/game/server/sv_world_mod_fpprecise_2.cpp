// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <immintrin.h>
#include <intrin.h>
#include <math.h>
#include "mathlib/vector.h"
#include <cstring>
#include <cstddef>
#include "vscript/script_instance.h"
#include <string.h>

// --- Merged from agq3_prop_followers.cpp ---
namespace src_m0 {
namespace UpdateFollowers
{
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];

struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    FORCEINLINE byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[value & 65535];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Follower { int bone; Handle handle; };
struct __declspec(align(16)) Matrix { __m128 m[3]; };
struct Globals { byte pad[16]; float time; };

extern Globals* globals_14D4EC368;
extern void CalcAbsPosition_140D00790(byte*);
extern bool CheckMove_140BD1630(byte*, Matrix, const Matrix&);
extern void Invalidate_140B5DFD0(byte*, int);
extern void Reset_140CCCCA0(byte*);
extern void Update_140B4E700(byte*);
extern void Schedule_140B5CEC0(byte*, float, const char*);

template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}
}
using namespace UpdateFollowers;

// @decomp va=0x140df98b0 symbol=UpdatePropFollowers_140DF98B0 status=cleaned name=shared_vfunc_df98b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePropFollowers_140DF98B0(byte* self)
{
    using Init = void (*)(byte*);
    using Animate = void (*)(byte*, byte*);
    using BoneTransform = void (*)(byte*, int, Matrix&);
    float cycle = Field<float>(self, 0xfe4);
    if (!Field<void*>(self, 0xdd0))
        (*reinterpret_cast<Init**>(self))[277](self);
    (*reinterpret_cast<Animate**>(self))[287](self, self);
    int& count = Field<int>(self, 0x12f8);
    if (self[0xeb8])
    {
        Follower*& followers = Field<Follower*>(self, 0x1300);
        for (int i = 0; i < count; ++i)
        {
            if (!followers[i].handle.Get())
                continue;
            Matrix next;
            (*reinterpret_cast<BoneTransform**>(self))[285](self, followers[i].bone, next);
            byte* child = followers[i].handle.Get();
            if (byte(Field<u32>(child, 0x230) >> 11) & 1)
                CalcAbsPosition_140D00790(child);

            if (CheckMove_140BD1630(child, *reinterpret_cast<Matrix*>(child + 0x400), next))
            {
                if (Field<float>(self, 0xfe4) != cycle)
                {
                    Field<float>(self, 0xfe4) = cycle;
                    Invalidate_140B5DFD0(self, 8);
                    Reset_140CCCCA0(self);
                }
                Update_140B4E700(self);
                break;
            }
        }
    }
    if (count)
    {
        Globals* globals = globals_14D4EC368;
        Field<int>(self, 0x1320) = 2;
        Schedule_140B5CEC0(self, globals->time, nullptr);
    }
}
} // namespace src_m0

// --- Merged from c99b_cone_point.cpp ---
namespace src_m1 {
namespace
{
struct Vector
{
    float x, y, z;
};

struct Cone
{
    Vector origin, direction;
    float reserved, distance, cosine;
};

struct Query
{
    Cone* cone;
    byte pad[8];
    int attempts;
    byte gap[0x30c];
    Vector directions[7];
    int count;
    bool found;
};

extern "C" float g_Epsilon_163FEA524;
extern "C" bool TestPoint_140C4AA80(Vector*, Query*, int);

static DECOMP_NOINLINE bool InCone_1403190E0(Vector* point, Vector* origin, Vector* direction, float cosine, float limit)
{
    float x = point->x - origin->x;
    float y = point->y - origin->y;
    float z = point->z - origin->z;
    float projection = x * direction->x + y * direction->y + z * direction->z;
    if (projection > limit || projection <= 0.0f)
        return false;
    return projection * projection > (x * x + y * y + z * z) * (cosine * cosine);
}
}

// @decomp va=0x140c4ae50 symbol=TryConePoint_140C4AE50 status=cleaned name=TryConePoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int TryConePoint_140C4AE50(Vector* point, Query* query)
{
    Cone* cone = query->cone;
    if (!InCone_1403190E0(point, &cone->origin, &cone->direction, cone->cosine, cone->distance))
        return 0;
    float x = point->x - cone->origin.x;
    float y = point->y - cone->origin.y;
    float z = point->z - cone->origin.z;
    float squared = y * y + x * x + z * z;
    if (float(fabs(double(squared - 0.0f))) <= 0.001f)
        return 0;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    float inverse = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(distance), _mm_load_ss(&g_Epsilon_163FEA524)));
    Vector dir = {inverse * x, inverse * y, inverse * z};
    for (int i = 0; i < query->count; ++i)
    {
        Vector& v = query->directions[i];
        float d = dir.y * v.y;
        d += dir.x * v.x;
        d += dir.z * v.z;
        if (d > 0.999762f)
            return 0;
    }
    Vector& out = query->directions[query->count];
    out.x = dir.x;
    out.y = dir.y;
    out.z = dir.z;
    ++query->count;
    if (TestPoint_140C4AA80(point, query, 0))
    {
        query->found = true;
        return 1;
    }
    if (query->attempts == 10 || query->count == 7)
        return 2;
    return 0;
}
} // namespace src_m1

// --- Merged from sr11_is_offhand_resumable.cpp ---
namespace src_m2 {
extern "C" bool sub_140FEAB90(void* weapon);
extern "C" f32 retail_CWeaponX_TimeUntilReadyToFire_1007F00(void* weapon);

// @decomp va=0x141002f40 symbol=IsOffhandInInteruptResumeableState status=cleaned name=IsOffhandInInteruptResumeableState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool IsOffhandInInteruptResumeableState(u8* weapon)
{
    if (*reinterpret_cast<s32*>(weapon + 10064) == 3)
    {
        s32 state = *reinterpret_cast<s32*>(weapon + 4660);
        if (state == 0)
            return true;
        if (state == 8)
            return true;
        if ((*reinterpret_cast<u8**>(weapon + 5544))[631] || !weapon[6768] || weapon[6769])
        {
            if (state == 3)
                return true;
        }
        if (state == 14 && retail_CWeaponX_TimeUntilReadyToFire_1007F00(weapon) <= 0.0f)
            return true;
    }
    else if (weapon[6775])
    {
        if (static_cast<u32>(*reinterpret_cast<s32*>(weapon + 4660) - 15) <= 3)
            return true;
    }
    else if (sub_140FEAB90(weapon))
    {
        return true;
    }
    return false;
}
} // namespace src_m2

// --- Merged from sr7_explosion_damage_def_simple.cpp ---
namespace src_m3 {
// Explosion_DamageDefSimple implementation.

extern "C" int sub_1408DDB70(const char* fmt, ...);
extern "C" int sub_140D48BA0(
    const float* origin,
    void* attacker,
    void* inflictor,
    float innerDmg,
    float outerDmg,
    float innerRadius,
    float outerRadius,
    int dmgFlags,
    const float* vel,
    float force,
    const void* dmgInfo,
    int soundId);

extern "C" void* g_Global_14D4EC398;
extern "C" u8* g_Global_165C4D0E0;
extern "C" int g_Global_165C4D0F8;

struct ISoundMgr_ExpVtbl
{
    u8 _pad0[64];
    int (*PrecacheSound)(void* self, bool flag, const char* name, int arg3, void* arg4);
};

// @decomp va=0x140d49db0 symbol=Explosion_DamageDefSimple_Impl status=cleaned name=Explosion_DamageDefSimple_Impl subsys=server_and_world
extern "C" DECOMP_NOINLINE int Explosion_DamageDefSimple_Impl(
    int defId,
    const float* origin,
    void* attacker,
    void* inflictor,
    const float* vel)
{
    u8* def;
    if (defId < 1 || defId >= g_Global_165C4D0F8)
    {
        sub_1408DDB70("Invalid damage def id %d", defId);
        def = g_Global_165C4D0E0;
    }
    else
    {
        def = g_Global_165C4D0E0 + 288LL * defId;
    }

    float outerRadius = *reinterpret_cast<float*>(def + 260);
    if (outerRadius <= 0.0f)
        return sub_1408DDB70("outerRadius must be greater than 0");

    int soundId = -1;
    u32 packed[2];
    if (def[168] != 0)
    {
        packed[0] = *reinterpret_cast<u32*>(def + 272);
        packed[1] = static_cast<u32>(defId);
        void* soundMgr = g_Global_14D4EC398;
        soundId = (*reinterpret_cast<ISoundMgr_ExpVtbl**>(soundMgr))->PrecacheSound(
            soundMgr,
            true,
            reinterpret_cast<const char*>(def + 168),
            -1,
            nullptr);
        outerRadius = *reinterpret_cast<float*>(def + 260);
    }
    else
    {
        packed[0] = *reinterpret_cast<u32*>(def + 272);
        packed[1] = static_cast<u32>(defId);
    }

    return sub_140D48BA0(
        origin,
        attacker,
        inflictor,
        *reinterpret_cast<float*>(def + 248),
        *reinterpret_cast<float*>(def + 252),
        *reinterpret_cast<float*>(def + 256),
        outerRadius,
        *reinterpret_cast<int*>(def + 268),
        vel,
        *reinterpret_cast<float*>(def + 264),
        packed,
        soundId);
}
} // namespace src_m3

// --- Merged from sr8_ambient_generic_set_radius.cpp ---
namespace src_m4 {
struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void CalcAbsolutePosition_140D00790(void* ent);
extern "C" void SQVM_ScriptError_1408DDB70(const char* fmt, ...);

class CAmbientGeneric
{
public:
    u8 pad_00[0x58];
    s16 m_nEdictIndex;     // 0x58
    u8 pad_5A[0x1D6];
    u32 m_iEFlags;         // 0x230
    u8 pad_234[0x21C];
    Vector m_vecAbsOrigin; // 0x450
    u8 pad_45C[0x6C8];
    float m_radius;        // 0xB24
};

// @decomp va=0x140cbdeb0 symbol=CAmbientGeneric_SetRadius status=cleaned name=CAmbientGeneric::SetRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAmbientGeneric_SetRadius(CAmbientGeneric* self, float radius)
{
    if (radius < 0.0f)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(self);
        SQVM_ScriptError_1408DDB70(
            "Negative radius set for AmbientGeneric at ( %g %g %g ).\n",
            self->m_vecAbsOrigin.x,
            self->m_vecAbsOrigin.y,
            self->m_vecAbsOrigin.z);
    }
    else
    {
        if (self->m_nEdictIndex != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[self->m_nEdictIndex], 0x200);
        self->m_radius = radius;
    }
}
} // namespace src_m4

// --- Merged from zq2s_explosion.cpp ---
namespace src_m5 {
namespace
{
struct Vector { float x, y, z; };
// Explode takes a void input. The staged argument carries the scalar payload
// until the by-value copy initializes its handle and field type.
struct Variant
{
    union { int value; Vector vector; void* data; };

    unsigned handle;
    union { int type; int pendingValue; };

    Variant() : value(0) {}
    Variant(const Variant& src)
    {
        memcpy(&vector, &src.vector, sizeof(vector));
        value = src.pendingValue;
        handle = 0xffffffff;
        type = 0;
    }
};
struct Entity
{
    struct Methods
    {
        void* pad[0x98 / 8];
        void (*SetOwner)(Entity*, Entity*);
        void* gap[(0x108 - 0xa0) / 8];
        bool (*AcceptInput)(Entity*, const char*, Entity*, Entity*, Variant, int);
    }* methods;
    unsigned handle;
    byte pad[0x58 - 12];
    short index;
    byte gap[0xdd - 0x5a];
    byte mode;
    byte gap2[0x5b4 - 0xde];
    int spawnFlags;
    byte gap3[0xb28 - 0x5b8];
    const char* sprite;
    int reserved;
    unsigned ignored, other;
    int damageType[2];
    int effect;
    byte gap4[8];
    int count;
    byte gap5[0x1c];
    Vector direction;
    float scale, multiplier;
};
struct Flags { byte pad[0x40]; short entries[0x10000]; };
struct Globals { byte pad[0x78]; Flags* flags; };
struct Effects
{
    struct Methods
    {
        void* pad[8];
        int (*Lookup)(Effects*, bool, const char*, int, void*);
    }* methods;
};
extern "C" Globals* globals_14D4EC368;
extern "C" Effects* effects_14D4EC398;
extern "C" byte pool_1657893A8[];
extern "C" Entity* CreateEntityAt_140CF9780(const char*, const Vector&, const Vector&, Entity*);
extern "C" void Prepare_140E39180(Entity*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" bool KeyValue_140B5B2E0(Entity*, const char*, const char*);
extern "C" void Spawn_140D47300(Entity*);

static FORCEINLINE void SetKey(Entity* entity, const char* key, const char* text)
{
    if (!Compare_140466D30(key, "fireballsprite"))
    {
        const char* value = *text ? Intern_14047BDA0(pool_1657893A8, text) : nullptr;
        entity->sprite = value && *value ? value : nullptr;
    }
    else if (!Compare_140466D30(key, "impact_effect_table"))
    {
        if (*text)
            entity->effect = effects_14D4EC398->methods->Lookup(effects_14D4EC398, true, text, -1, nullptr);
    }
    else if (Compare_140466D30(key, "mins") && Compare_140466D30(key, "maxs"))
        KeyValue_140B5B2E0(entity, key, text);
}

static FORCEINLINE void Changed(Entity* entity)
{
    if (entity->index != -1)
    {
        _InterlockedOr16(&globals_14D4EC368->flags->entries[entity->index], 0x200);
        _ReadWriteBarrier();
    }
}
}

// @decomp va=0x140d48600 symbol=CreateExplosion_140D48600 status=cleaned name=sub_140d48600 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CreateExplosion_140D48600(const Vector& origin, const Vector& angles,
    Entity* owner, int magnitude, float innerRadius, float radius, int flags, const Vector& direction,
    float force, Entity* ignored, const u64* damageType, void* = nullptr)
{
    Entity* entity = CreateEntityAt_140CF9780("env_explosion", origin, angles, owner);
    Prepare_140E39180(entity);
    int combined = entity->spawnFlags | flags;
    if (entity->spawnFlags != combined)
    {
        Changed(entity);
        entity->spawnFlags = combined;
    }
    char text[128];
    Format_14047CBE0(text, sizeof(text), "%3d", magnitude);
    SetKey(entity, "iMagnitude", text);
    if (innerRadius != 0)
    {
        Format_14047CBE0(text, sizeof(text), "%f", innerRadius);
        SetKey(entity, "iInnerRadius", text);
    }
    if (radius != 0)
    {
        Format_14047CBE0(text, sizeof(text), "%f", radius);
        SetKey(entity, "iRadiusOverride", text);
    }
    if (force != 0)
    {
        Format_14047CBE0(text, sizeof(text), "%.3f", force);
        SetKey(entity, "DamageForce", text);
    }

    Variant input;
    int parameter = 0;
    input.value = parameter;
    if (entity->mode != 5)
    {
        if (entity->index != -1)
        {
            _InterlockedOr16(&globals_14D4EC368->flags->entries[entity->index], 0x200);
            parameter = static_cast<volatile Variant&>(input).value;
        }
        entity->mode = 5;
    }
    entity->methods->SetOwner(entity, owner);
    Spawn_140D47300(entity);
    if (ignored)
        entity->ignored = ignored->handle;
    else
        entity->ignored = 0xffffffff;
    entity->other = 0xffffffff;
    memcpy(entity->damageType, damageType, sizeof(entity->damageType));
    entity->count = 0;
    memcpy(&entity->direction.x, &direction.x, sizeof(float));
    memcpy(&entity->direction.y, &direction.y, sizeof(float));
    memcpy(&entity->direction.z, &direction.z, sizeof(float));
    entity->scale = 1.0f;
    entity->multiplier = 1.0f;
    input.pendingValue = parameter;
    entity->methods->AcceptInput(entity, "Explode", nullptr, nullptr, input, 0);
}
} // namespace src_m5

// --- Merged from zq2s_rope_visibility.cpp ---
namespace src_m6 {
namespace RopeVisibility
{
struct Slot { byte* entity; u32 serial; byte reserved[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Vector { float x, y, z; };
extern byte* medium_14241CDC8;
extern byte* far_14241D4D8;
extern void CalcAbsPosition_140D00790(byte*);
extern void UpdateVisibility_140D649B0(byte*);
extern const Vector& GetPosition_140B38600(byte*);
extern void SetAbsOrigin_140D01340(byte*, const Vector&);

static FORCEINLINE const Vector& Origin(byte* entity)
{
    if (byte(*reinterpret_cast<unsigned*>(entity + 0x230) >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    return *reinterpret_cast<Vector*>(entity + 0x450);
}

static FORCEINLINE int& Range(byte* entity)
{
    return *reinterpret_cast<int*>(entity + 0xe8);
}

static FORCEINLINE float Square(float v) { return v * v; }
}
using namespace RopeVisibility;

// @decomp va=0x140e04580 symbol=UpdateRopeVisibility_140E04580 status=cleaned name=UpdateRopeVisibility subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateRopeVisibility_140E04580(byte* rope)
{
    byte* start = reinterpret_cast<Handle*>(rope + 0xc90)->Get();
    byte* end = reinterpret_cast<Handle*>(rope + 0xc94)->Get();
    if (start && end)
    {
        const Vector& b = Origin(end);
        const Vector& a = Origin(start);
        float distance = Square(b.x - a.x) + Square(b.y - a.y) + Square(b.z - a.z);
        int range;
        if (distance < Square(*reinterpret_cast<float*>(medium_14241CDC8 + 0x68) - 1000.f))
            range = 2;
        else if (distance < Square(*reinterpret_cast<float*>(far_14241D4D8 + 0x68) - 1000.f))
            range = 3;
        else
            range = 4;
        if (range != Range(rope))
        {
            Range(rope) = range;
            UpdateVisibility_140D649B0(rope);
        }
        if (range > Range(start))
        {
            Range(start) = range;
            UpdateVisibility_140D649B0(start);
        }
        if (range > Range(end))
        {
            Range(end) = range;
            UpdateVisibility_140D649B0(end);
        }

        if (start != rope && end != rope)
        {
            const Vector& __restrict to = GetPosition_140B38600(end);
            const Vector& __restrict from = GetPosition_140B38600(start);
            Vector center;
            float x = (from.x + to.x);
            float z = (from.z + to.z);
            center.x = x * 0.5f;
            float y = (from.y + to.y);
            center.y = y * 0.5f;
            center.z = z * 0.5f;
            SetAbsOrigin_140D01340(rope, center);
        }
    }
}
} // namespace src_m6

// --- Merged from zq2s_script_mover_unparented.cpp ---
namespace src_m7 {
// Start a script mover in world space after validating its destination and timing.

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x64];
    struct Flags { byte pad[0x40]; short bits[65536]; }* flags;
};
struct Mover;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void UpdateMovement_140C217E0(Mover*, bool);

struct Vector { float x, y, z; };
extern "C" bool sub_14088fdd0(float, float, float);
extern "C" bool VectorIsValid_1401F9060(const Vector&);
extern "C" const Vector& Entity_AbsOrigin(Mover*);
struct Entry { Mover* entity; u32 serial; byte pad[36]; };
extern "C" Entry g_entities_14241F1A8[];
struct Mover
{
    struct Methods
    {
        void* slots[0xf8 / 8];
        void (*SetParent)(Mover*, Mover*, int);
        void* slots2[(0x9c0 - 0x100) / 8];
        void (*Start)(Mover*);
    }* volatile methods;
    u32 handle;
    byte pad[0x58 - 12];
    short index;
    byte pad2[0x2fc - 0x5a];
    int attachment;
    byte pad3[16];
    volatile u32 parent;
    byte pad4[0x14dc - 0x314];
    int moveMode;
    bool useLocal;
    byte pad6[3];
    Vector start;
    Vector end;
    float startTime;
    float endTime, accel, decel;
    Vector first, second;
    byte pad9[0x15cc - 0x1524];
    bool physics;
    volatile u32 oldParent;
    volatile int oldAttachment;

    Mover* GetParent() const
    {
        u32 value = parent;
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_entities_14241F1A8[u16(value)];
        Mover* ptr = entry.serial == value >> 16 ? entry.entity : nullptr;
        return reinterpret_cast<Mover*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(ptr))));
    }

    FORCEINLINE void Changed()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[id], 0x200);
    }

    FORCEINLINE void Set(Vector& dest, const Vector& source)
    {
        if (source.x != dest.x || source.y != dest.y || source.z != dest.z)
        {
            Changed();
            dest.x = source.x;
            _WriteBarrier();
            dest.y = source.y;
            dest.z = source.z;
        }
    }
};
}

// @decomp va=0x140c23150 symbol=MoveUnparented_140C23150 status=cleaned name=MoveUnparented subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveUnparented_140C23150(Mover* __restrict self, const Vector& dest, float duration, float accel, float decel)
{
    if (self->physics)
        return DevWarning_8ddb70("This function is not valid with physics-movement script movers.\n");
    if (!sub_14088fdd0(duration, accel, decel))
        return;
    if (!VectorIsValid_1401F9060(dest))
        return DevWarning_8ddb70("Destination isn't finite (%g, %g, %g)\n", dest.x, dest.y, dest.z);
    const float limit = 131072.0f;
    if (!(dest.x >= -limit && dest.x <= limit && dest.y >= -limit &&
          dest.y <= limit && dest.z >= -limit && dest.z <= limit))
        return DevWarning_8ddb70("Destination is outside max range of %g (%g, %g, %g)\n", 65536.0, dest.x, dest.y, dest.z);

    UpdateMovement_140C217E0(self, true);
    if (self->moveMode != 2)
    {
        self->Changed();
        self->moveMode = 2;
    }
    self->Set(self->start, Entity_AbsOrigin(self));
    const float& time = g_globals_14D4EC368->time;
    if (self->startTime != time)
    {
        self->Changed();
        self->startTime = time;
    }
    float endTime = g_globals_14D4EC368->time + duration;
    if (self->endTime != endTime)
    {
        self->Changed();
        self->endTime = endTime;
    }
    self->Set(self->end, dest);
    if (self->accel != accel)
    {
        self->Changed();
        self->accel = accel;
    }
    if (self->decel != decel)
    {
        self->Changed();
        self->decel = decel;
    }

    // Preserve the attachment and validated parent handle before detaching.
    self->oldAttachment = self->attachment;
    Mover* parent = self->GetParent();
    self->oldParent = parent ? parent->handle : ~0u;
    self->methods->SetParent(self, nullptr, -1);
    self->methods->Start(self);
}
} // namespace src_m7

// --- Merged from zqnt_dissolvethink.cpp ---
namespace src_m8 {
namespace
{
struct Vector { float x, y, z; };
struct Entity;
struct Methods
{
    void* prefix[0xf8 / 8];
    void (*SetParent)(Entity*, Entity*, int);
    void* gap[(0x188 - 0x100) / 8];
    Entity* (*Animating)(Entity*);
    void* extra[(0x2e8 - 0x190) / 8];
    bool (*IsPlayer)(Entity*);
    void* tail[(0x6f8 - 0x2f0) / 8];
    void (*Changed)(Entity*, void*);
};
struct Entity
{
    Methods* methods;
    unsigned handle;
    byte pad[0x38 - 0xc];
    void (*think)(Entity*);
    byte pad0[0x18];
    short index;
    byte reserved[0x68 - 0x5a];
    const char* model;
    void* extra;
    const char* className;
    byte gap[0xdc - 0x80];
    byte renderFx, mode;
    short modelIndex;
    byte color[4];
    byte pad1[0x230 - 0xe4];
    unsigned eflags, flags;
    const char* name;
    byte gap2[0x310 - 0x240];
    unsigned parent;
    byte padToHealth[0x48c - 0x314];
    int health;
    byte pad2[9];
    byte dead;
    byte pad3[0x4c4 - 0x49a];
    int state;
    byte padToLocal[0x554 - 0x4c8];
    Vector local;
    byte pad4[0x578 - 0x560];
    unsigned key;
    Entity* prev;
    Entity* next;
    byte pad5[0x5c0 - 0x590];
    unsigned effect;
    byte pad6[0xb10 - 0x5c4];
    float start;
    float fadeStart;
    byte pad7[0xb24 - 0xb18];
    float fadeOut, duration;
    byte padToKill[0xb38 - 0xb2c];
    bool kill;
    int type;
    Vector origin;
    int magnitude;
    byte pad8[0xd00 - 0xb50];
    float dissolveTime;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x30]; float interval; byte gap2[0x30]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
static FORCEINLINE void Changed(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
}

template<class T>
static FORCEINLINE void Assign(Entity* self, T& field, T value)
{
    if (field != value)
    {
        Changed(self);
        field = value;
    }
}
struct Damage { u64 fields[16]; };
extern "C" void InitDamage_140C37940(Damage*, Entity*, Entity*, float, unsigned);
extern "C" void ApplyDamage_140CE7940(Entity*, Damage*);

struct Slot { Entity* entity; unsigned serial; byte pad[36]; };
extern "C" Slot g_Entries_14241F1A8[];
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern "C" void Remove_140E37010(void*);

template<class Index>
static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Entries_14241F1A8[handle == ~0u ? Index(65535) : Index(handle & 65535)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

}

// @decomp va=0x140d36620 symbol=DissolveThink_140D36620 status=cleaned name=CEntityDissolve::DissolveThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void DissolveThink_140D36620(Entity* self)
{
    Entity* parent;
    if (Resolve<int>(self->parent))
    {
        Entity* entity = Resolve<unsigned>(self->parent);
        parent = entity->methods->Animating(entity);
    }
    else
        parent = nullptr;
    if (!self->model && !parent)
        return;
    if (!parent)
    {
        Remove_140E37010(self->pad0);
        return;
    }
    if (parent->flags & 0x2000000)
        Assign(self, self->color[3], byte(0));
    float elapsed = g_server_14D4EC368->time - self->start;
    if (elapsed < self->fadeStart)
        SetNextThink_140B5CEC0(self, self->fadeStart + self->start, nullptr);
    else if (elapsed >= self->duration + self->fadeOut)
    {
        Assign(parent, parent->state, 0);
        if (self->kill)
        {
            if (!parent->dead && self->health > 0)
            {
                Damage damage;
                InitDamage_140C37940(&damage, self, self, 10000.0f, 0x200419);
                ApplyDamage_140CE7940(parent, &damage);
            }
            else if (!parent->methods->IsPlayer(parent))
                Remove_140E37010(parent->pad0);
        }
        else
        {
            unsigned next = parent->flags & ~0x1000000;
            if (parent->flags != next)
            {
                unsigned* field = &parent->flags;
                Entity* owner = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(field) - offsetof(Entity, flags));
                owner->methods->Changed(owner, field);
                parent->flags = next;
            }
        }
        Remove_140E37010(self->pad0);
    }
    else
        SetNextThink_140B5CEC0(self, g_server_14D4EC368->time + g_server_14D4EC368->interval, nullptr);
}
} // namespace src_m8

// --- Merged from zqnt_hullfilter.cpp ---
namespace src_m9 {
// Squirrel binding performing a filtered hull trace and returning a result table.

namespace
{
using namespace ScriptBinding;
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    float flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" bool Validate_140C484F0(Vector*, Vector*);
struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Entity;
struct List
{
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    s64 count;
};
struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
    ~Filter();
};
extern "C" void* g_Methods_1414F65B8;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" bool Populate_140C48C30(VM*, int, Filter*);
extern "C" void Add_1408FE730(List*);
extern "C" void Destroy_140716530(Filter*);
inline Filter::~Filter() { Destroy_140716530(this); }
extern "C" int g_ResultType_142394D18;
extern "C" void NewTable_141063280(VM*, int);
extern "C" void WriteTraceResult_140C488F0(VM*, Trace*);
}

// @decomp va=0x140c4a150 symbol=TraceHullFiltered_140C4A150 status=cleaned name=TraceHullFiltered subsys=server_and_world
extern "C" DECOMP_NOINLINE int TraceHullFiltered_140C4A150(VM* vm)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    Vector* mins = VectorArg(vm->args[3]);
    Vector* maxs = VectorArg(vm->args[4]);
    if (!Validate_140C484F0(mins, maxs))
        return -1;
    int mask = 0x2400b;
    if (count >= 7 && (vm->args[6].type & 0x4000000))
        mask = vm->args[6].type == 0x5000004 ? int(vm->args[6].number) : vm->args[6].integer;
    Vector axis = {0, 0, 1};
    Vector* up = &axis;
    if (count >= 9)
    {
        up = reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&vm->args[8]) + 4);
        if (vm->args[8].type != 0x40000)
        {
            up = reinterpret_cast<Vector*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        }
    }
    void* other = nullptr;
    Value arg;
    if (count >= 10)
    {
        __m128 tag = _mm_loadu_ps(reinterpret_cast<float*>(&vm->args[9]));
        _mm_storeu_ps(reinterpret_cast<float*>(&arg), tag);
        other = arg.type == 0x1000001 ? nullptr : CastType(_mm_cvtss_f32(tag), &arg, &g_EntityTag_1423A29D0);
    }
    alignas(16) Filter filter;
    filter.excluded.entries = filter.excluded.local;
    filter.table = &g_Methods_1414F65B8;
    filter.first = nullptr;
    filter.ignore = nullptr;
    filter.group = 0;
    filter.flags = 0;
    filter.excluded.capacity = 16;
    filter.excluded.grow = -1;
    filter.excluded.reserved = 0;
    filter.excluded.count = 0;
    if (other)
        filter.ignore = other;
    if (count >= 6)
    {
        if (vm->args[5].type == 0x8000040)
        {
            if (!Populate_140C48C30(vm, 6, &filter))
            {
                Warn_1408DDB70("Could not create TraceFilter with array parameter ignoreEnts. Make sure array only contains valid entities");
                return -1;
            }
        }
        else
        {
            void* ignore;
            bool valid;
            if (vm->args[5].type == 0x1000001)
            {
                ignore = nullptr;
                valid = true;
            }
            else
            {
                arg = vm->args[5];
                ignore = CastType(vm->args, &arg, &g_EntityTag_1423A29D0);
                valid = ignore != nullptr;
            }
            if (valid)
            {
                Add_1408FE730(&filter.excluded);
                filter.excluded.entries[0] = static_cast<Entity*>(ignore);
            }
            else
            {
                Warn_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
                return -1;
            }
        }
    }
    if ((mask & 0x40000000) && (maxs->x != mins->x || maxs->y != mins->y || maxs->z != mins->z))
        mask &= ~0x40000000;
    Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray, start, end, mins, maxs, up);
    ray.user = nullptr;
    Trace trace;
    g_EngineTrace_14D4EC380->TraceRay(&ray, mask, &filter, &trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
        DrawTrace_140B37D60(&trace, end);
    NewTable_141063280(vm, g_ResultType_142394D18);
    WriteTraceResult_140C488F0(vm, &trace);
    return 1;
}
} // namespace src_m9

// --- Merged from zqnt_hullfraction.cpp ---
namespace src_m10 {
// Squirrel binding performing a hull trace and returning only the hit fraction.

namespace
{
using namespace ScriptBinding;
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    u32 flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" bool Validate_140C484F0(Vector*, Vector*);
struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Filter
{
    void** table;
    int group;
    void* ignore;
    void* second;
    int flags;
};

extern "C" void* g_FilterTable_1414F5BE0;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void PushFloat_141061DA0(VM*, float);
}

// @decomp va=0x140c486d0 symbol=Script_TraceHullFraction_140C486D0 status=cleaned name=Script_TraceHullFraction subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_TraceHullFraction_140C486D0(VM* vm)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    Vector* mins = VectorArg(vm->args[3]);
    Vector* maxs = VectorArg(vm->args[4]);
    union { Value arg; Vector up; };
    void* ignore;
    bool valid;
    if (vm->args[5].type == 0x1000001)
    {
        ignore = nullptr;
        valid = true;
    }
    else
    {
        arg = vm->args[5];
        ignore = CastType(vm, &arg, &g_EntityTag_1423A29D0);
        valid = ignore != nullptr;
    }
    if (valid)
    {
        void* other = nullptr;
        if (count >= 7)
        {
            arg = vm->args[6];
            other = arg.type == 0x1000001 ? nullptr : CastType(vm->args, &arg, &g_EntityTag_1423A29D0);
        }
        if (!Validate_140C484F0(mins, maxs))
            return 0;
        up.x = 0;
        up.y = 0;
        up.z = 1;
        Ray ray;
        ray.transform = nullptr;
        InitHullRay_140229510(&ray, start, end, mins, maxs, &up);
        Filter filter;
        ray.user = nullptr;
        filter.table = &g_FilterTable_1414F5BE0;
        filter.ignore = ignore;
        filter.group = 0;
        filter.flags = 0;
        filter.second = other;
        Trace trace;
        g_EngineTrace_14D4EC380->TraceRay(&ray, 0x2000b, &filter, &trace);
        if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
            DrawTrace_140B37D60(&trace, end);
        const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(vm));
        if (trace.fractionLeftSolid != 0 && trace.startSolid)
            PushFloat_141061DA0(reinterpret_cast<VM*>(_mm_cvtsi128_si64(address)), 0.0f);
        else
            PushFloat_141061DA0(reinterpret_cast<VM*>(_mm_cvtsi128_si64(address)), trace.fraction);
        return 1;
    }
    else
    {
        Warn_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
        return -1;
    }
}
} // namespace src_m10

// --- Merged from zqnt_projctor.cpp ---
namespace src_m11 {
namespace
{
struct RandomStream
{
    struct Methods { void (*SetSeed)(RandomStream*, int); int (*GetSeed)(RandomStream*); }* methods;
};
}

extern "C" byte g_ProjectileMethods_1415A2BA0[];
extern "C" byte* g_Globals_14D4EC368;
extern "C" RandomStream g_Random_14241D000[];
extern "C" byte g_Projectiles_1427D1440[];
extern "C" void BaseCtor_140CC4A10(byte*);
extern "C" void SetSolidFlags_140B72A90(byte*, int);
extern "C" void Append_1401E97E0(byte*, byte* const*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void Changed(byte* self, short mask)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_Globals_14D4EC368, 0x78) + 0x20 + index, mask);
}

// @decomp va=0x140fa9f40 symbol=ProjectileCtor_140FA9F40 status=cleaned name=ProjectileCtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* ProjectileCtor_140FA9F40(byte* self)
{
    BaseCtor_140CC4A10(self);
    const short mask = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0x200));
    Field<byte*>(self, 0) = g_ProjectileMethods_1415A2BA0;
    Field<int volatile>(self, 0x1204) = 0;
    Field<float volatile>(self, 0x1220) = 0.f;
    Field<int volatile>(self, 0x1224) = -1;
    Field<u16 volatile>(self, 0x1420) = 65535;
    Field<byte* volatile>(self, 0x2408) = self + 0x2428;
    Field<u64 volatile>(self, 0x2410) = 16;
    Field<s64 volatile>(self, 0x2418) = -1;
    Field<u64 volatile>(self, 0x2420) = 0;
    Field<u64 volatile>(self, 0x2468) = 0;
    Field<int volatile>(self, 0x2478) = 0;
    Field<int volatile>(self, 0x247c) = -1;
    _ReadWriteBarrier();
    if (Field<int>(self, 0x544) != 11)
    {
        Changed(self, mask);
        Field<int>(self, 0x544) = 11;
    }
    byte* globals = g_Globals_14D4EC368;
    Field<int>(self, 0x540) = 0x800;
    float time = Field<float>(globals, 0x10);
    Field<float>(self, 0x23c8) = time;
    _WriteBarrier();
    if (Field<float>(self, 0x1220) != time)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, mask);
            time = Field<float>(self, 0x23c8);
            globals = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(g_Globals_14D4EC368))));
        }
        Field<float>(self, 0x1220) = time;
    }
    if (Field<int>(self, 0x1210))
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, mask);
        }
        Field<int>(self, 0x1210) = 0;
    }
    byte* collision = self + 0x328;
    SetSolidFlags_140B72A90(collision, Field<int>(collision, 0x28) | 0x1000);
    byte* member = self;
    Append_1401E97E0(g_Projectiles_1427D1440, &member);
    Field<int>(self, 0x23e0) = g_Random_14241D000->methods->GetSeed(g_Random_14241D000);
    self[0x2400] = 1;
    Field<float>(self, 0x5bc) = 1000000.f;
    _ReadWriteBarrier();
    if (Field<float>(self, 0x5c4) != 1000000.f)
    {
        Changed(self, mask);
        Field<float>(self, 0x5c4) = 1000000.f;
    }
    Field<u32>(self, 0x230) &= ~0x200000u;
    return self;
}
} // namespace src_m11

// --- Merged from zqnt_queryhull.cpp ---
namespace src_m12 {
// Squirrel binding performing a server hull trace and returning a hit result table.

namespace
{
using namespace ScriptBinding;
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    float flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" bool Validate_140C484F0(Vector*, Vector*);
extern "C" void TraceHull_140B37E10(Vector*, Vector*, Vector*, Vector*, Vector*, int, int, void*, int, void*, void*);
struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Entity;
struct List
{
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    int count, index;
};
struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
};
extern "C" void* g_Methods_1414F5C48;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" bool Populate_140C48C30(VM*, int, Filter*);
extern "C" void Destroy_140716530(Filter*);
extern "C" int g_ResultType_142394D18;
extern "C" void NewTable_141063280(VM*, int);
extern "C" void WriteTraceResult_140C488F0(VM*, Trace*);
}

// @decomp va=0x140c4a470 symbol=ScriptTraceHull_140C4A470 status=cleaned name=ScriptTraceHull subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTraceHull_140C4A470(VM* vm)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    Vector* mins = VectorArg(vm->args[3]);
    Vector* maxs = VectorArg(vm->args[4]);
    if (!Validate_140C484F0(mins, maxs))
        return -1;
    int mask = 0x2400b;
    if (count >= 7 && (vm->args[6].type & 0x4000000))
        mask = vm->args[6].type == 0x5000004 ? int(vm->args[6].number) : vm->args[6].integer;
    int group = 0;
    if (count >= 8 && (vm->args[7].type & 0x4000000))
        group = vm->args[7].type == 0x5000004 ? int(vm->args[7].number) : vm->args[7].integer;
    Vector axis = {0, 0, 1};
    Vector* up = &axis;
    if (count >= 9)
    {
        up = reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&vm->args[8]) + 4);
        if (vm->args[8].type != 0x40000)
        {
            up = reinterpret_cast<Vector*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        }
    }
    void* other = nullptr;
    Value arg;
    if (count >= 10)
    {
        __m128 tag = _mm_loadu_ps(reinterpret_cast<float*>(&vm->args[9]));
        _mm_storeu_ps(reinterpret_cast<float*>(&arg), tag);
        other = arg.type == 0x1000001 ? nullptr : CastType(_mm_cvtss_f32(tag), &arg, &g_EntityTag_1423A29D0);
    }
    if ((mask & 0x40000000) && (maxs->x != mins->x || maxs->y != mins->y || maxs->z != mins->z))
        mask &= ~0x40000000;
    Trace trace;
    if (count >= 6)
    {
        if (vm->args[5].type == 0x8000040)
        {
            alignas(16) Filter filter;
            filter.table = &g_Methods_1414F5C48;
            filter.group = 0;
            filter.first = nullptr;
            filter.flags = group;
            filter.excluded.entries = filter.excluded.local;
            filter.ignore = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
            filter.excluded.capacity = 16;
            filter.excluded.grow = -1;
            filter.excluded.reserved = 0;
            filter.excluded.count = 0;
            filter.excluded.index = 0;
            if (!Populate_140C48C30(vm, 6, &filter))
            {
                Warn_1408DDB70("Could not create TraceFilter with array parameter ignoreEnts. Make sure array only contains valid entities");
                Destroy_140716530(&filter);
                return -1;
            }
            if (other)
                filter.ignore = other;
            Ray ray;
            ray.transform = nullptr;
            InitHullRay_140229510(&ray, start, end, mins, maxs, up);
            ray.user = nullptr;
            g_EngineTrace_14D4EC380->TraceRay(&ray, mask, &filter, &trace);
            if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
                DrawTrace_140B37D60(&trace, end);
            Destroy_140716530(&filter);
        }
        else
        {
            void* ignore;
            bool valid;
            if (vm->args[5].type == 0x1000001)
            {
                ignore = nullptr;
                valid = true;
            }
            else
            {
                arg = vm->args[5];
                ignore = CastType(vm->args, &arg, &g_EntityTag_1423A29D0);
                valid = ignore != nullptr;
            }
            if (valid)
                TraceHull_140B37E10(start, end, mins, maxs, up, 0, mask, ignore, group, &trace, other);
            else
            {
                Warn_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
                return -1;
            }
        }
    }
    else
    {
        TraceHull_140B37E10(start, end, mins, maxs, up, 0, mask, nullptr, group, &trace, other);
    }
    NewTable_141063280(vm, g_ResultType_142394D18);
    WriteTraceResult_140C488F0(vm, &trace);
    return 1;
}
} // namespace src_m12

// --- Merged from zqnt_recordcontact.cpp ---
namespace src_m13 {
namespace ServerCollisionRecord
{
struct Vector
{
    float x,y,z;
    FORCEINLINE void Copy(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct Surface
{
    int (**vtable)(Surface*);
    byte pad[0x94];
    float lastTime;
};
struct Record
{
    Surface* surface[2];
    int material[2];
    bool active, processed;
    float elapsed, speed;
    Vector normal, point;
    Vector velocity[2], angular[2];
};
struct Object
{
    byte pad[0x220];
    Vector velocity;
    float w;
    Vector angular;
    byte gap[0x34];
    Surface* surface;
    byte tail[16];
    Record records[2];
};
struct Contact
{
    byte pad[0x30];
    Vector point;
    float w;
    Vector normal;
    byte gap[0x58];
    byte material;
};

extern "C" float g_Time_165DB1CA0;
extern "C" Vector g_Zero_167215060;

FORCEINLINE void Capture(Record* record, int index, Object* object)
{
    record->surface[index] = object->surface;
    record->material[index] = object->surface->vtable[0xf8/8](object->surface);
    record->velocity[index].Copy(object->velocity);
    record->angular[index].Copy(object->angular);
}

// @decomp va=0x140f62ea0 symbol=RecordCollision_140F62EA0 status=cleaned name=RecordCollision subsys=particles
extern "C" DECOMP_NOINLINE void RecordCollision_140F62EA0(Object* self, Object* other, float speed, const Contact& contact)
{
    Record* best = nullptr;
    for (size_t i=0; i<2; ++i)
    {
        Record* record = &self->records[i];
        if (!record->surface[0])
        {
            best = record;
            break;
        }
        if (record->surface[1] == (other ? other->surface : nullptr))
        {
            if (record->speed >= speed)
                return;
            best = record;
            break;
        }
        if (!(record->speed >= speed) && (!best || best->speed > record->speed))
            best = record;
    }
    if (!best)
        return;
    best->elapsed = g_Time_165DB1CA0 - self->surface->lastTime;
    self->surface->lastTime = g_Time_165DB1CA0;
    Capture(best,0,self);
    if (other)
        Capture(best,1,other);
    else
    {
        best->surface[1] = nullptr;
        best->material[1] = contact.material;
        best->velocity[1].Copy(g_Zero_167215060);
        best->angular[1].Copy(g_Zero_167215060);
    }
    best->speed = speed;
    best->active = true;
    best->processed = false;
    best->point.Copy(contact.point);
    best->normal.Copy({-contact.normal.x,-contact.normal.y,-contact.normal.z});
}
}
} // namespace src_m13

// --- Merged from zqnt_spawnpiece.cpp ---
namespace src_m14 {
namespace PhysicsPiece
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* globals_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(globals_14D4EC368->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

struct Vector { float x,y,z; };
extern byte* disableFlag_1427B2838;
extern byte* Create_140CF9780(const char*, const Vector&, const Vector&, byte*);
extern byte base_142895798;
extern byte breakable_142896340;
extern byte* DynamicCast_14119FA5C(byte*, int, void*, void*, int);
extern byte pool_1657893A8;
extern const char* Intern_14047BDA0(byte*, const char*);
extern void SetModel_140B61AB0(byte*, const char*);

template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}
}
using namespace PhysicsPiece;

// @decomp va=0x140e006c0 symbol=SpawnPhysicsPiece_140E006C0 status=cleaned name=sub_140e006c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* SpawnPhysicsPiece_140E006C0(byte* owner, byte* model, const Vector& origin, const Vector& angles, byte* context)
{
    byte* entity = Create_140CF9780("prop_physics", origin, angles, owner);
    if (entity)
    {
        if (owner)
        {
            Set(entity, 0x5b4, Field<int>(entity, 0x5b4) | Field<int>(owner, 0x5b4));
            Set(entity, 0x5b4, Field<int>(entity, 0x5b4) & ~8);
        }
        Field<int>(entity, 0x1270) = Field<int>(context, 0x20);
        if (byte* prop = DynamicCast_14119FA5C(owner, 0, &base_142895798, &breakable_142896340, 0))
        {
            Field<int>(entity, 0x128c) = Field<int>(prop, 0x128c);
            Field<int>(entity, 0x1290) = Field<int>(prop, 0x1290);
            Field<int>(entity, 0x1294) = Field<int>(prop, 0x1294);
            Field<int>(entity, 0x1298) = Field<int>(prop, 0x1298);
        }

        const char* name = reinterpret_cast<const char*>(model + 12);
        name = name && *name ? Intern_14047BDA0(&pool_1657893A8, name) : nullptr;
        if (!name || !*name)
            name = nullptr;
        Field<const char*>(entity, 0x68) = name;
        SetModel_140B61AB0(entity, name ? name : "");
        Set(entity, 0x3a4, Field<int>(model, 0x41c));
        float scale = Field<float>(model, 0x410);
        if (scale > 0)
        {
            Field<float>(entity, 0x5bc) = scale;
            Set(entity, 0x5c4, scale);
        }
        if (Field<float>(model, 0x40c) != 0)
            Set(entity, 0x5b4, Field<int>(entity, 0x5b4) | 0x400000);

        using Spawn = void (*)(byte*);
        (*reinterpret_cast<Spawn**>(entity))[23](entity);
        if (Field<int>(disableFlag_1427B2838, 0x6c))
        {
            if (byte* physics = Field<byte*>(entity, 0x3b8))
            {
                using GetFlags = u16 (*)(byte*);
                using SetFlags = void (*)(byte*, u16);
                u16 flags = (*reinterpret_cast<GetFlags**>(physics))[22](physics);
                flags &= ~0x1000;
                (*reinterpret_cast<SetFlags**>(physics))[21](physics, flags);
            }
        }
    }
    return entity;
}
} // namespace src_m14

// --- Merged from zqnt_tracearray.cpp ---
namespace src_m15 {
// Squirrel binding tracing a line and returning an array of hit server entities.

namespace
{
using namespace ScriptBinding;
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    float flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}


struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Entity;
struct List
{
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    int count, index;
};
struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
    List hits;
};
extern "C" void* g_Methods_1414EB5B0;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(Entity*);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void Destroy_1408B66D0(Filter*);
}

// @decomp va=0x140c49900 symbol=TraceEntities_140C49900 status=cleaned name=TraceEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int TraceEntities_140C49900(VM* vm)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    int mask = 0x46404033;
    if (count >= 4 && (vm->args[3].type & 0x4000000))
        mask = vm->args[3].type == 0x5000004 ? int(vm->args[3].number) : vm->args[3].integer;
    int flags = 0;
    if (count >= 5 && (vm->args[4].type & 0x4000000))
        flags = vm->args[4].type == 0x5000004 ? int(vm->args[4].number) : vm->args[4].integer;
    void* ignore = nullptr;
    if (count >= 6)
    {
        Value arg = vm->args[5];
        if (arg.type != 0x1000001)
            ignore = CastType(ignore, &arg, &g_EntityTag_1423A29D0);
    }
    Filter filter;
    filter.group = 0;
    filter.first = nullptr;
    filter.ignore = ignore;
    filter.flags = flags;
    filter.excluded.entries = filter.excluded.local;
    filter.table = &g_Methods_1414EB5B0;
    filter.excluded.capacity = 16;
    filter.excluded.grow = -1;
    filter.excluded.reserved = 0;
    filter.excluded.count = 0;
    filter.excluded.index = 0;
    filter.hits.entries = filter.hits.local;
    filter.hits.capacity = 16;
    filter.hits.grow = -1;
    filter.hits.reserved = 0;
    filter.hits.count = 0;
    filter.hits.index = 0;
    Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, end);
    ray.tail = 0;
    ray.flags = 0;
    Trace trace;
    g_EngineTrace_14D4EC380->TraceRay(&ray, mask, &filter, &trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
        DrawTrace_140B37D60(&trace, end);
    NewArray_141062040(vm, 0);
    s64 size = filter.hits.count;
    for (s64 i = 0; i < size; ++i)
    {
        auto* entity = filter.hits.entries[i];
        if (!entity)
            continue;
        if (Value* instance = GetInstance_140B5EB70(entity))
        {
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
    }
    Destroy_1408B66D0(&filter);
    return 1;
}
} // namespace src_m15

// --- Merged from zqnt_traceline.cpp ---
namespace src_m16 {
// Squirrel binding performing a server line trace and returning a hit result table.

namespace
{
using namespace ScriptBinding;
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    float flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}


struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Entity;
struct List
{
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    int count, index;
};
struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
};
extern "C" void* g_Methods_1414F5C48;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void TraceLine_140C41E00(Vector*, Vector*, int, void*, int, int, int, Trace*, void*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" bool Populate_140C48C30(VM*, int, Filter*);
extern "C" void Destroy_140716530(Filter*);
extern "C" int g_ResultType_142394D18;
extern "C" void NewTable_141063280(VM*, int);
extern "C" void WriteTraceResult_140C488F0(VM*, Trace*);
}

// @decomp va=0x140c48e60 symbol=ScriptTraceLine_140C48E60 status=cleaned name=ScriptTraceLine subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTraceLine_140C48E60(VM* vm, int options)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    int mask = 0x2400b;
    if (count >= 5 && (vm->args[4].type & 0x4000000))
        mask = vm->args[4].type == 0x5000004 ? int(vm->args[4].number) : vm->args[4].integer;
    int group = 0;
    if (count >= 6 && (vm->args[5].type & 0x4000000))
        group = vm->args[5].type == 0x5000004 ? int(vm->args[5].number) : vm->args[5].integer;
    void* other = nullptr;
    Value arg;
    if (count >= 7)
    {
        __m128 tag = _mm_loadu_ps(reinterpret_cast<float*>(&vm->args[6]));
        _mm_storeu_ps(reinterpret_cast<float*>(&arg), tag);
        other = arg.type == 0x1000001 ? nullptr : CastType(_mm_cvtss_f32(tag), &arg, &g_EntityTag_1423A29D0);
    }
    Trace trace;
    if (count >= 4)
    {
        if (vm->args[3].type == 0x8000040)
        {
            alignas(16) Filter filter;
            filter.table = &g_Methods_1414F5C48;
            filter.group = 0;
            filter.first = nullptr;
            filter.flags = group;
            filter.excluded.entries = filter.excluded.local;
            filter.ignore = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
            filter.excluded.capacity = 16;
            filter.excluded.grow = -1;
            filter.excluded.reserved = 0;
            filter.excluded.count = 0;
            filter.excluded.index = 0;
            if (other)
                filter.ignore = other;
            if (!Populate_140C48C30(vm, 4, &filter))
            {
                Warn_1408DDB70("Could not create TraceFilter with array parameter ignoreEnts. Make sure array only contains valid entities");
                Destroy_140716530(&filter);
                return -1;
            }
            Ray ray;
            ray.transform = nullptr;
            InitLineRay_1401D1EB0(&ray, start, end);
            ray.tail = options;
            ray.flags = 0;
            g_EngineTrace_14D4EC380->TraceRay(&ray, mask, &filter, &trace);
            if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
                DrawTrace_140B37D60(&trace, end);
            Destroy_140716530(&filter);
        }
        else
        {
            void* ignore;
            bool valid;
            if (vm->args[3].type == 0x1000001)
            {
                ignore = nullptr;
                valid = true;
            }
            else
            {
                arg = vm->args[3];
                ignore = CastType(vm->args, &arg, &g_EntityTag_1423A29D0);
                valid = ignore != nullptr;
            }
            if (valid)
                TraceLine_140C41E00(start, end, mask, ignore, group, options, 0, &trace, other);
            else
            {
                Warn_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
                return -1;
            }
        }
    }
    else
    {
        TraceLine_140C41E00(start, end, mask, nullptr, group, options, 0, &trace, other);
    }
    NewTable_141063280(vm, g_ResultType_142394D18);
    WriteTraceResult_140C488F0(vm, &trace);
    return 1;
}
} // namespace src_m16

// --- Merged from zqsw_animlayer.cpp ---
namespace src_m17 {
// Server world: reads animation layer sequence data from an entity studio header.

namespace ServerAnimation
{
struct Sequence
{
    byte prefix[12];
    int flags;
    byte padding[8];
    byte data[0xac];
    int activity;
    byte tail[8];
};
struct Header
{
    byte padding[0xc0];
    int count, sequenceOffset;
};
struct SequenceRef
{
    void* data;
    Sequence* sequence;
    void* group;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* sequences;
    byte data[16];
    int count;
};
struct StudioHdr
{
    void* reserved;
    Header* header;
    VirtualModel* model;

    int Count() const
    {
        if (!model)
            return header->count;
        return model->count;
    }

    FORCEINLINE Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
struct Animation
{
    int order, state;
    float weight, cycle, previous;
    bool enabled;
    byte pad[3];
    float blend, duration, start;
    int reserved, modelIndex;
    byte gap[12];
    int sequence, padding, activity;
    float lastCycle, lastWeight, rate;
    bool looping;
    byte tail[7];
    int flags;
};

struct History
{
    byte reserved[0x1474];
    float weight[9], cycle[9], previous[9], blend[9], duration[9], start[9];
};

#pragma pack(push, 4)
struct Layer
{
    int order, slot;
    byte reserved[12];
    int flags;
    byte gap[12];
    History* history;
    byte pad[4];
};
#pragma pack(pop)

struct Entity
{
    byte pad[0xde];
    short modelIndex;
    byte gap[0xd08 - 0xe0];
    float pose[0xb4];
    StudioHdr* studio;
    byte tail[0x11fc - 0xfe0];
    Layer layerData[9];
    byte reserved[9];
    bool enabled[9];
    byte extra[0x13e4 - 0x13be];
    int sequence[9], state[9];
    float lastWeight[9], lastCycle[9], rate[9];
};
static_assert(offsetof(Entity, studio) == 0xfd8, "Studio header");
static_assert(offsetof(Entity, sequence) == 0x13e4, "Layer sequences");

struct Models
{
    virtual void Unknown() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" Models* models_14D4EC360;
extern "C" void LoadHeader_140B4F170(Entity*);
extern "C" float CycleRate_1401D6000(StudioHdr*, Sequence*, int, float*);
extern "C" bool SequencesAvailable_14033D9C0(StudioHdr*);
extern "C" Sequence* GetSequence_1401D1F80(StudioHdr*, int);

// The base animation uses the slot immediately before the overlays.
template<class T>
static FORCEINLINE T LayerValue(Entity* entity, ptrdiff_t offset, int index)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset + ptrdiff_t(index) * sizeof(T));
}

// @decomp va=0x140de4610 symbol=ReadAnimation_140DE4610 status=cleaned name=ReadAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadAnimation_140DE4610(Entity* entity, int index, Animation* out)
{
    s64 layerIndex = index != -1 ? index : 0;
    Layer& layer = entity->layerData[layerIndex];
    out->order = layer.order;
    out->previous = layer.history->previous[layer.slot];
    out->cycle = layer.history->cycle[layer.slot];
    out->enabled = LayerValue<bool>(entity, offsetof(Entity, enabled), index);
    out->flags = layer.flags;
    out->blend = layer.history->blend[layer.slot];
    out->weight = layer.history->weight[layer.slot];
    out->duration = layer.history->duration[layer.slot];
    out->start = layer.history->start[layer.slot];
    out->modelIndex = entity->modelIndex;
    out->sequence = LayerValue<int>(entity, offsetof(Entity, sequence), index);
    out->state = LayerValue<int>(entity, offsetof(Entity, state), index);
    out->lastCycle = LayerValue<float>(entity, offsetof(Entity, lastCycle), index);
    out->lastWeight = LayerValue<float>(entity, offsetof(Entity, lastWeight), index);
    out->rate = LayerValue<float>(entity, offsetof(Entity, rate), index);
    out->looping = false;
    out->activity = 0;
    if (!entity->studio && models_14D4EC360->GetModel(entity->modelIndex))
        LoadHeader_140B4F170(entity);
    StudioHdr* hdr = entity->studio;
    if (!hdr || !hdr->header)
        return;
    out->rate *= CycleRate_1401D6000(hdr, hdr->Get(out->sequence), out->sequence, entity->pose);
    index = out->sequence;
    int flags;
    if (SequencesAvailable_14033D9C0(hdr) && index >= 0 && index < hdr->Count())
        flags = GetSequence_1401D1F80(hdr, index)->flags;
    else
        flags = 0;
    if (flags & 1)
        out->looping = true;
    index = out->sequence;
    out->activity = index >= 0 && index < hdr->Count() ? hdr->Get(index)->activity : 0;
}

}
} // namespace src_m17

// --- Merged from zqsw_areashake.cpp ---
namespace src_m18 {
// Distribute a screen shake with distance falloff and team scaling.

namespace Screens
{
struct Globals
{
    byte pad[0x34];
    int maxPlayers;
    byte gap[0x78 - 0x38];
    byte* data;
};
struct Player
{
    byte pad[0x234];
    u32 flags;
    byte gap[0x594 - 0x238];
    int team;
    byte gap2[0xae8 - 0x598];
    u64 realms;
    byte gap3[0x6300 - 0xaf0];
    int state;
};
struct Filter
{
    Player** list;
    byte pad[16];
    int count;
    FORCEINLINE int Find(Player* player) const
    {
        for (int i = 0; i < count; ++i)
            if (list[i] == player)
                return i;
        return -1;
    }
};
struct Vector { float x, y, z; };
struct Setting { byte pad[0x68]; float value; int enabled; };
extern "C" Setting* enabled_1427B76F8;
extern "C" Setting* maximum_1427AD048;
extern "C" Globals* globals_14D4EC368;
extern "C" const Vector* Position_140BF78F0(Player*, Vector*);
extern "C" bool Friendly_140BB6A40(int, int);
extern "C" void Shake_140E377B0(Player*, float, float, float, int);
static FORCEINLINE float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
}
using namespace Screens;

// @decomp va=0x140e37a30 symbol=ShakeArea_140E37A30 status=cleaned name=UTIL_ScreenShake subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShakeArea_140E37A30(const Vector& origin, float amplitude, float frequency, float duration, float radius, int command, bool airborne, Filter* filter, Player* source, float teamScale, u64 mask)
{
    if (!enabled_1427B76F8->enabled)
        return;
    int count = globals_14D4EC368->maxPlayers;
    for (int i = 1; i <= count; ++i, count = globals_14D4EC368->maxPlayers)
    {
        Player* player = nullptr;
        if (i > 0 && i <= count)
        {
            if (short(i) == -1)
                continue;
            player = reinterpret_cast<Player**>(globals_14D4EC368->data + 0x3c040)[short(i)];
            if (!player || player->state == 2)
                continue;
        }
        // Keep the range fallback and the player validity check separate in MSVC.
        u64 address;
        _addcarry_u64(0, 0, (u64)player, &address);
        if (!address)
            continue;
        player = (Player*)address;
        bool grounded = command == 0 || command == 4 || command == 5;
        if (!airborne && grounded && !(player->flags & 1))
            continue;
        if (filter && filter->Find(player) >= 0)
            continue;
        if (!(player->realms & mask) || (source && !(source->realms & player->realms)))
            continue;
        float local = 0.0f;
        if (command != 1)
        {
            Vector point;
            const Vector& pos = *Position_140BF78F0(player, &point);
            float scaled;
            if (0.f >= radius)
                scaled = amplitude;
            else
            {
                float x = pos.x - origin.x;
                float y = pos.y - origin.y;
                float z = pos.z - origin.z;
                float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
                float t = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss((distance - 0.f) / (radius - 0.f)), _mm_setzero_ps()), _mm_set_ss(1.f)));
                scaled = amplitude + (0.f - amplitude) * t;
            }
            local = Min(scaled, maximum_1427AD048->value);
            if (source && source != player && Friendly_140BB6A40(source->team, player->team))
                local *= teamScale;
            if (local <= 0.f)
                continue;
        }
        Shake_140E377B0(player, local, frequency, duration, command);
    }
}
} // namespace src_m18

// --- Merged from zqsw_axes.cpp ---
namespace src_m19 {
// Server world: computes forward, right, and up basis vectors for a server entity.


namespace
{
struct Vector3
{
    float x, y, z;
};

struct ServerEntity
{
    byte reserved[0x230];
    u32 flags;
    byte pad[0x400 - 0x234];
    float orientation[3][4];
};

extern "C" void ComputeOrigin_140D00790(ServerEntity*);

FORCEINLINE void GetColumn(const ServerEntity* entity, Vector3* out, int column)
{
    out->x = entity->orientation[0][column];
    out->y = entity->orientation[1][column];
    out->z = entity->orientation[2][column];
}
}

// @decomp va=0x140cfc630 symbol=GetEntityAxes_140CFC630 status=cleaned name=GetEntityAxes subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetEntityAxes_140CFC630(ServerEntity* entity, Vector3* forward, Vector3* right, Vector3* up)
{
    if (u8(entity->flags >> 11) & 1)
        ComputeOrigin_140D00790(entity);
    if (forward)
        GetColumn(entity, forward, 0);

    if (right)
    {
        GetColumn(entity, right, 1);
        right->x *= -1.0f;
        right->y *= -1.0f;
        right->z *= -1.0f;
    }

    if (up)
        GetColumn(entity, up, 2);
}
} // namespace src_m19

// --- Merged from zqsw_clusters.cpp ---
namespace src_m20 {
// Group nearby entities in batches of up to 128, tracking team masks and average positions.

namespace EntityClusters
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(m_Memory.m_nAllocationCount + need);
        ++m_Size;
        return elem;
    }
};

struct Vector
{
    float x, y, z;
    FORCEINLINE void operator+=(const Vector& v) { x += v.x; y += v.y; z += v.z; }
    FORCEINLINE Vector operator/(float scale) const
    {
        float inv = 1.f / scale;
        Vector v;
        v.x = x * inv;
        v.y = y * inv;
        v.z = z * inv;
        return v;
    }
    FORCEINLINE Vector& operator=(const Vector& v) { x = v.x; y = v.y; z = v.z; return *this; }
};
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte gap[0x450 - 0x234];
    Vector origin;
    byte gap2[0x594 - 0x45c];
    int team;
};
struct Entry { Entity* value; u32 serial; byte pad[36]; };
extern "C" Entry entries_14241F1A8[];
extern "C" void CalcAbsPosition_140D00790(Entity*);
static FORCEINLINE Entity* Resolve(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    Entry& e = entries_14241F1A8[h == ~0u ? 65535 : int(h & 65535)];
    return e.serial == h >> 16 ? e.value : nullptr;
}
struct Cluster { Vector sum, center; int count; u32 teams; };
struct Globals { byte pad[16]; float time; };
extern "C" Globals* globals_14D4EC368;
extern "C" void Refresh_140C07AB0();
extern "C" CUtlVector<u32> entities_165C19878;
static CUtlVector<Cluster> clusters_142391770;
static int cursor_14D4EB69C;
static float next_14D4EA6B8;
}
using namespace EntityClusters;

// @decomp va=0x140c07de0 symbol=UpdateClusters_140C07DE0 status=cleaned name=EntityClusters_Update subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateClusters_140C07DE0()
{
    Refresh_140C07AB0();
    int end = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entities_165C19878.m_Size));
    if (end <= 0)
        return;
    float now = globals_14D4EC368->time;
    if (now > next_14D4EA6B8)
    {
        clusters_142391770.m_Size = 0;
        cursor_14D4EB69C = 0;
        next_14D4EA6B8 = now + 0.5f;
    }
    end = cursor_14D4EB69C + 128 < end ? cursor_14D4EB69C + 128 : end;
    for (s64 i = cursor_14D4EB69C; i < end; ++i)
    {
        Entity* entity = Resolve(entities_165C19878.m_Memory.m_pMemory[i]);
        if (!entity)
            continue;
        if (u8(entity->flags >> 11) & 1)
            CalcAbsPosition_140D00790(entity);
        const Vector& pos = entity->origin;
        bool found = false;
        for (int j = 0; j < clusters_142391770.m_Size; ++j)
        {
            const Vector& probe = clusters_142391770.m_Memory.m_pMemory[j].center;
            float x = probe.x - pos.x;
            float y = probe.y - pos.y;
            float z = probe.z - pos.z;
            if (x*x + y*y + z*z <= 589824.f)
            {
                Cluster& c = clusters_142391770.m_Memory.m_pMemory[j];
                ++c.count;
                c.teams |= _mm_cvtsi128_si32(_mm_cvtsi32_si128(1u << entity->team));
                c.sum += pos;
                c.center = c.sum / float(c.count);
                found = true;
                break;
            }
        }
        if (!found)
        {
            Cluster value = {pos, pos, 1, 1u << entity->team};
            int index = clusters_142391770.AddToTail();
            memcpy(&clusters_142391770.m_Memory.m_pMemory[index], &value, sizeof(value));
        }
    }
    cursor_14D4EB69C = end;
}
} // namespace src_m20

// --- Merged from zqsw_path.cpp ---
namespace src_m21 {
// Script mover path setup.

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x64];
    struct Flags { byte pad[0x40]; short bits[65536]; }* flags;
};
struct Mover;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void UpdateMovement_140C217E0(Mover*, bool);

struct Node
{
    void* methods;
    u32 handle;
    byte pad[0xb20 - 12];
    int count;
    byte gap[0x1030 - 0xb24];
    float distances[];
    FORCEINLINE float Length() const
    {
        if (!count)
            return 0.0f;
        return distances[static_cast<unsigned>(count - 1)];
    }
};
extern "C" Node* Next_140FEA010(Node*);
extern "C" Node* Previous_140FEA100(Node*);
extern "C" void Stop_140C27350(Mover*, bool);
extern "C" void Notify_140C27910(Mover*, Node*);
struct Entry { Node* value; u32 serial; byte pad[36]; };
extern "C" Entry entries_14241F1A8[];
static FORCEINLINE Node* Resolve(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    int i = h == ~0u ? 65535 : int(h & 65535);
    Entry& e = entries_14241F1A8[i];
    return e.serial == (h >> 16) ? e.value : nullptr;
}
struct Mover
{
    struct Methods
    {
        void* slots[0x9c0/8];
        void (*Start)(Mover*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x14dc - 0x5a];
    int mode;
    byte pad3[0x1524 - 0x14e0];
    float start, end, distance;
    u32 node, stop;
    float speed, accel, decel;
    byte pad4[0x158c - 0x1544];
    int rotation;

    FORCEINLINE void Changed()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[id], 0x200);
    }

    FORCEINLINE void ClearStop()
    {
        Changed();
        stop = ~0u;
    }
};
}

// @decomp va=0x140c24510 symbol=FollowPath_140C24510 status=cleaned name=CScriptMover::FollowPath subsys=server_and_world
extern "C" DECOMP_NOINLINE void FollowPath_140C24510(Mover* __restrict self, Node* node, float distance, float speed, float accel, float decel)
{
    if (self->mode == 4 || self->mode == 5)
        Stop_140C27350(self, false);
    const u32& h = self->stop;
    if (h != ~0u)
    {
        Entry& entry = entries_14241F1A8[h == ~0u ? 65535 : int(h & 65535)];
        if (entry.serial == (self->stop >> 16) ? entry.value : nullptr)
        {
            if (distance <= 0.0f)
            {
                if (node == (entry.serial == (h >> 16) ? entry.value : nullptr))
                    self->ClearStop();
            }
            else if (distance >= node->Length())
            {
                Node* next = Next_140FEA010(node);
                if (next && next == Resolve(self->stop))
                    self->ClearStop();
            }
        }
    }
    if (speed < 0.0f && distance == 0.0f)
    {
        if (Node* prev = Previous_140FEA100(node))
        {
            node = prev;
            distance = node->Length();
        }
    }
    if (distance <= 0.0f && node == Resolve(self->stop))
        self->ClearStop();
    _WriteBarrier();
    self->Changed();
    self->mode = 4;
    _WriteBarrier();
    self->Changed();
    self->rotation = 3;
    _WriteBarrier();
    self->Changed();
    self->start = g_globals_14D4EC368->time;
    _WriteBarrier();
    self->Changed();
    self->end = -1.0f;
    _WriteBarrier();
    self->Changed();
    self->distance = distance;
    _WriteBarrier();
    self->Changed();
    self->node = node ? node->handle : ~0u;
    _WriteBarrier();
    self->Changed();
    self->speed = speed;
    _WriteBarrier();
    self->Changed();
    self->accel = accel;
    _WriteBarrier();
    self->Changed();
    self->decel = decel;
    UpdateMovement_140C217E0(self, true);
    self->methods->Start(self);
    Notify_140C27910(self, node);
}
} // namespace src_m21

// --- Merged from zqsw_pathdir.cpp ---
namespace src_m22 {
// Server world: computes the normalized direction vector between path nodes.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    byte reserved[0x230];
    u32 flags;
    byte pad234[0x1cc];
    float matrix[3][4];
    byte pad430[32];
    Vector origin;
    byte pad45c[0x5b4 - 0x45c];
    u32 pathFlags;
    byte pad5b8[0xb10 - 0x5b8];
    Entity* next;
    Entity* previous;
    Entity* alternate;

    FORCEINLINE Entity* Previous()
    {
        return alternate && (pathFlags & 0x8004) == 0x8004 ? alternate : previous;
    }
    FORCEINLINE Entity* Next()
    {
        return alternate && (pathFlags & 0x8004) == 0x8000 ? alternate : next;
    }
};
extern "C" float epsilon_163FEA524;
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE void Update(Entity* self)
{
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
}
}

// @decomp va=0x140caf760 symbol=PathDirection_140CAF760 status=cleaned name=PathDirection subsys=server_and_world
extern "C" DECOMP_NOINLINE void PathDirection_140CAF760(void*, Entity* node, Vector* out)
{
    if (node->Previous())
    {
        Entity* prev = node->Previous();
        Update(prev);
        Update(node);
        out->x = node->origin.x - prev->origin.x;
        out->y = node->origin.y - prev->origin.y;
        out->z = node->origin.z - prev->origin.z;
    }
    else if (node->Next())
    {
        Update(node);
        Entity* next = node->Next();
        Update(next);
        out->x = next->origin.x - node->origin.x;
        out->y = next->origin.y - node->origin.y;
        out->z = next->origin.z - node->origin.z;
    }
    else
    {
        out->x = 1.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(out->x*out->x + out->y*out->y + out->z*out->z)));
    float scale = 1.f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_set_ss(epsilon_163FEA524)));
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}
} // namespace src_m22

// --- Merged from zqsw_prop_overlay.cpp ---
namespace src_m23 {
// Server world: draws debug overlay text for CPhysicsProp state.

namespace PhysicsOverlay
{
struct MassLabel { float limit; const char* name; };
struct Object
{
    struct Methods
    {
        void* pad[7];
        bool (*MotionEnabled)(Object*);
        void* reserved[18];
        float (*Mass)(Object*);
    }* methods;
};
struct Breakable
{
    struct Methods
    {
        void* pad[20];
        int (*MaxSize)(Breakable*);
    }* methods;
};
struct Prop
{
    byte base[0x3a4];
    int collisionGroup;
    byte pad[0x10];
    Object* physics;
    byte pad2[0x48c - 0x3c0];
    int health;
    byte pad3[0x5e0 - 0x490];
    int overlays;
    byte pad4[0xb2c - 0x5e4];
    int skin;
    byte pad5[0x11f0 - 0xb30];
    Breakable breakable;
    byte pad6[0x12c0 - 0x11f8];
    const char* data;
    byte pad7[0x14];
    int chunks;
};
extern "C" int BaseOverlay_140CCA830(Prop*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void DrawLine_140CE53E0(Prop*, int, const char*, float, int, int, int, int);
struct StressInfo { float load; float limit; bool flags[2]; };
extern "C" float Stress_140D7CEA0(Object*, Prop*, StressInfo*);
extern "C" MassLabel labels_1427DC120[23];

static FORCEINLINE const char* GetMassLabel(float mass)
{
    for (unsigned i = 0; i < 22; ++i)
        if (labels_1427DC120[i].limit > mass)
            return reinterpret_cast<const char**>(labels_1427DC120)[(s64)i * 2 + 1];
    return labels_1427DC120[22].name;
}
}
using namespace PhysicsOverlay;

// @decomp va=0x140e00330 symbol=PhysicsPropOverlay_140E00330 status=cleaned name=CPhysicsProp::vfunc_35 subsys=server_and_world
extern "C" int PhysicsPropOverlay_140E00330(Prop* self)
{
    int line = BaseOverlay_140CCA830(self);
    if (self->overlays & 1)
    {
        Object* obj = self->physics;
        if (obj)
        {
            char text[512];
            Format_14047CBE0(text, sizeof(text), "Mass: %.2f kg / %.2f lb (%s)",
                obj->methods->Mass(obj), obj->methods->Mass(obj) * 2.2f, GetMassLabel(obj->methods->Mass(obj)));
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            StressInfo parts;
            float stress = Stress_140D7CEA0(self->physics, self, &parts);
            Format_14047CBE0(text, sizeof(text), "Stress: %.2f (%.2f / %.2f)", stress, parts.load, parts.limit);
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            if (!self->physics->methods->MotionEnabled(self->physics))
            {
                Format_14047CBE0(text, sizeof(text), "Motion Disabled");
                DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            }
            if (self->data)
            {
                Format_14047CBE0(text, sizeof(text), "Base PropData: %s", self->data);
                DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            }
            if (self->chunks)
            {
                Format_14047CBE0(text, sizeof(text), "Breakable Chunks: %d (Max Size %d)", self->chunks, self->breakable.methods->MaxSize(&self->breakable));
                DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            }
            Format_14047CBE0(text, sizeof(text), "Skin: %d", self->skin);
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
            Format_14047CBE0(text, sizeof(text), "Health: %d, collision group %d", self->health, self->collisionGroup);
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
        }
    }
    return line;
}
} // namespace src_m23
