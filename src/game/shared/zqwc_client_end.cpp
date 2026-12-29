// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Ends an active client weapon state, invoking its callback and playing the transition activity.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponEnd
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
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
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[28];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172406C;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" byte* g_Option_142345E28;
extern "C" bool EndDefault_140A43B60(Weapon*, bool);
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" void Mark_140A360C0(Weapon*, bool);
extern "C" bool Play_140A58440(Weapon*, int);
extern "C" float Duration_140A4C820(Weapon*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}

static FORCEINLINE bool Enabled()
{
    return *reinterpret_cast<int*>(g_Option_142345E28 + 0x6c) != 0;
}

static FORCEINLINE Weapon* ActivityTarget(Weapon* self)
{
    return reinterpret_cast<Weapon*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))));
}

// @decomp va=0x140a44520 symbol=ClientEnd_140A44520 status=cleaned name=ClientEnd subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientEnd_140A44520(Weapon* self, bool early, bool alternate)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner)
        return false;
    if (!self->Field<byte>(0x13ab) || self->Field<byte>(0x13ac))
        return EndDefault_140A43B60(self, false);
    self->Field<byte>(0x1350) = 0;
    SetState_140A43910(self, 3);
    if (self->callbacks[19])
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_14172406C, 0);
            table[0](random, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[19], &arg, 1, nullptr, nullptr);
    }
    self->Field<byte>(0x1640) = 1;
    Mark_140A360C0(self, true);
    bool played = false;
    float duration = 0.f;
    if (alternate && Play_140A58440(self, 457))
    {
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
        float& next = *reinterpret_cast<float*>(owner + 0x168c);
        next = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), _mm_set_ss(duration + Time())));
        played = true;
    }
    else
    {
        Weapon* target;
        if (early)
        {
            if (!Enabled())
                goto fallback;
            if (Play_140A58440(self, 456))
                goto success;
            if (!Enabled())
            {
                target = ActivityTarget(self);
                goto play;
            }
        }
        target = ActivityTarget(self);
        if (self->Field<int>(0x1328) == 541)
            goto play;
        if (!Play_140A58440(target, 455))
            goto fallback;
success:
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
        played = true;
        goto done;
fallback:
        target = ActivityTarget(self);
play:
        Play_140A58440(target, 468);
    }
done:
    float end = duration + Time();
    self->Field<float>(0x1340) = end;
    float limit = self->Field<float>(0xb80);
    if (limit != 0.f)
        end = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(end), _mm_set_ss(limit)));
    if (!early || !self->Field<byte>(0x19f7))
        self->Field<float>(0x1308) = end;
    return played;
}
}


