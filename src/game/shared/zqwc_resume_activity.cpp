// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Resumes a weapon activity state, updating kick, sequence selection, and finish time.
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
extern "C" int g_StageSeed_14172CC5C;
extern "C" void SetState_141007750(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" bool CanStart_14101AB30(byte*);
extern "C" int SelectSequence_14101B080(byte*, int);
extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TrySequence_140FF8F00(byte*, int);
static DECOMP_NOINLINE void SetFinish_140E85E50(byte* self, float value)
{
    SetTime(self, 0x11f8, value);
    float upper = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(Field<float>(self, 0x11fc)), _mm_set_ss(value)));
    SetTime(self, 0x11fc, upper);
}
extern "C" void ApplyWeaponKick_141019B90(byte*, float);

// @decomp va=0x141008b50 symbol=ResumeActivity_141008B50 status=cleaned name=ResumeActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ResumeActivity_141008B50(byte* self)
{
    if (!Resolve(Field<unsigned>((byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), 0x11f0)))
        return false;
    float duration;
    if (self[0x1cce] && Field<float>(self, 0x1544) == 1.f)
    {
        bool value = CanStart_14101AB30(self);
        if (self[0x12a0] != value)
        {
            using Change = void (*)(void*, byte*);
            auto* field = &Field<Change*>(self, 0x1258);
            (*field)[0](field, self + 0x12a0);
            self[0x12a0] = value;
        }
        int base = Field<int>(self, 0x12f4) + 0x225;
        int sequence = SelectSequence_14101B080(self, base);
        if (sequence == base || !TrySequence_140FF8F00(self, sequence))
            TrySequence_140FF8F00(self, base);
        duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
        if (Field<float>(self, 0x154c) == -1.f)
            duration += Field<float>(self, 0x1cb8);
        SetState_141007750(self, 20);
    }
    else
    {
        float end = Field<float>(self, 0x154c);
        duration = end == -1.f ? Field<float>(self, 0x1dd4) : end - Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
        int activity = SelectActivity_14101ABA0(self, 0x224);
        if (activity == 0x224 || !TrySequence_140FF8F00(self, activity))
            TrySequence_140FF8F00(self, 0x224);
        SetState_141007750(self, 19);
    }
    float time = duration + Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    SetFinish_140E85E50(self, time);
    SetTime(self, 0x1230, time);
    ApplyWeaponKick_141019B90(self, 1.f);
    if (Field<void*>(self, 0x1780))
    {
        bool initial = Field<float>(self, 0x154c) == -1.f;
        ScriptArg fresh;
        fresh.flags = 0;
        fresh.tag = 6;
        fresh.value = initial;
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_StageSeed_14172CC5C, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        ScriptArg args[2];
        void* handle = ScriptHandle_140B5EB70(self);
        args[0].flags = 0;
        args[0].tag = 35;
        args[0].object = handle;
        args[1] = fresh;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, Field<void*>(self, 0x1780), args, 2, nullptr, nullptr);
    }
    for (int count = 1; count > 0; --count)
        SetTime(self, 0x154c, time);
    return true;
}



