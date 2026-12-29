// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Transitions a weapon into an activity state, invoking callbacks and scheduling fallback or animation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>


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



