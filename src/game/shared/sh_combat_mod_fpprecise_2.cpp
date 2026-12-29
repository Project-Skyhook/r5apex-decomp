// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>
#include <new>
#include <math.h>

// --- Merged from zq2s_missile_ignite.cpp ---
namespace src_m0 {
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
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

struct Vector { float x, y, z; };

extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" __declspec(noalias) void AngleVectors_14042C150(const Vector*, Vector*);
extern "C" __declspec(noalias) void SetVelocity_140D01D90(byte*, const Vector&);
extern "C" void MissileFlightThink_140FC9BE0(byte*);
extern "C" int LookupMissileEffect_14101B260(const char*, const char*);

static FORCEINLINE void Launch(byte* self, float speed)
{
    Field<float>(self, 0x2470) = speed;
    Vector forward;
    AngleVectors_14042C150(&Field<Vector>(self, 0x560), &forward);
    Vector velocity = { forward.x * speed, forward.y * speed, forward.z * speed };
    SetVelocity_140D01D90(self, velocity);
}

static FORCEINLINE void SetMissileEffect(byte* self, const char* effect)
{
    int index = LookupMissileEffect_14101B260("CMissile::IgniteThink", effect);
    if (Field<int>(self, 0x1218) != index)
    {
        MarkChanged(self);
        Field<int>(self, 0x1218) = index;
    }
}

// @decomp va=0x140fc9010 symbol=MissileIgnite_140FC9010 status=cleaned name=MissileIgnite subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileIgnite_140FC9010(byte* self)
{
    SetMoveType_140CFA4A0(self, 4, Field<int>(self, 0x1f04) ? 3 : 0);
    byte* collision = self + 0x328;
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) & ~4);
    bool staged = Field<bool>(self, 0x2388);
    GlobalState* globals = g_ThinkGlobals_14D4EC368;
    Field<float>(self, 0x2550) = globals->time;
    float speed = Field<float>(self, 0x2150);
    speed = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(speed), _mm_set_ss(FLT_MIN)));
    if (staged)
    {
        float end = Field<float>(self, 0x214c) / speed + Field<float>(self, 0x1220);
        if (end > globals->time)
        {
            Launch(self, speed);
            globals = g_ThinkGlobals_14D4EC368;
            float remaining = end - static_cast<volatile float&>(globals->time);
            Field<Think>(self, 0x38) = MissileIgnite_140FC9010;
            SetNextThink_140B5CEC0(self, remaining + globals->time, nullptr);
            const char* effect = Field<const char*>(self, 0x21f0);
            if (*effect)
                SetMissileEffect(self, effect);
            return;
        }
    }

    Launch(self, Field<float>(self, 0x24e8));
    Field<Think>(self, 0x38) = MissileFlightThink_140FC9BE0;
    SetNextThink_140B5CEC0(self, g_ThinkGlobals_14D4EC368->time, nullptr);
    self[0x2400] = 1;
    if (self[0x2388] && *Field<const char*>(self, 0x21f0))
        SetMissileEffect(self, Field<const char*>(self, 0x21d8));
}
} // namespace src_m0

// --- Merged from zq2s_projectile_backtrace.cpp ---
namespace src_m1 {
namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    FORCEINLINE Vector operator+(const Vector& b) const
    {
        return {x + b.x, y + b.y, z + b.z};
    }
    FORCEINLINE Vector operator-(const Vector& b) const
    {
        return {x - b.x, y - b.y, z - b.z};
    }
};
struct Entity
{
};
struct Hit
{
    byte pad[12];
    float time;
    Vector point;
    byte skip[12];
    float normalTime;
    Vector normal;
    Entity* entity;
    int flags;
};
struct alignas(16) Trace
{
    Vector start;
    float startW;
    Vector end;
    float endW;
    Vector normal;
    float distance;
    float fraction;
    int flags;
    byte pad[0x28];
    Entity* entity;
    byte tail[0x118];
};
struct alignas(16) Filter
{
    void** table;
    byte data[0xe0];
    int index;
    bool ignore, extra;
};
#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    int pad;
    Vector delta;
    s64 clear[2];
    float a, b, c, d, e;
    __m128 axis;
    void* transform;
    int flags;
    bool isRay, isSwept;
    short reserved;
    int type, mode;
};
#pragma pack(pop)
struct Engine
{
    virtual void R0() = 0;
    virtual void R1() = 0;
    virtual void R2() = 0;
    virtual void TraceRay(Ray*, int, Filter*, Trace*) = 0;
};
struct Overlay
{
    virtual void R0() = 0;
    virtual void R1() = 0;
    virtual void R2() = 0;
    virtual void R3() = 0;
    virtual void R4() = 0;
    virtual void Line(const Vector*, const Vector*, int, int, int, bool, float) = 0;
};
extern "C" void InitFilter_1408AE380(Filter*, Entity*, int);
extern "C" void InitFilter_140C41730(Filter*, Entity*, int);
extern "C" void DestroyFilter_140716530(Filter*);
extern "C" void TraceMarker_140B76E70(Trace*, float, int, int, int, bool, float);
extern "C" void *g_Methods_1414A9800, *g_Methods_1415A69B8;
extern "C" Engine *g_ClientTrace_14D413E80, *g_ServerTrace_14D4EC380;
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" byte *g_Debug_14232E468, *g_Debug_142394A18, *g_Time_14232DEE8, *g_Time_142394AB8;
static FORCEINLINE void Line(const Vector& a, const Vector& b, int red, int green, float duration,
                             Overlay* overlay)
{
    if (overlay)
        overlay->Line(&a, &b, red, green, 0, true, duration);
}
static FORCEINLINE Overlay* TraceLine(const Vector& a, const Vector& b, int red, int green, float duration,
                                      Overlay* overlay, Vector& hit, Trace& trace)
{
    if (overlay)
    {
        overlay->Line(&a, &b, red, green, 0, true, duration);
        hit.z = trace.end.z;
        hit.y = trace.end.y;
        hit.x = trace.end.x;
        _ReadBarrier();
        overlay = g_Overlay_14D4ECC50;
    }
    return overlay;
}
} // namespace

// @decomp va=0x1409e9db0 symbol=BackTrace_1409E9DB0 status=cleaned name=ClientBackTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BackTrace_1409E9DB0(Entity* owner, int index, bool ignore,
                                                    const Vector* start, const Vector* delta, float time,
                                                    Hit* out)
{
    Vector end = *start - *delta;
    Filter filter;
    InitFilter_1408AE380(&filter, owner, 15);
    filter.table = &g_Methods_1414A9800;
    filter.ignore = ignore;
    filter.index = index;
    filter.extra = false;
    Ray ray;
    Trace tr;
    float x = ray.delta.x = end.x - start->x;
    float y = ray.delta.y = end.y - start->y;
    float z = ray.delta.z = end.z - start->z;
    ray.isSwept = x * x + y * y + z * z != 0.f;
    Engine*& engine = g_ClientTrace_14D413E80;
    using TraceFn = void (*)(Engine*, Ray*, int, Filter*, Trace*);
    auto& __restrict table = *reinterpret_cast<TraceFn**>(engine);
    ray.b = ray.c = ray.d = 0.f;
    ray.a = 0.f;
    ray.e = 0.f;
    ray.axis = _mm_set_ps(0, 1, 0, 0);
    ray.transform = nullptr;
    ray.isRay = true;
    ray.type = 0;
    ray.clear[1] = 0;
    ray.clear[0] = 0;
    ray.pad = 0;
    ray.mode = 2;
    ray.flags = 0;
    ray.start = *start;
    table[3](engine, &ray, 0x4640400b, &filter, &tr);
    if (*reinterpret_cast<int*>((g_Debug_14232E468) + 0x6c))
    {
        float duration = *reinterpret_cast<float*>((g_Time_14232DEE8) + 0x68);
        Vector offset = {0, 0, .1f};
        Overlay* overlay;
        Vector hit = tr.end;
        overlay = TraceLine(tr.start + offset, tr.end + offset, 0, 255, duration, g_Overlay_14D4ECC50, hit, tr);
        if (tr.fraction < 1.f)
            Line(hit + offset, end + offset, 255, 0, duration, overlay);
        TraceMarker_140B76E70(&tr, 2.f, 0, 255, 0, true, duration);
    }
    if (tr.fraction < 1.f)
    {
        out->time = time;
        out->point = tr.end;
        out->normalTime = time;
        out->normal = tr.normal;
        out->entity = tr.entity;
        out->flags = tr.flags;
        if (tr.entity)
            out->flags |=
                *reinterpret_cast<int*>(reinterpret_cast<byte*>(tr.entity) + (0x4dc));
    }
    DestroyFilter_140716530(&filter);
}

// @decomp va=0x140fafbc0 symbol=BackTrace_140FAFBC0 status=cleaned name=ServerBackTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BackTrace_140FAFBC0(Entity* owner, int index, bool ignore,
                                                    const Vector* start, const Vector* delta, float time,
                                                    Hit* out)
{
    Vector end = *start - *delta;
    Filter filter;
    InitFilter_140C41730(&filter, owner, 15);
    filter.table = &g_Methods_1415A69B8;
    filter.ignore = ignore;
    filter.index = index;
    filter.extra = false;
    Ray ray;
    Trace tr;
    float x = ray.delta.x = end.x - start->x;
    float y = ray.delta.y = end.y - start->y;
    float z = ray.delta.z = end.z - start->z;
    ray.isSwept = x * x + y * y + z * z != 0.f;
    Engine*& engine = g_ServerTrace_14D4EC380;
    using TraceFn = void (*)(Engine*, Ray*, int, Filter*, Trace*);
    auto& __restrict table = *reinterpret_cast<TraceFn**>(engine);
    ray.b = ray.c = ray.d = 0.f;
    ray.a = 0.f;
    ray.e = 0.f;
    ray.axis = _mm_set_ps(0, 1, 0, 0);
    ray.transform = nullptr;
    ray.isRay = true;
    ray.type = 0;
    ray.clear[1] = 0;
    ray.clear[0] = 0;
    ray.pad = 0;
    ray.mode = 2;
    ray.flags = 0;
    ray.start = *start;
    table[3](engine, &ray, 0x4640400b, &filter, &tr);
    if (*reinterpret_cast<int*>((g_Debug_142394A18) + 0x6c))
    {
        float duration = *reinterpret_cast<float*>((g_Time_142394AB8) + 0x68);
        Vector offset = {0, 0, .1f};
        Overlay* overlay;
        Vector hit = tr.end;
        overlay = TraceLine(tr.start + offset, tr.end + offset, 0, 255, duration, g_Overlay_14D4ECC50, hit, tr);
        if (tr.fraction < 1.f)
            Line(hit + offset, end + offset, 255, 0, duration, overlay);
        TraceMarker_140B76E70(&tr, 2.f, 0, 255, 0, true, duration);
    }
    if (tr.fraction < 1.f)
    {
        out->time = time;
        out->point = tr.end;
        out->normalTime = time;
        out->normal = tr.normal;
        out->entity = tr.entity;
        out->flags = tr.flags;
        if (tr.entity)
            out->flags |=
                *reinterpret_cast<int*>(reinterpret_cast<byte*>(tr.entity) + (0x3a8));
    }
    DestroyFilter_140716530(&filter);
}
} // namespace src_m1

// --- Merged from zq2s_sentry_think.cpp ---
namespace src_m2 {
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
extern "C" void StopSequence_140CCCCA0(byte*);
extern "C" void Finish_140B4E700(byte*);

extern "C" void SetSentryState_14103CE20(byte*, int);
extern "C" void UpdateTransform_140D00790(byte*);
extern "C" void ResetSentry_140E8F860(byte*, int);
extern "C" void SentryIdle_14103C3D0(byte*);

// @decomp va=0x14103b470 symbol=SentryThink_14103B470 status=cleaned name=SentryThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SentryThink_14103B470(byte* self)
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
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        UpdateTransform_140D00790(self);
    float pitch = Field<volatile float>(self, 0x45c);
    Field<volatile float>(self, 0x6684) = pitch;
    Field<volatile float>(self, 0x6688) = Field<volatile float>(self, 0x460);
    Field<volatile float>(self, 0x668c) = Field<volatile float>(self, 0x464);
    Field<volatile float>(self, 0x6690) = pitch;
    Field<volatile float>(self, 0x6694) = Field<volatile float>(self, 0x6688);
    new (self + 0x6698) float(Field<volatile float>(self, 0x668c));


    if (Field<int>(self, 0xd04) != 0xff)
    {
        self[0x6668] = 1;
        Field<SentryCallbacks*>(self, 0)->SetActivity(self, 0xff);
        Variant value;
        Fire_140D0D140(reinterpret_cast<Output*>(self + 0x66a8), value, nullptr, self, 0.f);
    }

    if (Field<SentryCallbacks*>(self, 0)->Done(self))
    {
        Field<SentryCallbacks*>(self, 0)->SetActivity(self, 0x100);
        if (Field<float>(self, 0xff4) != 0.f)
        {
            MarkChanged(self);
            Field<float>(self, 0xff4) = 0.f;
        }
        StopSequence_140CCCCA0(self);
        Finish_140B4E700(self);
        ResetSentry_140E8F860(self, 2);
        Field<Think>(self, 0x38) = SentryIdle_14103C3D0;
        SetSentryState_14103CE20(self, 0);
    }
}
} // namespace src_m2

// --- Merged from zq2s_server_indexed.cpp ---
namespace src_m3 {
namespace ServerWeaponIndexed
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x78];
    unsigned top;
    byte space[12];
    ScriptArg* stack;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    byte pad[0x1678];
    void* callbacks[34];
};

extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(Weapon*);
extern "C" void ScriptCall_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
struct Seed
{
    int id;
    byte pad[20];
};
extern "C" Seed g_CallbackSeeds_14172C944[];

// @decomp va=0x140fffd20 symbol=InvokeServerWeaponCallback_140FFFD20 status=cleaned name=InvokeServerWeaponCallback subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool InvokeServerWeaponCallback_140FFFD20(Weapon* self, int index, void*, ScriptArg* result, const ScriptArg* extra, bool stacked)
{
    void*& callback = self->callbacks[index];
    if (!callback)
        return false;
    if (g_Seed_141725118 != -1)
    {
        auto* random = &g_Random_14241D000;
        int seed = HashThreeWords_140C40FC0(g_Seed_141725118, g_CallbackSeeds_14172C944[index].id, 0);
        random->methods[0](random, seed);
    }
    ScriptArg args[2];
    ScriptArg* arguments;
    int count;
    if (stacked)
    {
        VM* vm = g_ScriptVM_14D4EA680->vm;
        ScriptArg value = vm->stack[vm->top - 1];

        args[0].object = self ? GetScriptInstance_140B5EB70(self) : nullptr;
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = &value;
        args[1].type = 0x230000;
        ScriptCall_141055BF0(g_ScriptVM_14D4EA680, callback, args, 2, result, nullptr);
        return true;
    }
    else
    {
        union
        {
            ScriptArg arg;
            __declspec(align(16)) ScriptArg value;
        };
        if (extra)
        {
            value = *extra;

            void* obj = self ? GetScriptInstance_140B5EB70(self) : nullptr;
            args[0].flags = 0;
            args[0].kind = 35;
            args[0].object = obj;
            args[1] = value;
            arguments = args;
            count = 2;
        }
        else
        {
            void* obj = self ? GetScriptInstance_140B5EB70(self) : nullptr;
            arg.type = 0x230000;
            arg.object = obj;
            arguments = &arg;
            count = 1;
        }
        ScriptCall_141055BF0(g_ScriptVM_14D4EA680, callback, arguments, count, result, nullptr);
        return true;
    }
}
}
} // namespace src_m3

// --- Merged from zq2s_server_weapon_reaction.cpp ---
namespace src_m4 {
// Choose a weapon response or defend against a target in the forward half-plane.

namespace ServerWeaponReaction
{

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
static FORCEINLINE byte* CheckedSlot(unsigned handle)
{
    const auto& slot = g_Entries_14241F1A8[int((u16)handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
static FORCEINLINE byte* Resolve(unsigned handle)
{
    return handle == ~0u ? nullptr : CheckedSlot(handle);
}

struct Vec { float x, y, z; };
extern "C" void Transform_140D00790(byte*);
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" byte* g_WeaponGlobals_14D4EC368;

static FORCEINLINE void Update(byte* self)
{
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        Transform_140D00790(self);
}

extern "C" bool Blocked_141030950(byte*);
extern "C" bool CanDefendAgainst_14102FD10(byte*, byte*);
extern "C" void AIDefense_14102FED0(byte*, byte*);
extern "C" bool NPC_CheckHealthRoll_Sv_1410303b0(byte*);
extern "C" void Respond_14102FA40(byte*, byte*, float);

static FORCEINLINE byte* LookupSlot(const unsigned& src)
{
    const unsigned handle = src;
    const auto& slot = g_Entries_14241F1A8[handle == ~0u ? 0xffffu : (handle & 0xffffu)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static FORCEINLINE byte* Lookup(const unsigned& src)
{
    return src == ~0u ? nullptr : LookupSlot(src);
}

static FORCEINLINE bool Facing(byte* self, byte* target)
{
    Update(target);
    Update(self);
    const Vec& from = Field<Vec>(self, 0x450);
    const Vec& to = Field<Vec>(target, 0x450);
    Update(self);
    Vec forward;
    forward.z = 0.f;
    SinCos_1403184D0(Field<float>(self, 0x460) * 0.01745329238474369f, &forward.y, &forward.x);
    return (to.x - from.x) * forward.x + (to.y - from.y) * forward.y + (to.z - from.z) * forward.z > 0.f;
}

static FORCEINLINE bool Aiming(byte* self)
{
    const int mode = Field<int>(self, 0x6ab0);
    return mode == 1 || mode == 2;
}

// @decomp va=0x1410306b0 symbol=AIReact_1410306B0 status=cleaned name=AIReact subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool AIReact_1410306B0(byte* self, byte* target, int priority)
{
    if (Blocked_141030950(self))
        return false;
    int* state = Field<int*>(self, 0x5980);
    bool facing;
    if (state && *state == 0x52)
        goto rejected;
    facing = Facing(self, target);
    if (self[0x6a94])
    {
        const float value = Field<float(**)(byte*)>(target, 0)[0x498 / 8](target);
        if (Field<float>(g_WeaponGlobals_14D4EC368, 0x10) - Field<float>(self, 0x5d00) > 2.f && !facing)
            return false;
        if (Aiming(self) && Resolve(Field<unsigned>(self, 0x6ab4)))
        {
            byte* weapon = CheckedSlot(Field<unsigned>(self, 0x6ab4));
            if (weapon && Field<float>(weapon, 0x22c8) > value)
                goto defend;
        }
        if (NPC_CheckHealthRoll_Sv_1410303b0(self) && Aiming(self) && Lookup(Field<unsigned>(self, 0x6ab4)))
        {
            byte* weapon = LookupSlot(Field<unsigned>(self, 0x6ab4));
            if (weapon)
            {
                if (Field<float>(self, 0x6a98) > 0.f || priority > 2)
                    Respond_14102FA40(self, weapon, Field<float>(weapon, 0x22bc));
                else
                    Respond_14102FA40(self, weapon, Field<float>(weapon, 0x22b8));
                return true;
            }
        }
    }
defend:
    if (facing && CanDefendAgainst_14102FD10(self, target) && NPC_CheckHealthRoll_Sv_1410303b0(self))
    {
        AIDefense_14102FED0(self, target);
        return true;
    }
rejected:
    return false;
}
}
} // namespace src_m4

// --- Merged from zqnt_actreset.cpp ---
namespace src_m5 {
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

extern "C" float Duration_14101BF40(byte*);
extern "C" void SetEnd_140FEA8A0(byte*, float);
extern "C" int Mode_14101DA20(byte*);
extern "C" int CanReset_14101DD30(byte*, int);
extern "C" void Reset_14100DE00(byte*);
extern "C" void Clear_14101C950(byte*);
extern "C" bool Fire_141009AB0(byte*);

static DECOMP_NOINLINE float WeaponTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) &&
        Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
}

template<class T>
static FORCEINLINE void ResetField(byte* self, size_t offset)
{
    if (Field<T>(self, offset))
    {
        Field<void(**)(byte*,byte*)>(self, 0x1258)[0](self + 0x1258, self + offset);
        Field<T>(self, offset) = 0;
    }
}

// @decomp va=0x141013dc0 symbol=ActivityReset_141013DC0 status=cleaned name=ActivityReset subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ActivityReset_141013DC0(byte* self)
{
    switch (Field<int>(self, 0x1234))
    {
    case 1: case 3: case 5: case 9: case 10: case 12: case 13: case 14: case 19: case 20: case 21:
        break;
    default:
        return;
    }
    if (Field<byte>(self, 0x129e))
        return;
    float now = WeaponTime_1410038B0(self);
    SetTime(self, 0x11f8, now);
    float remaining = Duration_14101BF40(self) + Field<float>(self, 0x11f4) - now;
    SetEnd_140FEA8A0(self, (remaining > 0.f ? remaining : 0.f) + now);
    if (Field<byte>(self, 0x1cce) && Field<int>(self, 0x1234) == 20)
    {
        SetTime(self, 0x154c, 0.f);
        ResetField<int>(self, 0x12f4);
        SetTime(self, 0x1544, 0.f);
        if (Field<int>(self, 0x1ac8) > 0 && !Field<int>(self, 0x1224)
            && CanReset_14101DD30(self, Mode_14101DA20(self)))
            Reset_14100DE00(self);
    }
    if (Field<int>(self, 0x1234) == 13)
    {
        ResetField<byte>(self, 0x1296);
        ResetField<int>(self, 0x12f0);
    }
    if (Field<int>(self, 0x1244) != -1)
    {
        float end = Field<float>(self, 0x1250);
        Clear_14101C950(self);
        if (end > Field<float>(g_WeaponGlobals_14D4EC368, 0x28))
            SetTime(self, 0x1230, end);
    }
    if (Field<byte>(self, 0x1c88) && !Field<int>(self, 0x12ec) && Field<byte>(self, 0x12a2))
    {
        if (Field<float>(self, 0x131c) >= WeaponTime_1410038B0(self))
            Fire_141009AB0(self);
        _ReadWriteBarrier();
        ResetField<byte>(self, 0x12a2);
    }
}
} // namespace src_m5

// --- Merged from zqpair_planes.cpp ---
namespace src_m6 {
namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    FORCEINLINE Vector operator+(const Vector& v) const
    {
        return {x + v.x, y + v.y, z + v.z};
    }
    FORCEINLINE Vector operator*(const Vector& v) const
    {
        return {x * v.x, y * v.y, z * v.z};
    }
    FORCEINLINE Vector operator*(float f) const
    {
        return {x * f, y * f, z * f};
    }
    FORCEINLINE Vector operator-() const
    {
        return {-x, -y, -z};
    }
    FORCEINLINE float Dot(const Vector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};
extern "C" Vector g_Origin_167215060;
extern "C" byte *g_Margin_14233A598, *g_Margin_1427C8B18;
} // namespace

// @decomp va=0x1409dc900 symbol=InsidePlanes_1409DC900 status=cleaned name=InsidePlanesClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool InsidePlanes_1409DC900(const Vector* origin, const Vector* center,
                                                       const Vector* padding, const Vector* point,
                                                       const Vector* volatile extentArg,
                                                       const Vector* volatile planesArg, const Vector* unused,
                                                       const Vector* volatile boundsArg)
{
    auto extent = extentArg;
    auto planes = planesArg;
    auto bounds = boundsArg;
    for (int i = 0; i < 4; ++i)
    {
        Vector n = planes[i];
        Vector edge = *origin + (-n) * (*extent);
        if (point->Dot(n) - edge.Dot(n) < 0.f)
        {
            float margin = *reinterpret_cast<float*>(g_Margin_14233A598 + 0x68);
            if (!(margin > 0.f))
                return false;
            for (int j = 0; j < 5; ++j)
            {
                Vector face = bounds[j];
                Vector offset = {g_Origin_167215060.x, g_Origin_167215060.y, g_Origin_167215060.z};
                if (j)
                {
                    offset = offset + (-face) * (*extent);
                    offset = offset + (-face) * margin * (*padding);
                }
                if (point->Dot(face) - (*center + offset).Dot(face) < 0.f)
                    return false;
            }
        }
    }
    return true;
}
// @decomp va=0x140fa4b90 symbol=InsidePlanes_140FA4B90 status=cleaned name=InsidePlanesServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool InsidePlanes_140FA4B90(const Vector* origin, const Vector* center,
                                                       const Vector* padding, const Vector* point,
                                                       const Vector* volatile extentArg,
                                                       const Vector* volatile planesArg, const Vector* unused,
                                                       const Vector* volatile boundsArg)
{
    auto extent = extentArg;
    auto planes = planesArg;
    auto bounds = boundsArg;
    for (int i = 0; i < 4; ++i)
    {
        Vector n = planes[i];
        Vector edge = *origin + (-n) * (*extent);
        if (point->Dot(n) - edge.Dot(n) < 0.f)
        {
            float margin = *reinterpret_cast<float*>(g_Margin_1427C8B18 + 0x68);
            if (!(margin > 0.f))
                return false;
            for (int j = 0; j < 5; ++j)
            {
                Vector face = bounds[j];
                Vector offset = {g_Origin_167215060.x, g_Origin_167215060.y, g_Origin_167215060.z};
                if (j)
                {
                    offset = offset + (-face) * (*extent);
                    offset = offset + (-face) * margin * (*padding);
                }
                if (point->Dot(face) - (*center + offset).Dot(face) < 0.f)
                    return false;
            }
        }
    }
    return true;
}
} // namespace src_m6

// --- Merged from zqpair_tangent.cpp ---
namespace src_m7 {
// Source Engine game/shared: zipline control point tangents.
namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector operator-(const Vector& v) const
    {
        return {x - v.x, y - v.y, z - v.z};
    }
    FORCEINLINE bool operator==(const Vector& v) const
    {
        return x == v.x && y == v.y && z == v.z;
    }
};
struct Node
{
    void** table;
    template <int offset, class T> FORCEINLINE T& At()
    {
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);
    }
    template <bool alternateLayout> FORCEINLINE Node* Config()
    {
        return reinterpret_cast<Node* (*)(Node*)>(table[(alternateLayout ? 0x270 : 0x570) / 8])(this);
    }
    template <bool alternateLayout> FORCEINLINE bool Curved()
    {
        return Config<alternateLayout>()->At<alternateLayout ? 0xb1c : 0xa0c, bool>();
    }
    template <bool alternateLayout> FORCEINLINE const Vector& Position()
    {
        return At<alternateLayout ? 0x554 : 0x158, Vector>();
    }
};
extern "C" Node* WeaponField_FindFirst(Node*);
extern "C" Node* Zipline_WalkChainA_Sv_140fea010(Node*);
extern "C" Node* WeaponField_FindSecond(Node*);
extern "C" Node* Zipline_WalkChainB_Sv_140fea100(Node*);
extern "C" bool FindCurve_140FE9800(const Vector&, const Vector&, const Vector&, const Vector&, Vector&,
                                    Vector&, float&, float&);
extern "C" Vector RotateAroundAxis_140FE95A0(Vector, const Vector&, float);
template <bool alternateLayout> static FORCEINLINE Node* Forward(Node* n)
{
    return (alternateLayout ? Zipline_WalkChainA_Sv_140fea010 : WeaponField_FindFirst)(n);
}
template <bool alternateLayout> static FORCEINLINE Node* Back(Node* n)
{
    return (alternateLayout ? Zipline_WalkChainB_Sv_140fea100 : WeaponField_FindSecond)(n);
}

static FORCEINLINE bool Curve(const Vector& a, const Vector& b, Vector following, Vector next, Vector& center,
                              Vector& axis, float& radius, float& angle)
{
    return FindCurve_140FE9800(a, b, next, following, center, axis, radius, angle);
}
template <bool alternateLayout, bool previous>
static FORCEINLINE void Resolve(Vector current, Vector prior, Node* next, Node* after, Vector& fallback)
{
    if (prior == current)
        return;
    Vector bend = current;
    Vector c = next->Position<alternateLayout>();
    Vector d = after->Position<alternateLayout>();
    Vector center, axis;
    float radius, angle;
    if (!Curve(prior, current, d, c, center, axis, radius, angle))
        return;
    // Rotate the radius through a quarter turn to get the tangent.
    Vector result = RotateAroundAxis_140FE95A0(bend - center, axis, 1.57079632679f);
    if (previous)
        result = RotateAroundAxis_140FE95A0(result, axis, angle);
    fallback = result;
}
template <bool alternateLayout, bool previous> static FORCEINLINE void Tangent(Node* n, Vector& fallback)
{
    if (!n || !n->Curved<alternateLayout>())
        return;
    Node* prior = n;
    if (Node* prev = Back<alternateLayout>(n))
        prior = prev;
    Node* next = Forward<alternateLayout>(n);
    if (!next)
        return;
    Node* following = Forward<alternateLayout>(next);
    Node* after = following ? following : next;
    Resolve<alternateLayout, previous>(n->Position<alternateLayout>(), prior->Position<alternateLayout>(),
                                       next, after, fallback);
}

} // namespace

// @decomp va=0x140a23740 symbol=Tangent_140A23740 status=cleaned name=ZiplineTangent_140A23740 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector Tangent_140A23740(Node* n)
{
    constexpr bool alternateLayout = false;
    int mode;
    if (n->Curved<alternateLayout>())
        mode = 2;
    else
    {
        Node* prev = Back<alternateLayout>(n);
        if (prev && prev->Curved<alternateLayout>())
            mode = 1;
        else
            mode = n->Config<alternateLayout>()->At<alternateLayout ? 0xb18 : 0xa08, int>();
    }
    Node* prior = n;
    if (Node* prev = Back<alternateLayout>(n))
        prior = prev;
    Node* next = Forward<alternateLayout>(n);
    if (next)
    {
        Forward<alternateLayout>(next);
        Vector a = prior->Position<alternateLayout>();
        Vector b = n->Position<alternateLayout>();
        Vector c = next->Position<alternateLayout>();
        Vector result;
        if (mode == 1)
        {
            result = b - a;
            Tangent<alternateLayout, true>(Back<alternateLayout>(n), result);
        }
        else if (mode == 2)
        {
            result = c - b;
            Tangent<alternateLayout, false>(n, result);
        }
        else
            result = c - a;
        return result;
    }
    return {0, 0, 0};
}

// @decomp va=0x140fea1f0 symbol=Tangent_140FEA1F0 status=cleaned name=ZiplineTangent_140FEA1F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector Tangent_140FEA1F0(Node* n)
{
    constexpr bool alternateLayout = true;
    int mode;
    if (n->Curved<alternateLayout>())
        mode = 2;
    else
    {
        Node* prev = Back<alternateLayout>(n);
        if (prev && prev->Curved<alternateLayout>())
            mode = 1;
        else
            mode = n->Config<alternateLayout>()->At<alternateLayout ? 0xb18 : 0xa08, int>();
    }
    Node* prior = n;
    if (Node* prev = Back<alternateLayout>(n))
        prior = prev;
    Node* next = Forward<alternateLayout>(n);
    if (next)
    {
        Forward<alternateLayout>(next);
        Vector a = prior->Position<alternateLayout>();
        Vector b = n->Position<alternateLayout>();
        Vector c = next->Position<alternateLayout>();
        Vector result;
        if (mode == 1)
        {
            result = b - a;
            Tangent<alternateLayout, true>(Back<alternateLayout>(n), result);
        }
        else if (mode == 2)
        {
            result = c - b;
            Tangent<alternateLayout, false>(n, result);
        }
        else
            result = c - a;
        return result;
    }
    return {0, 0, 0};
}
} // namespace src_m7

// --- Merged from zqpair_travel.cpp ---
namespace src_m8 {
namespace
{
struct Globals
{
    byte pad[0x30];
    float interval;
};
extern "C" Globals *g_Globals_14171F448, *g_Globals_14D4EC368;
extern "C" float g_MinLength_163FEA524;
static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
static FORCEINLINE float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    FORCEINLINE Vector operator-(const Vector& v) const
    {
        return {x - v.x, y - v.y, z - v.z};
    }
    FORCEINLINE Vector operator+(const Vector& v) const
    {
        return {x + v.x, y + v.y, z + v.z};
    }
    FORCEINLINE Vector operator*(float scale) const
    {
        return {x * scale, y * scale, z * scale};
    }
    FORCEINLINE Vector operator-() const
    {
        return {-x, -y, -z};
    }
    FORCEINLINE float Dot(const Vector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
    FORCEINLINE float Length() const
    {
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(Dot(*this))));
    }
    FORCEINLINE Vector Unit() const
    {
        return *this * (1.f / Max(Length(), g_MinLength_163FEA524));
    }
};
static FORCEINLINE float Length(const Vector* points, const float* lengths, int i)
{
    // Negative entries mark segments whose length must be computed from their endpoints.
    float value = lengths[i - 1];
    return value >= 0.f ? value : (points[i] - points[i - 1]).Length();
}
static FORCEINLINE float Total(const Vector* points, const float* lengths, int count)
{
    float total = 0.f;
    for (int i = 1; i < count; ++i)
        total += Length(points, lengths, i);
    return total;
}
static FORCEINLINE Vector Interpolate(float factor, const Vector& b, const Vector& a)
{
    return a + (b - a) * factor;
}
static FORCEINLINE Vector Sample(const Vector* points, const float* lengths, int count, float distance,
                                 int* left, int* right)
{
    for (int i = 1; i < count; ++i)
    {
        const Vector* pair = points + i - 1;
        float length = Length(pair, lengths + (i - 1), 1);
        if (length >= distance)
        {
            if (left)
                *left = i - 1;
            if (right)
                *right = i;
            if (length > 0.f)
                return Interpolate(distance / length, pair[1], pair[0]);
            return pair[0];
        }
        distance -= length;
    }
    if (left)
        *left = count - 2;
    if (right)
        *right = count - 1;
    return points[count - 1];
}
} // namespace
static FORCEINLINE float DotSq(float vx, float vy, float vz)
{
    float x = vx * vx;
    float y = vy * vy;
    float z = vz * vz;
    return x + y + z;
}
static FORCEINLINE Vector Velocity(Vector direction, bool reverse, float speed)
{
    float scale =
        1.f / Max(_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(DotSq(direction.x, direction.y, direction.z)))),
                  g_MinLength_163FEA524);
    direction.x *= scale;
    direction.y *= scale;
    direction.z *= scale;
    if (reverse)
        direction = -direction;
    direction = direction * speed;
    return direction;
}

// @decomp va=0x140a0d980 symbol=Travel_140A0D980 status=cleaned name=ZiplineTravelServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Travel_140A0D980(bool reverse, bool shortStop, float acceleration,
                                                 float maxSpeed, const Vector* points, const float* lengths,
                                                 int count, float fraction, const Vector* velocity,
                                                 Vector* __restrict positionOut, Vector* velocityOut,
                                                 float* fractionOut)
{
    constexpr bool client = false;
    float total = Total(points, lengths, count);
    int first, second;
    Sample(points, lengths, count, total * fraction, &first, &second);
    // Short forward rides stop 30 units before the final point.
    float target = reverse ? 0.f : shortStop ? Max(0.f, total - 30.f) / total : 1.f;
    Vector axis = (points[second] - points[first]).Unit();
    if (fraction > target)
        axis = -axis;
    float speed = Max(.01f, axis.Dot(*velocity));
    float interval = (client ? g_Globals_14D4EC368 : g_Globals_14171F448)->interval;
    speed = Min(maxSpeed, speed + interval * acceleration);
    float step = interval * speed / total;
    float next = fraction > target ? Max(target, fraction - step) : Min(target, step + fraction);
    *positionOut = Sample(points, lengths, count, Total(points, lengths, count) * next, &first, &second);
    *velocityOut = Velocity(points[second] - points[first], reverse, speed);
    *fractionOut = next;
}
// @decomp va=0x140fd0bc0 symbol=Travel_140FD0BC0 status=cleaned name=ZiplineTravelClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Travel_140FD0BC0(bool reverse, bool shortStop, float acceleration,
                                                 float maxSpeed, const Vector* points, const float* lengths,
                                                 int count, float fraction, const Vector* velocity,
                                                 Vector* __restrict positionOut, Vector* velocityOut,
                                                 float* fractionOut)
{
    constexpr bool client = true;
    float total = Total(points, lengths, count);
    int first, second;
    Sample(points, lengths, count, total * fraction, &first, &second);
    // Short forward rides stop 30 units before the final point.
    float target = reverse ? 0.f : shortStop ? Max(0.f, total - 30.f) / total : 1.f;
    Vector axis = (points[second] - points[first]).Unit();
    if (fraction > target)
        axis = -axis;
    float speed = Max(.01f, axis.Dot(*velocity));
    float interval = (client ? g_Globals_14D4EC368 : g_Globals_14171F448)->interval;
    speed = Min(maxSpeed, speed + interval * acceleration);
    float step = interval * speed / total;
    float next = fraction > target ? Max(target, fraction - step) : Min(target, step + fraction);
    *positionOut = Sample(points, lengths, count, Total(points, lengths, count) * next, &first, &second);
    *velocityOut = Velocity(points[second] - points[first], reverse, speed);
    *fractionOut = next;
}
} // namespace src_m8

// --- Merged from zqsl_sortbatch.cpp ---
namespace src_m9 {
namespace
{
struct Vec3 { float x, y, z; };
struct Item
{
    byte pad[0x38];
    byte flags;
    byte pad1[0x47];
    Vec3* position;
};

struct Group
{
    byte pad[0x38];
    void* owner;
    byte flags;
    byte pad1[0x4f];
    Vec3 previous;
    byte pad2[4];
    Vec3 current;
    byte pad3[0x24];
    Item** items;
    unsigned count;
    byte pad4[0xd4];
    Vec3 direction;
    byte pad5[4];
    Vec3 velocity;
};

struct Record
{
    Item* item;
    float distance;
};

struct Entry
{
    Item* item;
    byte data[0x248];
};

struct Batch
{
    int count;
    Entry entries[1];
};

extern "C" bool Phys_CmpZ_140aa5900(const Record&, const Record&);
extern "C" void SortRecords_140AA6F10(Record*, Record*, ptrdiff_t, bool (*)(const Record&, const Record&));
extern "C" byte g_BatchData_1693F4480[];
extern "C" long g_BatchOffset_14D4E6D34;
extern "C" void ProcessBatch_140AA4DF0(Batch*, void*);
}

// @decomp va=0x140aa5910 symbol=BuildBatches_140AA5910 status=cleaned name=BuildBatches subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BuildBatches_140AA5910(Group** groups, size_t count, void* context)
{
    for (size_t i = 0; i < count; ++i)
    {
        Group* group = groups[i];
        if (group->flags & 4)
            continue;
        if (group->current.x == group->previous.x &&
            group->current.y == group->previous.y &&
            group->current.z == group->previous.z &&
            group->velocity.x == 0 && group->velocity.y == 0 && group->velocity.z == 0 &&
            group->owner)
            continue;

        float x = group->direction.x;
        float y = group->direction.y;
        float z = group->direction.z;
        Record sorted[4096];
        int n = 0;
        for (unsigned j = 0; j < group->count; ++j)
        {
            Item* item = group->items[j];
            if (item->flags & 8)
            {
                Record& record = sorted[n++];
                record.item = item;
                const Vec3& p = *item->position;
                record.distance = x * p.x + y * p.y + z * p.z;
            }
        }
        SortRecords_140AA6F10(sorted, sorted + n, n, Phys_CmpZ_140aa5900);
        long offset = _InterlockedExchangeAdd(&g_BatchOffset_14D4E6D34, 8 + n * sizeof(Entry));
        Batch* batch = reinterpret_cast<Batch*>(g_BatchData_1693F4480 + offset);
        batch->count = n;
        for (int j = 0; j < n; ++j)
            batch->entries[j].item = sorted[j].item;
        ProcessBatch_140AA4DF0(batch, context);
    }
}
} // namespace src_m9

// --- Merged from zqwc_aim_delta.cpp ---
namespace src_m10 {
// Weapons and combat: computes the aim delta vector between source and target entities.

namespace
{
struct Vector { float x, y, z; };
using Test = bool(*)(byte*);
using Center = Vector*(*)(byte*, Vector*);
}

extern "C" Vector* Combat_GetAimPoint_Server_140F9EEF0(Vector*, byte*, byte*, bool);
extern "C" void UpdatePosition_140D00790(byte*);
extern "C" void Server_ComputeHitOrigin_140BE1970(byte*, Vector*, int);
extern "C" byte* g_AimOffset_142315318;

static FORCEINLINE bool Check(byte* entity, int offset)
{
    return (*reinterpret_cast<Test**>(entity))[offset / 8](entity);
}

// @decomp va=0x140f9efc0 symbol=ComputeAimDelta_140F9EFC0 status=cleaned name=ComputeAimDelta subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* ComputeAimDelta_140F9EFC0(Vector* result, byte* source, byte* target, bool adjust)
{
    Vector point, origin;
    Combat_GetAimPoint_Server_140F9EEF0(&point, source, target, adjust);
    if (adjust && Check(source, 0x2e8) &&
        (!target || (!Check(target, 0x2e8) && !Check(target, 0x230) && !Check(target, 0x310))))
    {
        if (byte(*reinterpret_cast<u32*>(source + 0x230) >> 11) & 1)
            UpdatePosition_140D00790(source);
        const Vector& pos = *reinterpret_cast<Vector*>(source + 0x450);
        origin = {pos.x, pos.y, *reinterpret_cast<float*>(source + 0x5b00) + 1.f + pos.z};
    }
    else if (Check(source, 0x2e8))
    {
        Vector tmp;
        Server_ComputeHitOrigin_140BE1970(Check(source, 0x2e8) ? source : nullptr, &tmp, 0);
        origin = tmp;
    }
    else
    {
        Vector tmp;
        const Vector* value = (*reinterpret_cast<Center**>(source))[0x4a8 / 8](source, &tmp);
        origin = {value->x, value->y, value->z};
    }
    result->x = point.x - origin.x;
    result->y = point.y - origin.y;
    result->z = point.z - origin.z;
    if (adjust && (!target || (!Check(target, 0x2e8) && !Check(target, 0x230))))
        result->z += *reinterpret_cast<float*>(g_AimOffset_142315318 + 0x68);
    return result;
}
} // namespace src_m10

// --- Merged from zqwc_client_best_edge.cpp ---
namespace src_m11 {
namespace ClientBestEdge
{
struct Vector
{
    float x,y,z;
    FORCEINLINE float LengthSquared() const
    {
        return x*x+y*y+z*z;
    }
};
struct Face
{
    int count;
    byte pad[16];
};
struct Hull
{
    byte pad[8];
    int count;
    byte reserved[12];
    Vector* vertices;
    byte gap[8];
    byte* indices;
    byte tail[0x14];
    Face faces[1];
};

// @decomp va=0x140a7fcb0 symbol=FindHullEdge_140A7FCB0 status=cleaned name=FindHullEdge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte FindHullEdge_140A7FCB0(Hull* hull, byte id, const Vector& dir, float* score)
{
    int count = hull->count;
    const Face* face = hull->faces;
    const byte* indices = hull->indices;
    byte best = 255;
    float maximum = 0.f;
    *score = 0.f;
    do
    {
        int n = face->count;
        const byte* index = indices;
        byte prev = indices[n-1];
        do
        {
            byte curr = *index;
            if (curr == id || prev == id)
            {
                const Vector& b = hull->vertices[prev];
                const Vector& a = hull->vertices[curr];
                Vector edge = {a.x-b.x,a.y-b.y,a.z-b.z};
                Vector cross = {dir.y*edge.z-dir.z*edge.y, dir.z*edge.x-dir.x*edge.z, dir.x*edge.y-dir.y*edge.x};
                float value = cross.LengthSquared()/edge.LengthSquared();
                if (value > maximum)
                {
                    maximum = value;
                    best = id == curr ? prev : curr;
                }
            }
            ++index;
            prev = curr;
        } while (--n);
        ++face;
        indices += 32;
    } while (--count);
    *score = maximum;
    return maximum > 0.f ? best : 255;
}
}
} // namespace src_m11

// --- Merged from zqwc_client_debug_range.cpp ---
namespace src_m12 {
namespace ClientDebugRange
{
struct Vector { float x,y,z; };
struct Matrix { float m[3][4]; };
struct Color { byte r,g,b,a; };
struct Settings
{
    byte pad[0x78];
    Vector mins,maxs;
    int index;
    bool local;
};
struct Context
{
    byte pad[0x50];
    float time;
};
extern "C" void Position_140B17CA0(Context*, int, float, Vector*);
extern "C" __declspec(noalias) void Transform_140B18150(Context*, int, float, Matrix*);
extern "C" __declspec(noalias) void AngleMatrix_14042CFC0(const Vector*, Matrix*);
extern "C" void DrawBox_1403371E0(const Matrix*, const Vector*, const Vector*, Color, bool);
extern "C" const Vector g_ZeroAngles_167215070;

FORCEINLINE void Rotate(const Vector& v, const Matrix& mat, Vector& out)
{
    out.x = v.x * mat.m[0][0] + v.y * mat.m[0][1] + v.z * mat.m[0][2];
    out.y = v.x * mat.m[1][0] + v.y * mat.m[1][1] + v.z * mat.m[1][2];
    out.z = v.x * mat.m[2][0] + v.y * mat.m[2][1] + v.z * mat.m[2][2];
}

// @decomp va=0x140ab3bc0 symbol=DrawParticleRange_140AB3BC0 status=cleaned name=DrawParticleRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DrawParticleRange_140AB3BC0(const Settings* self, Context* ctx)
{
    Matrix transform;
    Vector origin;
    origin.x = 0.f;
    origin.y = 0.f;
    origin.z = 0.f;
    Vector mins = self->mins;
    Vector maxs = self->maxs;
    if (self->local)
    {
        Transform_140B18150(ctx,self->index,ctx->time,&transform);
        Rotate(self->mins,transform,mins);
        Rotate(self->maxs,transform,maxs);
    }
    else
        Position_140B17CA0(ctx,self->index,ctx->time,&origin);
    Color color = {192,192,0,255};

    AngleMatrix_14042CFC0(&g_ZeroAngles_167215070,&transform);
    transform.m[0][3] = origin.x;
    transform.m[1][3] = origin.y;
    transform.m[2][3] = origin.z;
    DrawBox_1403371E0(&transform,&mins,&maxs,color,false);
}
}
} // namespace src_m12

// --- Merged from zqwc_client_particle_bias.cpp ---
namespace src_m13 {
extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace ClientParticleBias
{
struct Settings
{
    struct Methods
    {
        void* pad[49];
        int (*attribute)(Settings*);
    }* methods;
    byte pad[0x7c];
    float lo,hi,offset,exponent;
    bool flip;
};
extern "C" const float g_Random_14131BD50[4096];
extern "C" __declspec(noalias) float powf(float,float);
struct Context
{
    byte pad[0x228];
    float* data[25];
    size_t strides[25];
    byte pad2[0x348];
    unsigned cursor;
    unsigned seed;

    FORCEINLINE float* Attribute(int id, int i)
    {
        return data[id] + (i/4)*strides[id] + (i&3);
    }
    FORCEINLINE float Random()
    {
        unsigned index=cursor++;
        return g_Random_14131BD50[(seed+index)&4095];
    }
    FORCEINLINE float Biased(float lo,float hi,float exponent)
    {
        return powf(Random(),float(fabs(double(exponent)))) * (hi-lo) + lo;
    }
};

// @decomp va=0x140ab5750 symbol=BiasParticleAttribute_140AB5750 status=cleaned name=BiasParticleAttribute subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BiasParticleAttribute_140AB5750(Settings* self, Context* ctx, int start, int count)
{
    if (!self->flip)
    {
        while (count--)
        {
            float* target = ctx->Attribute(self->methods->attribute(self),start);
            *target = ctx->Biased(self->lo,self->hi,self->exponent) + self->offset;
            ++start;
        }
    }
    else
    {
        while (count--)
        {
            float* target = ctx->Attribute(self->methods->attribute(self),start);
            float value = ctx->Biased(self->lo,self->hi,self->exponent) + self->offset;
            float sign = ctx->Random();
            if (!(sign+sign-1.f >= 0.f))
                value = -value;
            *target = value;
            ++start;
        }
    }
}
}
} // namespace src_m13

// --- Merged from zqwc_client_particle_range.cpp ---
namespace src_m14 {
extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace ClientParticleRange
{
struct Source
{
    struct Methods
    {
        void* pad[6];
        bool (*enabled)(Source*);
    }* methods;
};
struct Settings
{
    byte pad[0x48];
    bool fixed;
    byte reserved[15];
    Source* source;
};
extern "C" const float g_Random_14131BD50[4096];
extern "C" __declspec(noalias) float powf(float,float);
struct Context
{
    byte pad[0x228];
    float* data[25];
    size_t strides[25];
    byte pad2[0x348];
    unsigned cursor;
    unsigned seed;

    FORCEINLINE float* Attribute(int id, int i)
    {
        return data[id] + (i/4)*strides[id] + (i&3);
    }
    FORCEINLINE float Random()
    {
        unsigned index=cursor++;
        return g_Random_14131BD50[(seed+index)&4095];
    }
    FORCEINLINE float Biased(float lo,float hi,float exponent)
    {
        return powf(Random(),float(fabs(double(exponent)))) * (hi-lo) + lo;
    }
};

extern "C" void Scale_140B14330(Context*, Settings*, float*, int);

// @decomp va=0x140aaef20 symbol=ParticleRange_140AAEF20 status=cleaned name=ParticleRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ParticleRange_140AAEF20(Settings* self, int id, float lo, float hi,
                                                        float exponent, Context* ctx, int first, int count, float scale)
{
    if (!self->fixed)
    {
        float factor;
        if (self->source->methods->enabled(self->source))
            factor = 1.f;
        else
            Scale_140B14330(ctx,self,&factor,0);
        lo *= factor;
        hi *= factor;
    }
    if (scale == 0.f)
        scale = 1.f;
    if (exponent == 1.f)
    {
        while (count--)
        {
            float* target = ctx->Attribute(id,first);
            *target = ((hi-lo)*ctx->Random()+lo)*scale;
            ++first;
        }
    }
    else
    {
        while (count--)
        {
            float* target = ctx->Attribute(id,first);
            *target = ctx->Biased(lo,hi,exponent)*scale;
            ++first;
        }
    }
}
}
} // namespace src_m14

// --- Merged from zqwc_client_screen_space.cpp ---
namespace src_m15 {
namespace ClientScreenSpace
{
struct Vector { union { struct { float x,y,z; }; struct { unsigned xy[2],zBits; }; }; };
struct Matrix;
struct Settings
{
    byte pad[0x78];
    int input, output;
    float limit;
};
struct Control
{
    Vector current, previous, forward, up, right;
    byte pad[0x34];
};
struct Context
{
    byte pad[0x40];
    int flags;
    byte gap[12];
    float time;
    byte pad2[0x18];
    float step;
    byte pad3[0xdc];
    int count;
    Control* volatile controls;
    FORCEINLINE Control& Point(int i)
    {
        i = i < count-1 ? i : count-1;
        return controls[i < 0 ? 0 : i];
    }

};
struct Renderer
{
    struct Methods
    {
        void* pad[28];
        void (*dimensions)(Renderer*, float*, float*);
        Matrix* (*projection)(Renderer*, bool);
    }* methods;
};
struct Manager
{
    byte pad[0x1a0];
    Renderer* renderer;
};
extern "C" Manager* g_Manager_14D4E6D68;
extern "C" bool Project_140F4F6F0(const Vector*, Vector*, const Matrix*);
extern "C" void SetPoint_140AAEE10(Context*, int, const Vector*);

FORCEINLINE float Maximum(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));
}
FORCEINLINE float Minimum(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));
}

// @decomp va=0x140abc440 symbol=ProjectParticlePoint_140ABC440 status=cleaned name=ProjectParticlePoint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectParticlePoint_140ABC440(Settings* self, Context* ctx, float, void*)
{
    if (self->output < 0)
        return;
    const Vector& point = ctx->Point(self->input).current;
    bool useView = (ctx->flags >> 25) & 1;
    Vector source;
    __m128d xy = _mm_load_sd((const double*)point.xy);
    source.zBits = point.zBits;
    _mm_store_sd((double*)source.xy,xy);
    Renderer* renderer = g_Manager_14D4E6D68->renderer;
    Vector out;
    Matrix* projection = renderer->methods->projection(renderer, useView);
    bool behind = Project_140F4F6F0(&source,&out,projection);
    float width,height;
    renderer->methods->dimensions(renderer,&width,&height);
    float factor = 100.f / Maximum(Maximum(width,height),1.f);
    width *= factor;
    height *= factor;
    out.x *= width;
    out.y *= height;
    out.z = behind ? -self->limit : 0.f;
    if (self->limit > 0.f)
    {
        out.x = Minimum(Maximum(out.x,-self->limit),self->limit);
        out.y = Minimum(Maximum(out.y,-self->limit),self->limit);
    }
    SetPoint_140AAEE10(ctx,self->output,&out);
}
}
} // namespace src_m15

// --- Merged from zqwc_client_triangle_edges.cpp ---
namespace src_m16 {
extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace ClientTriangleEdges
{
struct Point { float x,y,z,w; };
struct Triangle
{
    Point a,b,c;
    unsigned flags;
};

FORCEINLINE bool NearZero(float value)
{
    return float(fabs(double(value))) <= 1.1920928955078125e-7f;
}
// @decomp va=0x140a707c0 symbol=CheckTriangleEdge_140A707C0 status=cleaned name=CheckTriangleEdge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CheckTriangleEdge_140A707C0(const Triangle& tri, float u, float v)
{
    unsigned flags = tri.flags;
    if (!(flags & 1) && NearZero(v))
    {
        if ((flags & 8) && NearZero(u))
            return false;
        if ((flags & 16) && NearZero(u-1.f))
            return false;
        if (tri.b.x != tri.a.x)
            return tri.a.x >= tri.b.x;
        if (tri.b.y != tri.a.y)
            return tri.a.y >= tri.b.y;
        if (tri.b.z != tri.a.z)
            return tri.a.z >= tri.b.z;
        return false;
    }
    if (!(flags & 4) && NearZero(u))
    {
        if ((flags & 8) && NearZero(v))
            return false;
        if ((flags & 32) && NearZero(v-1.f))
            return false;
        if (tri.b.x != tri.a.x)
            return tri.c.x >= tri.a.x;
        if (tri.a.y != tri.c.y)
            return tri.c.y >= tri.a.y;
        if (tri.a.z != tri.c.z)
            return tri.c.z >= tri.a.z;
        return false;
    }
    if (!(flags & 2) && NearZero(u+v-1.f))
    {
        if ((flags & 16) && NearZero(v))
            return false;
        if ((flags & 32) && NearZero(u))
            return false;
        if (tri.c.x != tri.b.x)
            return tri.b.x >= tri.c.x;
        if (tri.c.y != tri.b.y)
            return tri.b.y >= tri.c.y;
        if (tri.c.z != tri.b.z)
            return tri.b.z >= tri.c.z;
        return false;
    }
    return false;
}
}
} // namespace src_m16

// --- Merged from zqwc_collision_record.cpp ---
namespace src_m17 {
namespace CollisionRecord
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

extern "C" float g_Time_165710400;
extern "C" Vector g_Zero_167215060;

FORCEINLINE void Capture(Record* record, int index, Object* object)
{
    record->surface[index] = object->surface;
    record->material[index] = object->surface->vtable[0xf8/8](object->surface);
    record->velocity[index].Copy(object->velocity);
    record->angular[index].Copy(object->angular);
}

// @decomp va=0x140a882a0 symbol=RecordCollision_140A882A0 status=cleaned name=RecordCollision subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RecordCollision_140A882A0(Object* self, Object* other, float speed, const Contact& contact)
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
    best->elapsed = g_Time_165710400 - self->surface->lastTime;
    self->surface->lastTime = g_Time_165710400;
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
} // namespace src_m17

// --- Merged from zqwc_lunge_cone.cpp ---
namespace src_m18 {
// Shared melee: PlayerMelee_LungeConeTrace script binding.

namespace
{
struct Weapon
{
    byte pad[0x1a9c];
    float targetAngle;
};
struct Entity
{
    struct Methods
    {
        void* pad[170];
        Entity* (*GetPlayer)(Entity*);
        void* reserved[22];
        Weapon* (*GetWeapon)(Entity*);
    }* methods;
    byte pad[0x2240 - 8];
    byte* settings;
};
extern "C" unsigned g_RangeOffset_142386148;
extern "C" unsigned g_AngleOffset_142335648;
extern "C" float GetLungeRange_140A5AE80(Weapon*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" Entity* TraceCone_1409DAF10(Entity*, float, float, int);
}

// @decomp va=0x1409db3c0 symbol=PlayerMelee_LungeConeTrace_1409DB3C0 status=cleaned name=PlayerMelee_LungeConeTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Entity* PlayerMelee_LungeConeTrace_1409DB3C0(Entity* first, Entity* entity, int callback)
{
    Entity* player = first ? first->methods->GetPlayer(first) : nullptr;
    if (!player)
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
            range = GetLungeRange_140A5AE80(weapon);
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
    return TraceCone_1409DAF10(player, range, angle, callback);
}
} // namespace src_m18

// --- Merged from zqwc_missile_flight.cpp ---
namespace src_m19 {
// Weapons and combat: updates missile flight state and flags during think.

struct Vector { float x, y, z; };
extern "C" float* g_Globals_14D4EC368;
extern "C" Vector g_Zero_167215060;
extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" __declspec(noalias) void GetVelocity_140FC9270(byte*, Vector*, float);
extern "C" __declspec(noalias) void VectorAngles_14042C5D0(const Vector&, Vector&);
extern "C" __declspec(noalias) void SetAngles_140D018F0(byte*, const Vector*);
extern "C" __declspec(noalias) void SetVelocity_140D01D90(byte*, const Vector&);
extern "C" void Update_140D00F10(byte*);
extern "C" bool ShouldFinish_140BCCFC0(byte*);
extern "C" void Finish_140FC8890(byte*, void*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

template<class T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

// @decomp va=0x140fc9be0 symbol=MissileFlightThink_140FC9BE0 status=cleaned name=MissileFlightThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileFlightThink_140FC9BE0(byte* self)
{
    float& expire = Field<float>(self, 0x24ec);
    const float deadline = expire;
    float& last = Field<float>(self, 0x2550);
    float delta = g_Globals_14D4EC368[4] - last;
    last = g_Globals_14D4EC368[4];
    if (deadline != 0.f && g_Globals_14D4EC368[4] > deadline)
    {
        byte* collision = self + 0x328;
        SetFlags_140B72A90(collision, Field<int>(collision, 0x28) & ~4);
        expire = 0.f;
    }
    Vector velocity, angles;
    GetVelocity_140FC9270(self, &velocity, delta);
    VectorAngles_14042C5D0(velocity, angles);
    SetAngles_140D018F0((byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), &angles);
    SetVelocity_140D01D90(self, velocity);
    if (byte(Field<u32>(self, 0x230) >> 12) & 1)
        Update_140D00F10(self);

    const Vector& current = Field<Vector>(self, 0x3dc);
    if ((g_Zero_167215060.x == current.x && g_Zero_167215060.y == current.y &&
         g_Zero_167215060.z == current.z && !Field<void*>(self, 0x23b8) &&
         (!self[0x24f0] || Field<float>(self, 0x2510) > 0.f)) || ShouldFinish_140BCCFC0(self))
        return Finish_140FC8890(self, nullptr);
    SetNextThink_140B5CEC0(self, g_Globals_14D4EC368[4], nullptr);
}
} // namespace src_m19

// --- Merged from zqwc_network_values.cpp ---
namespace src_m20 {
// Shared weapons: networked weapon value and pair setters.

namespace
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

extern "C" EntityList* g_entityList_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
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
}

// @decomp va=0x140fea8a0 symbol=SetWeaponValue_140FEA8A0 status=cleaned name=SetWeaponValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponValue_140FEA8A0(u8* entity, float value)
{
    Set(entity, 0x11f8, value);
    Set(entity, 0x11fc, value);
}

// @decomp va=0x140fbcf40 symbol=SetWeaponPair_140FBCF40 status=cleaned name=SetWeaponPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponPair_140FBCF40(u8* entity, float first, float second)
{
    Set(entity, 0x598c, first);
    Set(entity, 0x5990, second);
}
} // namespace src_m20

// --- Merged from zqwc_recoil_axis.cpp ---
namespace src_m21 {
// Shared weapons: server and client recoil axis calculation helpers.

namespace
{
struct Globals
{
    byte pad[0x28];
    float simtime;
};
extern "C" Globals* g_Client_14171F448;
extern "C" Globals* g_Server_14D4EC368;

template <Globals*& globals, int value, int burst, int alternate, int flag, int count,
          int freeze, int last, int delay, int rate>
static FORCEINLINE float Recoil(byte* self, int axis)
{
    float amount = axis == 0 ? *reinterpret_cast<float*>(self + value)
                             : *reinterpret_cast<float*>(self + value + 4);
    if (amount < FLT_EPSILON)
        return 0.f;
    float now = globals->simtime;
    if ((*reinterpret_cast<int*>(self + burst) > 0 || (!*reinterpret_cast<int*>(self + alternate) && !self[flag])) &&
        *reinterpret_cast<int*>(self + count) > 0)
        now = *reinterpret_cast<float*>(self + freeze);
    float elapsed = now - *reinterpret_cast<float*>(self + last) - *reinterpret_cast<float*>(self + delay);
    if (!(elapsed <= 0.f))
    {
        amount -= elapsed * *reinterpret_cast<float*>(self + rate);
        if (amount <= 0.f)
            return 0.f;
    }
    return amount;
}
}

// @decomp va=0x14101a180 symbol=ServerRecoilAxis_14101A180 status=cleaned name=ServerRecoilAxis subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ServerRecoilAxis_14101A180(byte* self, int axis)
{
    return Recoil<g_Server_14D4EC368, 0x127c, 0x1814, 0x2750, 0x1961, 0x29bc, 0x1200, 0x11f4, 0x1e94, 0x1e98>(self, axis);
}

// @decomp va=0x140a573f0 symbol=ClientRecoilAxis_140A573F0 status=cleaned name=ClientRecoilAxis subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ClientRecoilAxis_140A573F0(byte* self, int axis)
{
    return Recoil<g_Client_14171F448, 0x138c, 0x18a4, 0x27e0, 0x19f1, 0x2a4c, 0x1310, 0x1304, 0x1f24, 0x1f28>(self, axis);
}
} // namespace src_m21

// --- Merged from zqwc_record_table.cpp ---
namespace src_m22 {
// Shared weapons: sorts entries in a combat record table.

namespace
{
struct Vector
{
    float x, y, z;

    FORCEINLINE void operator=(const Vector& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};
struct Record
{
    void* value;
    Vector vector;
    float order;
    FORCEINLINE void operator=(const Record& source)
    {
        value = source.value;
        vector = source.vector;
        order = source.order;
    }
};
struct Table
{
    Record* data;
    byte reserved[0xe0 - sizeof(Record*)];
    s64 size;
};
extern "C" int CompareRecord_1409FA770(const Record*, const Record*);
extern "C" void SortRecords_1411BBEE0(Record*, size_t, size_t, int (*)(const Record*, const Record*));

FORCEINLINE int Compare(const Record& first, const Record& second)
{
    if (second.order < first.order)
        return 1;
    if (second.order > first.order)
        return -1;
    return 0;
}
}

// @decomp va=0x140a1b280 symbol=SortRecordTable_140A1B280 status=cleaned name=SortRecordTable subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SortRecordTable_140A1B280(Table* table)
{
    if (table->data)
    {
        SortRecords_1411BBEE0(table->data, table->size, sizeof(Record), CompareRecord_1409FA770);
        return;
    }

    for (s64 end = table->size - 1; end >= 0; --end)
    {
        for (s64 index = 1; index <= end; ++index)
        {
            if (Compare(table->data[index - 1], table->data[index]) < 0)
            {
                Record& before = table->data[index - 1];
                Record& after = table->data[index];
                Record temporary = before;
                before = after;
                after = temporary;
            }
        }
    }
}
} // namespace src_m22

// --- Merged from zqwc_server_projectile_damage.cpp ---
namespace src_m23 {
namespace ServerProjectileDamage
{
struct Entity
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};
struct Vector {float x,y,z;};
struct Entry {Entity* entity; unsigned serial; byte pad[36];};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" float powf(float,float);
extern "C" float RangeDamage_140C38490(int,Entity*,Entity*,Entity*,float);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle>>16) ? entry.entity : nullptr;
}

static FORCEINLINE float Power(float scale, int count)
{
    return count == 2 ? scale*scale : powf(scale,float(count));
}

static FORCEINLINE float BaseDamage(int type, Entity* target, Entity* info, Entity* mods)
{
    float damage;
    Entity* data = mods ? mods : &info->Field<Entity>(0x1300);
    using Classify = int(*)(Entity*);
    int group = target ? target->Field<Classify*>(0)[0x470/8](target) : 0;
    damage = -1.f;
    if (type == 2)
    {
        if (group == 1)
            damage = float(data->Field<int>(0xf28));
        if (damage < 0.f)
            damage = float(data->Field<int>(0xf24));
    }
    if (group == 1 && damage < 0.f)
        damage = float(data->Field<int>(0xf20));
    if (damage < 0.f)
        damage = float(data->Field<int>(0xf1c));
    return damage;
}

// @decomp va=0x140fac400 symbol=ProjectileDamage_140FAC400 status=cleaned name=ProjectileDamage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ProjectileDamage_140FAC400(Entity* self, Entity* target, const Vector* pos)
{
    if (target && target->Field<bool>(0x4ac))
        if (auto parent = Resolve(target->Field<unsigned>(0x310)))
            target = parent;
    Entity* owner = Resolve(self->Field<unsigned>(0x3a0));
    float x = pos->x - self->Field<float>(0x238c);
    float y = pos->y - self->Field<float>(0x2390);
    float z = pos->z - self->Field<float>(0x2394);
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    Entity* mods = self->Field<bool>(0x2388) ? &self->Field<Entity>(0x1238) : nullptr;
    if (mods && !mods->Field<bool>(0xcd0) && owner == target)
        return 0.f;
    float damage = self->Field<float>(0x2474);
    if (!(damage > 0.f))
    {
        if (auto info = self->Field<Entity*>(0x1228))
        {
            int type = self->Field<int>(0x2490);
            if (self->Field<bool>(0x2400))
                damage = RangeDamage_140C38490(type,target,info,mods,distance);
            else
                damage = BaseDamage(type,target,info,mods);
        }
        else
        {
            using Base = float(*)(Entity*);
            damage = self->Field<Base*>(0)[0x498/8](self);
        }
    }
    float scale = Power(mods ? mods->Field<float>(0x3b4) : 1.f, self->Field<int>(0x2484));
    if (scale != 1.f)
        damage *= scale;
    using Check = bool(*)(Entity*);
    if (self->Field<Check*>(0)[0x3a8/8](self))
    {
        scale = Power(mods ? mods->Field<float>(0xcc0) : 1.f, self->Field<int>(0x24a0));
        if (scale != 1.f)
            damage *= scale;
    }
    return damage;
}
}
} // namespace src_m23
