// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <string.h>
#include <float.h>

// --- Merged from fw5_server_sim_object_update.cpp ---
namespace src_m0 {
// Updates a server physics/combat object's active simulation state and flushes queued points.

namespace
{
struct CGlobalVars
{
    u8 pad_00[0x10];
    float m_flCurTime;
    u8 pad_14[0x1C];
    float m_flFrameTime;
};

struct CSimObject
{
    u8 pad_00[0x328];
    u8 m_sub328[0x7E8];  // +0x328 (0xCA * 4)
    u8 m_subB10[0x08];   // +0xB10 (0x2C4 * 4)
    u8 m_bActive;        // +0xB18 (0x2C6 * 4)
    u8 pad_B19[0x03];
    int m_nB1C;          // +0xB1C
    u8 pad_B20[0x218];
    u32 m_nEnabled;      // +0xD38 (0x34E * 4)
    u8 pad_D3C[0x114];
    int m_nE50;          // +0xE50
    u8 pad_E54[0x04];
    u32 m_nZeroE58;      // +0xE58 (0x396 * 4)
    u8 pad_E5C[0x1F4];
    u8 m_b1050;          // +0x1050
    u8 pad_1051[0x07];
    Vector* m_pPoints;   // +0x1058 (0x416 * 4)
    u8 pad_1060[0xD8];
    long long m_nCount;  // +0x1138 (0x44E * 4)
    float m_flTimer;     // +0x1140 (0x450 * 4)
};
} // namespace

extern "C" CGlobalVars* g_Global_14D4EC368;
extern "C" u8 g_Global_167215060[];

extern "C" void sub_140B73330(void* coll, void* mins, void* maxs);
extern "C" void sub_140DE3350_Real(CSimObject* self);
extern "C" void sub_140DE34A0_Real(CSimObject* self);

static DECOMP_NOINLINE void sub_140DE3350(void*, CSimObject* self)
{
    sub_140DE3350_Real(self);
}

static DECOMP_NOINLINE void sub_140DE34A0(void*, CSimObject* self)
{
    sub_140DE34A0_Real(self);
}
extern "C" void sub_140FD2D00(CSimObject* self);
extern "C" void sub_140FD3700(CSimObject* self);
static DECOMP_NOINLINE bool sub_140FD3950(CSimObject* self)
{
    return self->m_b1050 != 0 && self->m_nCount != 0 && self->m_nB1C != 1 && self->m_nE50 <= 0;
}
extern "C" void sub_140FD3AA0(CSimObject* self);
extern "C" bool sub_141029730(void* sub, float dt);
extern "C" void sub_14102B720(void* sub, int idx, void* pt);

// @decomp va=0x140fd2a40 symbol=Func_140FD2A40 status=cleaned name=sub_140fd2a40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Func_140FD2A40(CSimObject* self)
{
    if (!self->m_bActive || !self->m_nEnabled)
    {
        sub_140B73330(self->m_sub328, g_Global_167215060, g_Global_167215060);
        return false;
    }

    bool ok;
    if (sub_140FD3950(self) && self->m_flTimer >= 0.0f &&
        (5.0f >= self->m_flTimer || (g_Global_14D4EC368->m_flCurTime - self->m_flTimer) >= 5.0f))
    {
        ok = false;
        for (int i = 0; i < self->m_nCount; ++i)
            sub_14102B720(self->m_subB10, i, &self->m_pPoints[i]);
        self->m_nZeroE58 = 0;
    }
    else
    {
        sub_140FD3700(self);
        ok = sub_141029730(self->m_subB10, g_Global_14D4EC368->m_flFrameTime);
    }

    sub_140FD3AA0(self);
    sub_140FD2D00(self);
    if (ok)
        sub_140DE3350(nullptr, self);
    else
        sub_140DE34A0(nullptr, self);
    return ok;
}
} // namespace src_m0

// --- Merged from zq2s_projectile_prediction.cpp ---
namespace src_m1 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Vec3 { float x, y, z; };
extern "C" volatile Vec3 g_Zero_167215060;
extern "C" byte* g_Gravity_14231ED78;
extern "C" void Launch_140A460C0(byte*, byte*, Vec3*, Vec3*);
extern "C" Vec3* Velocity_140A52C90(byte*, Vec3*, Vec3*);

static FORCEINLINE void Clear(volatile Vec3& dest)
{
    dest.x = g_Zero_167215060.x;
    dest.y = g_Zero_167215060.y;
    dest.z = g_Zero_167215060.z;
}

// @decomp va=0x1409e9100 symbol=ProjectilePrediction_1409E9100 status=cleaned name=ProjectilePrediction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectilePrediction_1409E9100(byte* self, byte* owner, byte* weapon)
{
    Field<byte*>(self, 0) = weapon;
    Launch_140A460C0(weapon, owner, &Field<Vec3>(self, 8), &Field<Vec3>(self, 0x14));
    Vec3 temp;
    Vec3& speed = Field<Vec3>(self, 0x20);
    Vec3* start = Velocity_140A52C90(weapon, &temp, &Field<Vec3>(self, 0x14));
    float x = start->x;
    speed.x = x;
    speed.y = start->y;
    speed.z = start->z;
    if (weapon[0x1ca4])
    {
        float z = Field<float>(self, 0x28);
        speed.x = x - Field<float>(owner, 0x3d0);
        speed.y = Field<float>(self, 0x24) - Field<float>(owner, 0x3d4);
        speed.z = z - Field<float>(owner, 0x3d8);
    }
    float duration = Field<float>(weapon, 0x1c94);
    if (duration == 0.f)
    {
        Field<float>(self, 0x2c) = 3.f;
    }
    else
        Field<float>(self, 0x2c) = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(duration), _mm_set_ss(2.f)));
    Field<byte*>(self, 0x30) = owner;
    byte*& gravity = g_Gravity_14231ED78;
    Field<float>(self, 0x38) = -(Field<float>(weapon, 0x1cc0) * Field<float>(gravity, 0x68));
    self[0x3c] = weapon[0x25b0];
    Field<int>(self, 0x40) = Field<int>(weapon, 0x25b4);
    Field<volatile int>(self, 0x44) = Field<int>(weapon, 0x1c20);
    Clear(Field<Vec3>(self, 0x48));
    Clear(Field<Vec3>(self, 0x54));
    Field<volatile float>(self, 0x60) = -1.f;
    Clear(Field<Vec3>(self, 0x64));
    Clear(Field<Vec3>(self, 0x70));
}
} // namespace src_m1

// --- Merged from zq2s_server_melee_activity.cpp ---
namespace src_m2 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct ScriptArg
{
    void* object;
    int pad;
    short flags, kind;
};
extern "C" void ScriptCall_141055BF0(void*, void*, ScriptArg*, int, void*, void*);

static DECOMP_NOINLINE void Script_Dispatch2b_1407A7F10(void* vm, void* cb, s32, s32, void* ctx, void* arg0, void* arg1)
{
    ScriptArg args[2];
    args[0].object = arg0;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].object = arg1;
    args[1].flags = 0;
    args[1].kind = 35;
    ScriptCall_141055BF0(vm, cb, args, 2, ctx, nullptr);
}

namespace ServerMelee
{
__declspec(dllexport) void Dispatch(void* vm, void* cb, void* ctx, void* arg0, void* arg1)
{
    Script_Dispatch2b_1407A7F10(vm, cb, 0, 0, ctx, arg0, arg1);
}
struct Models { void* (**methods)(Models*, int); };
extern "C" Models* g_Models_14D4EC360;
extern "C" void* g_Melee_141725CD8;
extern "C" void* g_VM_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(byte*);
extern "C" bool StartActivity_141000480(byte*, int, byte);
extern "C" float Weapon_GetCustomActivityDur_Sv_141000b10(byte*);
extern "C" void LoadModel_140B4F170(byte*);
extern "C" int LookupActivity_140B41320(byte*, const char*);
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void CPlayer_vfunc_333(byte*, byte*, int, float, float, bool);

// @decomp va=0x14101ea30 symbol=MeleeActivity_14101EA30 status=cleaned name=MeleeActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MeleeActivity_14101EA30(byte* self)
{
    int index = Field<int>(self, 0x1a58);
    index = index < 1 ? 1 : index;
    StartActivity_141000480(self, 492 + (index < 3 ? index : 3), 4);
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    using Check = bool (*)(byte*);
    if (!owner || !Field<Check*>(owner, 0)[0x2e8/8](owner))
        return;
    const char* name = Field<const char*>(self, 0x1a60);
    if (name && *name)
    {
        float zero = _mm_cvtss_f32(_mm_setzero_ps());
        __m128 duration = _mm_set_ss(-1.f);
        if (Field<int>(self, 0x1244) != -1)
        {
            float seconds = Weapon_GetCustomActivityDur_Sv_141000b10(self);
            __m128 value = _mm_set_ss(seconds);
            __m128 minimum = _mm_set_ss(0.f);
            duration = _mm_max_ss(minimum, value);
        }
        if (!Field<void*>(owner, 0xfd8) && g_Models_14D4EC360->methods[1](g_Models_14D4EC360, Field<short>(owner, 0xde)))
            LoadModel_140B4F170(owner);
        byte* header = Field<byte*>(owner, 0xfd8);
        unsigned activity;
        if (header && Field<void*>(header, 8))
        {
            activity = LookupActivity_140B41320(header, name);
            if (activity == ~0u)
            {
                DevWarning_8ddb70("Invalid melee activity: %s", name);
                return;
            }
        }
        else
            activity = 0;
        CPlayer_vfunc_333(owner, self, activity, 0.2f, 0.2f, _mm_cvtss_f32(duration) != zero);
    }
    if (void* callback = g_Melee_141725CD8)
        Script_Dispatch2b_1407A7F10(g_VM_14D4EA680, callback, 0, 0, nullptr, GetScriptInstance_140B5EB70(owner), GetScriptInstance_140B5EB70(self));
}
}
} // namespace src_m2

// --- Merged from zq2s_server_melee_event.cpp ---
namespace src_m3 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace ServerMeleeEvent
{
struct Event
{
    union { unsigned id; struct { u16 index, code; }; };
    const char* attachment;
    byte pad[8];
    unsigned flags;
};
struct Vector { float x, y, z; };
struct alignas(16) Matrix { float m[3][4]; };
extern "C" byte* g_Option_142348A28;
extern "C" int* g_Weapons_165E4B850;
extern "C" void Handle_14101F4F0(byte*, byte*);
extern "C" void Aim_140EA36B0(byte*, void*, Vector*, byte*, Vector*);
extern "C" void AIFire_14101FDC0(byte*, byte*, byte*, byte*);

// @decomp va=0x14101f6a0 symbol=MeleeEvent_14101F6A0 status=cleaned name=MeleeEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MeleeEvent_14101F6A0(byte* self, Event* event, byte* owner)
{
    using Check = bool (*)(byte*);
    using Lookup = int (*)(byte*, const char*);
    using Get = bool (*)(byte*, int, Matrix*);
    using Position = Vector* (*)(byte*, Vector*);
    using Target = void* (*)(byte*);
    byte* entity = Field<Check*>(owner, 0)[0x230/8](owner) ? owner : nullptr;
    unsigned id = event->flags & 0x400 ? event->code : event->id;
    if (id != 3002)
    {
        if (!(event->flags & 0x400))
            return;
        unsigned code;
        _addcarry_u32(0, event->code, 0, &code);
        if (!(event->flags & 1))
            return;
        if (code == 61)
        {
            if (Field<int>(g_Option_142348A28, 0x6c))
                return;
        }
        else if (event->code != 16)
            return;
        Handle_14101F4F0(self, owner);
        return;
    }

    Vector origin, direction;
    Matrix transform;
    if (Field<unsigned>(entity, 0x5bfc) & 0x1000000)
    {
        int index = g_Weapons_165E4B850[0x68c + s64(Field<int>(entity, 0x5b40))*0x784 + Field<int>(entity, 0x5df8)];
        if (Field<Get*>(entity, 0)[0x920/8](entity, index, &transform))
        {
            direction.x = transform.m[0][0];
            direction.y = transform.m[1][0];
            direction.z = transform.m[2][0];
            origin.x = transform.m[0][3];
            origin.y = transform.m[1][3];
            origin.z = transform.m[2][3];
        }
    }
    else
    {
        Lookup* methods = Field<Lookup*>(owner, 0);
        const char* attachment = event->attachment;
        byte* actor;
        int index;
        if (!attachment)
            goto missingAttachment;
        actor = (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)owner));
        if (!*attachment)
            goto useOwnerPosition;
        index = methods[0x1b0/8](actor, attachment);
        if (index > 0 && Field<Get*>(owner, 0)[0x920/8](owner, index, &transform))
        {
            origin.x = transform.m[0][3];
            origin.y = transform.m[1][3];
            origin.z = transform.m[2][3];
        }
        else
        {
            methods = Field<Lookup*>(owner, 0);
        missingAttachment:
            actor = owner;
        useOwnerPosition:
            const Vector* __restrict point = reinterpret_cast<Position*>(methods)[0xa30/8](actor, &direction);
            float x = point->x, y = point->y, z = point->z;
            origin.x = x;
            origin.y = y;
            origin.z = z;
        }
        Aim_140EA36B0(entity, Field<Target*>(entity, 0)[0x3f8/8](entity), &origin, self, &direction);
    }
    AIFire_14101FDC0(self, reinterpret_cast<byte*>(&origin), reinterpret_cast<byte*>(&direction), nullptr);
}
}
} // namespace src_m3

// --- Merged from zq2s_server_target_state.cpp ---
namespace src_m4 {
namespace ServerTargetState
{
struct Weapon
{
    template<class T>
    FORCEINLINE T& Field(ptrdiff_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);
    }
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct Target
{
    byte* entity;
    float start, duration, amount, fraction;
    float x, y, z;
    float distance, delay;
    bool active;
};
extern "C" float Weapon_ComputeClipCount_Server_140FB88E0(Weapon*, byte*);
extern "C" float Delay_140FB5A90(Weapon*, byte*);
extern "C" float Distance_140FBBD50(Weapon*, byte*);

// @decomp va=0x140fbbaf0 symbol=TargetState_140FBBAF0 status=cleaned name=TargetState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TargetState_140FBBAF0(Weapon* self, byte* entity, Target* __restrict out)
{
    memset(out, 0, sizeof(*out));
    byte* parent = (*reinterpret_cast<byte*(***)(byte*)>(entity))[0x480 / 8](entity);
    if (parent)
        entity = parent;
    out->entity = entity;
    int count = self->Field<int>(0x1348);
    for (int i = 0; i < count; ++i)
    {
        if (Resolve(self->Field<unsigned>(0x134c + 4 * ptrdiff_t(i))) != entity)
            continue;
        int total = self->Field<int>(0x1450);
        for (int j = 0; j < total; ++j)
        {
            if (Resolve(self->Field<unsigned>(0x1454 + 4 * ptrdiff_t(j))) == entity)
            {
                out->start = self->Field<float>(0x1474 + 4 * ptrdiff_t(j));
                out->duration = self->Field<float>(0x1494 + 4 * ptrdiff_t(j));
                break;
            }
        }
        out->amount = self->Field<float>(0x136c + 4 * ptrdiff_t(i));
        float amount = out->amount;
        float required = Weapon_ComputeClipCount_Server_140FB88E0(self, entity);
        out->x = self->Field<float>(0x13cc + 4 * ptrdiff_t(i));
        out->y = self->Field<float>(0x13ec + 4 * ptrdiff_t(i));
        float z = self->Field<float>(0x140c + 4 * ptrdiff_t(i));
        out->active = true;
        out->z = z;
        float fraction = amount / required;
        out->fraction = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(fraction), _mm_setzero_ps()), _mm_set_ss(1.f)));
        break;
    }
    out->delay = Delay_140FB5A90(self, entity);
    out->distance = Distance_140FBBD50(self, entity);
}
}
} // namespace src_m4

// --- Merged from zq2s_weapon_aim.cpp ---
namespace src_m5 {
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" byte* g_WeaponGlobals_14D4EC368;
static FORCEINLINE byte* CheckedSlot(const unsigned& handle)
{
    const auto& slot = g_Entries_14241F1A8[int(handle & 65535)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

extern "C" float Progress_141013470(byte*);
extern "C" void Finish_14102FBB0(byte*, byte*);
extern "C" void Respond_14102FA40(byte*, byte*, float);

static FORCEINLINE bool CanAim(byte* self, byte* weapon, float remaining)
{
    if (!(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(weapon, 0x11f8)) ||
        !(remaining > 0.5f) || Field<int>(self, 0x5a6c) > 3 ||
        Field<float>(g_WeaponGlobals_14D4EC368, 0x10) - Field<float>(self, 0x6aa0) < 0.3f ||
        Field<int>(self, 0x48c) <= 0)
        return false;
    if (Field<int>(self, 0x6ab0) != 2)
    {
        int* state = Field<int*>(self, 0x5980);
        if (state && *state >= 46 && *state <= 48)
            return false;
    }
    return true;
}

// @decomp va=0x141030160 symbol=Aim_141030160 status=cleaned name=Aim subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Aim_141030160(byte* self, bool alternate)
{
    if (!Resolve(Field<unsigned>(self, 0x6ab4)))
        return;
    byte* weapon = CheckedSlot(Field<unsigned>(self, 0x6ab4));
    if (!weapon)
        return;
    self[0x6a94] = false;
    float duration = Field<float>(weapon, 0x1ca4);
    float elapsed;
    if (!(duration > 0.f))
        elapsed = 0.f;
    else
        elapsed = Progress_141013470(weapon) * duration;
    float remaining = FLT_MAX;
    if (duration > 0.f)
        remaining = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(duration - elapsed), _mm_set_ss(0.0f)));
    float started = Field<float>(self, 0x6aa4);
    if (started > 0.f)
    {
        if (self[0xdc0] || Field<float>(g_WeaponGlobals_14D4EC368, 0x10) - started > Field<float>(self, 0x6aa8) ||
            remaining < 0.1f)
            Finish_14102FBB0(self, weapon);
        return;
    }
    self[0x6a94] = CanAim(self, weapon, remaining);
    if (!self[0x6a94])
    {
        Field<float>(self, 0x6a98) = 0.f;
        return;
    }
    byte* target = Field<byte*(**)(byte*)>(self, 0)[0x3f8 / 8](self);
    if (target && Field<bool(**)(byte*)>(target, 0)[0x2f0 / 8](target))
    {
        float health = float(Field<int>(target, 0x48c));
        if (health > 0.f && float(Field<int>(self, 0x48c)) / health > 3.f)
            return;
    }
    if (Field<float>(self, 0x6a98) > Field<float>(self, 0x6a9c) ||
        (alternate && (Field<int>(self, 0x5a34) & 0xc00000)))
        Respond_14102FA40(self, weapon, Field<float>(weapon, 0x22bc));
}
} // namespace src_m5

// --- Merged from zqwc_activity.cpp ---
namespace src_m6 {
// Transitions a weapon into an activity state, invoking callbacks and scheduling fallback or animation.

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
struct ScriptArg
{
    union { void* object; bool value; float real; int number; };
    int pad;
    union { int type; struct { short flags; short tag; }; };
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


struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" byte* g_Mode_142345E28;
extern "C" int g_StageSeed_14172CB0C;
extern "C" bool Fallback_141007AD0(byte*, bool);
extern "C" void SetState_141007750(byte*, int);
extern "C" void Update_140FF94B0(byte*, bool);
extern "C" bool TryActivity_14101B220(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

// @decomp va=0x1410087b0 symbol=StartActivity_1410087B0 status=cleaned name=StartActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool StartActivity_1410087B0(byte* self, bool alternate, bool special)
{
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    if (!owner)
        return false;
    if (!self[0x129b] || self[0x129c])
        return Fallback_141007AD0(self, false);
    if (self[0x1240])
    {
        Changed(self);
        self[0x1240] = 0;
    }
    self[0x29e4] = 0;
    SetState_141007750(self, 3);
    if (Field<void*>(self, 0x1710))
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_StageSeed_14172CB0C, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_140B5EB70(self);
        arg.flags = 0;
        arg.tag = 35;
        arg.object = handle;
        void* vmachine = g_ScriptVM_14D4EA680;
        void* callback = Field<void*>(self, 0x1710);
        InvokeCallback_141055BF0(vmachine, callback, &arg, 1, nullptr, nullptr);
    }
    if (self[0x1530] != 1)
    {
        Changed(self);
        self[0x1530] = 1;
    }
    Update_140FF94B0(self, true);
    bool active = false;
    float duration = 0.f;
    if (special && TryActivity_14101B220(self, 0x1c9))
    {
        duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
        active = true;
        float until = duration + Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
        SetTime(owner, 0x15c8, _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(Field<float>(owner, 0x15c8)), _mm_set_ss(until))));
    }
    else
    {
        if (alternate)
        {
            if (!Field<int>(g_Mode_142345E28, 0x6c))
                goto fallback;
            if (TryActivity_14101B220(self, 0x1c8))
            {
                duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
                active = true;
                goto finish;
            }
            if (!Field<int>(g_Mode_142345E28, 0x6c))
                goto fallback;
        }
        if (Field<int>(self, 0x1218) == 0x21d)
            TryActivity_14101B220(self, 0x1d4);
        else if (TryActivity_14101B220(self, 0x1c7))
        {
            duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
            active = true;
        }
        else
            TryActivity_14101B220(self, 0x1d4);
        goto finish;
    fallback:
        TryActivity_14101B220(self, 0x1d4);
    }
finish:
    float time = duration + Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    SetTime(self, 0x1230, time);
    float limit = Field<float>(self, 0xf20);
    if (limit != 0.f)
        time = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(time), _mm_set_ss(limit)));
    if (!alternate || !self[0x1967])
        SetTime(self, 0x11f8, time);
    return active;
}
} // namespace src_m6

// --- Merged from zqwc_body_position.cpp ---
namespace src_m7 {
namespace BodyPosition
{
template<class T> FORCEINLINE T& Field(byte* p,size_t n)
{
    return *reinterpret_cast<T*>(p+n);
}
struct Vector { float x,y,z; };
struct Matrix { float m[3][4]; };

static DECOMP_NOINLINE void Invalidate_140A816D0(byte* geom)
{
    byte* body = Field<byte*>(geom,0x70);
    if (body)
        Field<byte*>(body,0x38) = nullptr;
    while (byte* space = Field<byte*>(geom,0x30))
    {
        if ((Field<int>(geom,0x38)&0x41)==0x41)
            break;
        Field<int>(geom,0x38) |= 0x43;
        byte*& next = Field<byte*>(geom,0x20);
        byte**& prev = Field<byte**>(geom,0x28);
        if (next)
            Field<byte**>(next,0x28) = prev;
        *prev = next;
        byte*& first = Field<byte*>(space,0x2e98);
        next = first;
        prev = &first;
        if (first)
            Field<byte**>(first,0x28) = &next;
        first = geom;
        geom = space;
    }
    Field<int>(geom,0x38) |= 0x43;
}

static DECOMP_NOINLINE void Multiply_140A6FCF0(Matrix& out,const Matrix& a,const Matrix& b)
{
    for (int row = 0; row < 3; ++row)
    {
        float x = a.m[row][0], y = a.m[row][1], z = a.m[row][2];
        out.m[row][0] = x*b.m[0][0]+y*b.m[1][0]+z*b.m[2][0];
        out.m[row][1] = x*b.m[0][1]+y*b.m[1][1]+z*b.m[2][1];
        out.m[row][2] = x*b.m[0][2]+y*b.m[1][2]+z*b.m[2][2];
    }
}

FORCEINLINE void CopyPosition(byte* geom)
{
    Field<Vector*>(geom,0x88)->x = Field<Vector*>(geom,0x80)->x;
    Field<Vector*>(geom,0x88)->y = Field<Vector*>(geom,0x80)->y;
    Field<Vector*>(geom,0x88)->z = Field<Vector*>(geom,0x80)->z;
}

FORCEINLINE float Dot(const float* m,const Vector& v)
{
    return m[0]*v.x+m[1]*v.y+m[2]*v.z;
}

static DECOMP_NOINLINE void Transform_140A6FE90(byte* geom)
{
    byte* body = Field<byte*>(geom,0x70);
    if (!body || !Field<int>(body,0x50))
        CopyPosition(geom);
    byte*& offset = Field<byte*>(geom,0xc0);
    const Matrix& mat = *Field<Matrix*>(offset,0x90);
    Matrix m;
    m.m[0][0] = mat.m[0][0];
    m.m[0][1] = mat.m[0][1];
    m.m[0][2] = mat.m[0][2];
    m.m[1][0] = mat.m[1][0];
    m.m[1][1] = mat.m[1][1];
    m.m[1][2] = mat.m[1][2];
    m.m[2][0] = mat.m[2][0];
    m.m[2][1] = mat.m[2][1];
    m.m[2][2] = mat.m[2][2];

    const Vector& src = Field<Vector>(offset,0x80);
    Vector v = {src.x,src.y,src.z};
    _ReadWriteBarrier();
    Field<Vector*>(geom,0x80)->x = Dot(m.m[0],v)+Field<Vector*>(offset,0x98)->x;
    Field<Vector*>(geom,0x80)->y = Dot(m.m[1],v)+Field<Vector*>(offset,0x98)->y;
    Field<Vector*>(geom,0x80)->z = Dot(m.m[2],v)+Field<Vector*>(offset,0x98)->z;
    Multiply_140A6FCF0(*Field<Matrix*>(geom,0x78),*Field<Matrix*>(offset,0x90),Field<Matrix>(offset,0x50));
}

// @decomp va=0x140a81410 symbol=UpdateGeomPosition_140A81410 status=cleaned name=UpdateGeomPosition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateGeomPosition_140A81410(byte* geom)
{
    Invalidate_140A816D0(geom);
    if (Field<byte*>(geom,0xc0))
    {
        Transform_140A6FE90(geom);
        CopyPosition(geom);
        const Vector& p = *Field<Vector*>(geom,0x80);
        float zPos = p.z;
        float yPos = p.y;
        Field<float>(geom,0x90) = p.x;
        Field<float>(geom,0x94) = yPos;
        Field<float>(geom,0x98) = zPos;
    }
    if (Field<int>(geom,0x10)==4)
    {
        const Vector& v = Field<Vector>(geom,0x2e90);
        float offx = v.x;
        const Vector& p = *Field<Vector*>(geom,0x80);
        const Matrix& m = *Field<Matrix*>(geom,0x78);
        Vector& center = Field<Vector>(geom,0x2e9c);
        center.x = offx*m.m[0][0]+m.m[0][1]*v.y+m.m[0][2]*v.z+p.x;
        center.y = m.m[1][0]*v.x+m.m[1][1]*v.y+m.m[1][2]*v.z+p.y;
        center.z = m.m[2][0]*v.x+m.m[2][1]*v.y+m.m[2][2]*v.z+p.z;
        const Vector tmp = {center.x,center.y,center.z};
        Field<float>(geom,0x90) = tmp.x;
        Field<float>(geom,0x94) = tmp.y;
        Field<float>(geom,0x98) = tmp.z;
    }
}

// @decomp va=0x140aa6020 symbol=SetBodyPosition_140AA6020 status=cleaned name=SetBodyPosition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetBodyPosition_140AA6020(byte* body,float x,float y,float z,bool reset,bool update)
{
    Vector& position = Field<Vector>(body,0x90);
    position.x = x;
    position.y = y;
    position.z = z;
    Field<int>(body,0x50) = 0;
    if (reset)
        Field<float>(body,0xec) = 1.f;
    Vector& previous = Field<Vector>(body,0xa0);
    previous.x = x;
    previous.y = y;
    previous.z = z;
    if (update)
    {
        for (unsigned i=0; i<Field<unsigned>(body,0xd8); ++i)
        {
            byte* geom = Field<byte**>(body,0xd0)[i];
            Invalidate_140A816D0(geom);
            if (Field<byte*>(geom,0xc0))
            {
                Transform_140A6FE90(geom);
                CopyPosition(geom);
                const Vector& p = *Field<Vector*>(geom,0x80);
                float zPos = p.z;
                float yPos = p.y;
                Field<float>(geom,0x90) = p.x;
                Field<float>(geom,0x94) = yPos;
                Field<float>(geom,0x98) = zPos;
            }
            if (Field<int>(geom,0x10)==4)
            {
                const Vector& v = Field<Vector>(geom,0x2e90);
                float offx = v.x;
                const Matrix& m = *Field<Matrix*>(geom,0x78);
                const Vector& p = *Field<Vector*>(geom,0x80);
                Vector& center = Field<Vector>(geom,0x2e9c);
                center.x = m.m[0][0]*offx+m.m[0][1]*v.y+m.m[0][2]*v.z+p.x;
                center.y = m.m[1][0]*v.x+m.m[1][1]*v.y+m.m[1][2]*v.z+p.y;
                center.z = m.m[2][0]*v.x+m.m[2][1]*v.y+m.m[2][2]*v.z+p.z;
                const Vector tmp = {center.x,center.y,center.z};
                Field<float>(geom,0x90) = tmp.x;
                Field<float>(geom,0x94) = tmp.y;
                Field<float>(geom,0x98) = tmp.z;
            }
        }
    }
}
}
} // namespace src_m7
