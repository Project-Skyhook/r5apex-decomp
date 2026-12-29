// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqwc_reset_activity.cpp ---
namespace src_m0 {
// Resets a weapon activity state and selects an idle or alternate sequence when eligible.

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
struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);
extern "C" bool TryActivity_14101B220(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" int FindSequence_140CC53A0(byte*, int);
extern "C" bool Alternate_140BF6880(byte*);
extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TrySequence_140FF8F00(byte*, int);

template <typename T>
static FORCEINLINE void Clear(byte* self, int offset)
{
    T& value = Field<T>(self, offset);
    if (value)
    {
        using Change = void (*)(void*, void*);
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, &value);
        value = 0;
    }
}

// @decomp va=0x1410078b0 symbol=ResetActivity_1410078B0 status=cleaned name=ResetActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetActivity_1410078B0(byte* self)
{
    byte* owner;
    using CanAct = bool (*)(byte*);
    if (!self[0x1dbc] && (owner = Resolve(Field<unsigned>(self, 0x11f0))) &&
        Field<CanAct*>(owner, 0)[0x2e8 / 8](owner) && owner[0x6d24] &&
        (!self[0x1967] || Field<int>(self, 0x1234) != 9) && FindSequence_140CC53A0(self, 0x1de) != -1)
    {
        SetState_141007750(self, 8);
        bool changed = Alternate_140BF6880(owner) ? Field<int>(self, 0x121c) != 0x250 : Field<int>(self, 0x121c) != 0x1de;
        if (changed)
        {
            TryActivity_14101B220(self, 0x1de);
            SetTime(self, 0x1230, Field<float>(g_WeaponGlobals_14D4EC368, 0x28));
        }
        return;
    }
    if (Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x1230))
    {
        int state = Field<int>(self, 0x1234);
        if (state)
        {
            if (state == 13)
            {
                Clear<byte>(self, 0x1296);
                Clear<int>(self, 0x12f0);
            }
            SetState_141007750(self, 0);
        }
        if (self[0x159c] || Field<int>(self, 0x121c) == 0x22d)
        {
            int index = Field<int>(self, 0x2454);
            int base = unsigned(index) - 1 <= 2 && self[0x2952 + index] ? index + 0x1d4 : 0x1d4;
            int activity = SelectActivity_14101ABA0(self, base);
            if (activity == 0x1d4 || !TrySequence_140FF8F00(self, activity))
                TrySequence_140FF8F00(self, 0x1d4);
        }
    }
}
} // namespace src_m0

// --- Merged from zqwc_resume_activity.cpp ---
namespace src_m1 {
// Resumes a weapon activity state, updating kick, sequence selection, and finish time.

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
} // namespace src_m1

// --- Merged from zqwc_select_activity.cpp ---
namespace src_m2 {
// Validates weapon state/timing guards and transitions to the requested primary or alternate activity.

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

template<class T>
static FORCEINLINE void SetValue(byte* self, size_t offset, T value, byte*& globals)
{
    if (Field<T>(self, offset) != value)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, 0x200);
            globals = g_WeaponGlobals_14D4EC368;
        }
        _ReadWriteBarrier();
        Field<T>(self, offset) = value;
    }
}
struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);
extern "C" bool TryActivity_14101B220(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void Prepare_14101C2A0(byte*);
extern "C" void OnStage_14100EF90(byte*);
extern "C" void Stop_14100B790(byte*);
extern "C" void Cancel_141006870(byte*, bool);
extern "C" void Notify_141001750(byte*);
extern "C" void Clear_14101C950(byte*);

// @decomp va=0x141008170 symbol=SelectActivity_141008170 status=cleaned name=SelectActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SelectActivity_141008170(byte* self, bool alternate)
{
    if (!Resolve(Field<unsigned>(self, 0x11f0)))
        return false;
    int state = Field<int>(self, 0x1234);
    if (state == 11)
        return false;
    byte* globals;
    if (state == 2 ||
        ((globals = g_WeaponGlobals_14D4EC368), state == 4 && Field<float>(self, 0x1d9c) > Field<float>(self, 0x11f8) - Field<float>(globals, 0x28)) || self[0x29c0])
        return true;
    struct Guard
    {
        byte& flag;
        Guard(byte& b) : flag(b) { flag = 1; }
        ~Guard() { flag = 0; }
    } guard(self[0x29c0]);

    using Change = void (*)(void*, byte*);
    if (self[0x129a] != alternate)
    {
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + 0x129a);
        globals = g_WeaponGlobals_14D4EC368;
        self[0x129a] = alternate;
    }
    SetValue<byte>(self, 0x1240, 0, globals);
    self[0x29e4] = 0;
    SetValue(self, 0x123c, 0, globals);
    if (Field<float>(self, 0x154c) == -1.f && (!self[0x1cce] || Field<float>(self, 0x1544) != 1.f))
        SetValue(self, 0x154c, Field<float>(self, 0x1dd4) + Field<float>(globals, 0x28), globals);

    Prepare_14101C2A0(self);
    OnStage_14100EF90(self);
    Stop_14100B790(self);
    Cancel_141006870(self, true);
    if (self[0x123a])
    {
        Changed(self);
        self[0x123a] = 0;
    }
    Field<void*>(self, 0x38) = nullptr;
    float duration = 0.f;
    if (Field<int>(self, 0x1234) != 12 || !(self[0x1254] & 2))
    {
        byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
        using CanAct = bool (*)(byte*);
        if ((owner && Field<CanAct*>(owner, 0)[0x2e8 / 8](owner) && owner[0x6d24] &&
             TryActivity_14101B220(self, 0x1c6)) || TryActivity_14101B220(self, 0x1c5))
            duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
    }
    globals = g_WeaponGlobals_14D4EC368;
    float time = duration + Field<float>(globals, 0x28);
    SetValue(self, 0x11f8, time, globals);
    SetValue(self, 0x1230, time, globals);
    SetState_141007750(self, 2);
    Notify_141001750(self);
    if (Field<int>(self, 0x1244) != -1)
        Clear_14101C950(self);
    if (self[0x1298])
    {
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + 0x1298);
        self[0x1298] = 0;
    }

    return true;
}
} // namespace src_m2

// --- Merged from zqwc_server_ai_fire.cpp ---
namespace src_m3 {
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
struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);

static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" bool g_TimeOverride_169582EEC;
extern "C" float g_Override_169582EE8;
extern "C" float g_WeaponTime_14D4ED1E8;
extern "C" void Charge_14100B460(byte*);
extern "C" float Interval_1410106B0(byte*);
extern "C" bool CanSpend_140B58FA0(byte*, int);
extern "C" void Spend_140B58F10(byte*, int);
extern "C" void Burst_141010E30(byte*, int);
extern "C" void Dispatch_141020060(byte*, int, byte*, byte*, byte*);
extern "C" void FireRound_141015250(byte*, byte*, byte*, float, float, int, bool);

// @decomp va=0x14101fdc0 symbol=AIFire_14101FDC0 status=cleaned name=AIFire subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AIFire_14101FDC0(byte* self, byte* origin, byte* direction, byte* context)
{
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    if (Field<int>(self, 0x1ac8) > 0 && Field<unsigned>(self, 0x1224) <= 0)
        return;
    if (Field<float>(self, 0x1d58) > 0.f)
    {
        Charge_14100B460(self);
        return;
    }
    float interval = Interval_1410106B0(self);
    if (Field<int>(self, 0x1580) > 0)
    {
        if (!CanSpend_140B58FA0(owner, Field<int>(self, 0x1580)))
            return;
        Spend_140B58F10(owner, Field<int>(self, 0x1580));
    }
    int mode = 0;
    int count = Field<int>(self, 0x155c);
    if (count)
    {
        int index = Field<int>(self, 0x1560);
        mode = !index ? 1 : (index >= count - 1 ? 3 : 2);
    }
    Burst_141010E30(self, mode);
    byte* weapon = Field<byte*>(self, 0x15a8);
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !Field<byte>(self, 0x1961))) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    SetTime(self, 0x11f4, time);
    float now;
    if (g_TimeOverride_169582EEC)
        now = g_Override_169582EE8;
    else if ((now = g_WeaponTime_14D4ED1E8) == 0.f)
        now = Field<float>(g_WeaponGlobals_14D4EC368, 0x10);
    Field<float>(self, 0x296c) = now;
    if (now - Field<float>(self, 0x2970) > _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.03f), _mm_set_ss(interval))))
        Field<float>(self, 0x296c) = now + 0.03f;
    Field<float>(self, 0x2970) = now + interval;
    SetState_141007750(self, 9);
    if (Field<byte*>(self, 0x16a8))
        Dispatch_141020060(self, 6, origin, direction, context);
    else if (Field<byte*>(self, 0x1698))
        Dispatch_141020060(self, 4, origin, direction, context);
    else if (Field<int>(weapon, 0x290) == 2)
        FireRound_141015250(self, origin, direction, 1.f, Field<float>(self, 0x1abc), Field<int>(self, 0x19a8), !self[0x1fa4]);
}
} // namespace src_m3

// --- Merged from zqwc_server_ai_update.cpp ---
namespace src_m4 {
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


extern "C" byte g_Random_14241D000[];
extern "C" void Delay_141020A80(byte*, float*, float*, byte*);
extern "C" bool Blocked_141030950(byte*);
extern "C" bool CanDefend_14102FD10(byte*, bool);
extern "C" void AIDefense_14102FED0(byte*, byte*);
extern "C" void Aim_141030160(byte*, bool);
extern "C" bool Ready_140E9C4B0(byte*, byte*);
extern "C" void Reload_14101F8B0(byte*);
extern "C" void Consume_140B53910(byte*, int, byte*);
extern "C" void Reset_14100E950(byte*);
extern "C" void Update_140EF3130(byte*);

using Check = bool(*)(byte*, bool);
using Get = byte*(*)(byte*);
using Valid = bool(*)(byte*);

static FORCEINLINE bool Busy(byte* self)
{
    if (self[0x499] || Field<Check*>(self, 0)[0x6d0/8](self, true))
        return true;
    if (self[0x499])
        return false;
    float now = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    return now >= Field<float>(self, 0x15b4) && now <= Field<float>(self, 0x15b8);
}

static FORCEINLINE void Process(byte* self)
{
    if (!Blocked_141030950(self))
    {
        int mode = Field<int>(self, 0x6ab0);
        switch (mode)
        {
        case 1:
            Aim_141030160(self, false);
            break;
        case 2:
            Aim_141030160(self, true);
            break;
        case 3:
        case 4:
            if (Field<float>(self, 0x6a98) > Field<float>(self, 0x6a9c) && CanDefend_14102FD10(self, false))
            {
                int* state = Field<int*>(self, 0x5980);
                if (!state || (*state != 0x52 && *state != 0x54))
                    AIDefense_14102FED0(self, nullptr);
            }
            break;
        }
    }
    byte* weapon = Resolve(Field<unsigned>(self, 0x6ab8));
    if (weapon && Ready_140E9C4B0(self, weapon))
    {
        if (Field<float>(weapon, 0x1ca4) == 0.f)
            Reload_14101F8B0(weapon);
        else
        {
            Consume_140B53910(self, Field<int>(weapon, 0x2754), weapon);
            Reset_14100E950(weapon);
        }
        float low, high;
        Delay_141020A80(weapon, &low, &high, self);
        float delay = Field<float(**)(byte*, float, float)>(g_Random_14241D000, 0)[2](g_Random_14241D000, low, high);
        SetTime(weapon, 0x11f8, delay + Field<float>(g_WeaponGlobals_14D4EC368, 0x10));
    }
}

// @decomp va=0x14102daf0 symbol=AIUpdate_14102DAF0 status=cleaned name=AIUpdate subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AIUpdate_14102DAF0(byte* self)
{
    struct Decay { int count; float next; };
    Decay& decay = Field<Decay>(self, 0x6ad8);
    while (decay.count > 0 && !(decay.next > Field<float>(g_WeaponGlobals_14D4EC368, 0x10)))
    {
        --decay.count;
        decay.next += 10.f;
    }
    if (!Busy(self))
        Process(self);
    byte* target = Field<Get*>(self, 0)[0x3f8/8](self);
    if (target && Field<Valid*>(target, 0)[0x2e8/8](target) &&
        (Field<Check*>(target, 0)[0x6d0/8](target, true) || !(Field<u64>(target, 0xae8) & Field<u64>(self, 0xae8))))
    {
        Field<int>(self, 0x5a38) &= ~0x100;
        _ReadWriteBarrier();
        Field<int>(self, 0x5a38) |= 0x200;
    }
    Update_140EF3130(self);
    byte* state = Field<Get*>(self, 0)[0x480/8](self);
    if (state && state[0xb22])
    {
        self[0x5a96] = 1;
        state[0xb22] = 0;
        Field<int>(self, 0x5a38) |= 0x40;
        _ReadWriteBarrier();
        Field<int>(self, 0x5a38) |= 0x80;
    }
}
} // namespace src_m4

// --- Merged from zqwc_server_ai_weapon.cpp ---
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

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE byte* Lookup(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE byte* ValidSlot(unsigned handle)
{
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE byte* Defense(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE byte* DefenseSlot(unsigned handle)
{
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void Equip_140EC0C20(byte*, byte*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" byte g_Random_14241D000[];
extern "C" byte* Factory_140E36520();
extern "C" short g_EntityIndex_141725748;
extern "C" void Spawn_140D37B30(int, byte*);
extern "C" void Init_140F9E860(byte*);
extern "C" void Reset_140F9EAD0(byte*);

// @decomp va=0x141030ca0 symbol=AIWeapon_141030CA0 status=cleaned name=AIWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AIWeapon_141030CA0(byte* self, byte* weapon)
{
    Equip_140EC0C20(self, weapon);
    byte* data = Field<byte*>(weapon, 0x15a8);
    switch (Field<int>(data, 0x264))
    {
    case 7:
        if (Lookup(Field<unsigned>(self, 0x6ab8)))
            Warning_1408DDB70("AI has more than 1 tactical ability: %s, %s",
                ValidSlot(Field<unsigned>(self, 0x6ab8)) + 0x15b0, weapon + 0x15b0);
        else
            Field<unsigned>(self, 0x6ab8) = Field<unsigned>(weapon, 8);
        break;
    case 6:
        if (Defense(Field<unsigned>(self, 0x6ab4)))
            Warning_1408DDB70("AI has more than 1 defense weapon: %s, %s",
                DefenseSlot(Field<unsigned>(self, 0x6ab4)) + 0x15b0, weapon + 0x15b0);
        else
        {
            Field<int>(self, 0x6ab0) = Field<int>(data, 0x32c);
            Field<unsigned>(self, 0x6ab4) = Field<unsigned>(weapon, 8);
            Field<float>(self, 0x6a9c) = Field<float(**)(byte*, float, float)>(g_Random_14241D000, 0)[2](
                g_Random_14241D000, Field<float>(weapon, 0x22c0), Field<float>(weapon, 0x22c4));
        }
        break;
    case 5:
        if (Lookup(Field<unsigned>(self, 0x6abc)))
            Warning_1408DDB70("AI has more than 1 titancore weapon: %s, %s",
                ValidSlot(Field<unsigned>(self, 0x6abc)) + 0x15b0, weapon + 0x15b0);
        else
            Field<unsigned>(self, 0x6abc) = Field<unsigned>(weapon, 8);
        break;
    case 4:
        if (Field<int>(data, 0x330) == 6)
        {
            byte* factory = Factory_140E36520();
            byte* record = Field<byte*(**)(byte*, const char*)>(factory, 0)[1](factory, "grapple_hook");
            g_EntityIndex_141725748 = -1;
            byte* hook;
            if (!record)
                hook = nullptr;
            else
            {
                hook = Field<byte*>(record, 8);
                Spawn_140D37B30(-1, hook);
            }
            Field<void(**)(byte*, byte*)>(hook, 0)[0x98/8](hook, self);
            Init_140F9E860(hook);
            Reset_140F9EAD0(hook);
            if (Lookup(Field<unsigned>(self, 0x6ae0)))
                Warning_1408DDB70("AI has more than 1 grapple weapon");
            _ReadWriteBarrier();
            if (Resolve(Field<unsigned>((byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), 0x6ae0)) != hook)
            {
                Changed(self);
                Field<unsigned>(self, 0x6ae0) = Field<unsigned>(hook, 8);
            }
        }
        break;
    }
}
} // namespace src_m5

// --- Merged from zqwc_server_ammo_regen.cpp ---
namespace src_m6 {
namespace ServerAmmoRegen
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
    byte pad[0x1678];
    void* callbacks[39];
};

extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172CC74;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
extern "C" byte* g_ServerGlobals_14D4EC368;

extern "C" int g_CallbackSeeds_14172CC8C;
extern "C" bool CanRegen_14101CE40(Weapon*);
extern "C" float Delay_14101BE50(Weapon*);
extern "C" bool Audible_14101CDD0(Weapon*, byte*);
extern "C" void Emit_1410101C0(Weapon*, const char*);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE void Callback(Weapon* self, int index, int& seedKey, ScriptArg& arg)
{
    if (self->callbacks[index])
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = MakeSeed_140C40FC0(g_Seed_141725118, seedKey, 0);
            g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
        }
        void* handle = ScriptHandle_140B5EB70(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, self->callbacks[index], &arg, 1, nullptr, nullptr);
    }
}

static FORCEINLINE unsigned Capacity(Weapon* self)
{
    int count = self->Field<int>(0x1ac8);
    return count <= 0 ? 0 : count;
}

extern "C" void SetAmmo_14101CBF0(Weapon*, int);
static FORCEINLINE void SetTime(Weapon* self, float time)
{
    if (self->Field<float>(0x1548) != time)
    {
        short id = self->Field<short>(0x58);
        if (id != -1)
            _InterlockedOr16(*reinterpret_cast<short**>(g_ServerGlobals_14D4EC368 + 0x78) + 32 + id, 512);
        self->Field<float>(0x1548) = time;
    }
}

// @decomp va=0x14101cfc0 symbol=AmmoRegen_14101CFC0 status=cleaned name=AmmoRegen subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int AmmoRegen_14101CFC0(Weapon* self)
{
    if (!CanRegen_14101CE40(self))
        return -1;
    float now = *reinterpret_cast<float*>(g_ServerGlobals_14D4EC368 + 0x28);
    int mode = self->Field<int>(0x1814);
    if ((mode > 0 || (!self->Field<int>(0x2750) && !self->Field<byte>(0x1961))) && self->Field<int>(0x29bc) > 0)
        now = self->Field<float>(0x1200);
    float delay;
    if (!mode)
        delay = self->Field<float>(0x180c);
    else
    {
        float frequency = Delay_14101BE50(self);
        delay = (frequency == 0.f ? 0.f : 1.f/frequency) + self->Field<float>(0x180c);
    }
    int ammo = self->Field<int>(0x1224);
    bool draining = self->Field<byte>(0x1af7) && delay + self->Field<float>(0x11f4) > now;
    int target = draining ? 0 : Capacity(self);
    float rate = self->Field<float>(0x1b10);
    if (draining && delay > 0.f)
        rate = float(Capacity(self)) / delay;

    ScriptArg arg, result;
    if (self->Field<float>(0x1548) <= 0.f)
    {
        float start = now - *reinterpret_cast<float*>(g_ServerGlobals_14D4EC368 + 0x30);
        SetTime(self,start);
        Callback(self, 34, g_CallbackSeeds_14172CC74, arg);
    }
    int direction = ammo < target ? 1 : -1;
    float update = (now - self->Field<float>(0x1548)) * rate;
    if (!(update < 1.f))
    {
        int ticks = int(update);
        int next = ammo + ticks * direction;
        now -= (update - float(ticks)) / rate;
        next = next < 0 ? 0 : next;
        next = (next * direction < target * direction ? next * direction : target * direction) * direction;
        if (next < 0)
            return 0;
        SetTime(self,now);
        SetAmmo_14101CBF0(self,next);
        if (unsigned(next) >= unsigned(target))
            Callback(self, 35, g_CallbackSeeds_14172CC8C, result);
        byte* owner = Resolve(self->Field<unsigned>(0x11f0));
        using IsPlayer = bool (*)(byte*);
        if (owner && (*reinterpret_cast<IsPlayer**>(owner))[0x2e8 / 8](owner) && Audible_14101CDD0(self, owner))
        {
            const char* sound = self->Field<const char*>(0x1b40);
            if ((*sound && next >= self->Field<int>(0x1b2c)) ||
                (*(sound = self->Field<const char*>(0x1b38)) && next >= self->Field<int>(0x1b28)) ||
                (*(sound = self->Field<const char*>(0x1b30)) && next >= self->Field<int>(0x1b24)))
                Emit_1410101C0(self, sound);
        }
    }
    return 0;
}
}
} // namespace src_m6

// --- Merged from zqwc_server_ammo_tracker.cpp ---
namespace src_m7 {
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
extern "C" int g_StatusCount_14D4EB698;
extern "C" const char* g_StatusNames_169514B30[];
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" int FindStatus_140C32920(const char*);
extern "C" void ReadStatus_140C34970(byte*, int, float*, float*, bool);

static FORCEINLINE byte* Owner(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE bool Active(byte* entity, int index)
{
    float start = 0.f, amount = 0.f;
    ReadStatus_140C34970(entity, index, &start, &amount, false);
    return amount > 0.f;
}

static FORCEINLINE bool TeamActive(byte* self, byte* entity)
{
    byte* owner = Owner(Field<unsigned>(self, 0x11f0));
    if (!owner)
        return false;
    const char* tracker;
    unsigned team = Field<unsigned>(owner, 0x594);
    if (team == 2)
        tracker = "smart_ammo_tracker_imc";
    else if (team == 3)
        tracker = "smart_ammo_tracker_militia";
    else if (team <= 1)
        tracker = "smart_ammo_tracker_neutral";
    else
        return false;
    int index = FindStatus_140C32920(tracker);
    if (index < 0)
        return false;
    if (Active(entity, index))
        return true;
    return false;
}

// @decomp va=0x140fbb040 symbol=AmmoTracker_140FBB040 status=cleaned name=AmmoTracker subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool AmmoTracker_140FBB040(byte* self, byte* entity)
{
    using Get = byte* (*)(byte*);
    if (byte* parent = Field<Get*>(entity, 0)[0x480/8](entity))
        entity = parent;
    int count = Field<int>(self, 0x1450);
    int i;
    for (i = 0; i < count; ++i)
        if (Resolve(reinterpret_cast<unsigned*>(self + 0x1454)[i]) == entity)
        {
            if ((reinterpret_cast<float*>(self + 0x1494))[i] >= Field<float>(g_WeaponGlobals_14D4EC368, 0x10))
                return true;
            break;
        }
    if (Field<bool>(self, 0x23e4))
    {
        int total = g_StatusCount_14D4EB698;
        int index;
        if (total > 0)
        {
            const char** it = g_StatusNames_169514B30;
            for (index = 0; index < total; ++index, ++it)
            {
                const char* name = *it;
                if (!Compare_1411C3A50(name ? name : "", "smart_ammo_tracker_all"))
                    goto found;
            }
        }
        index = -1;
    found:
        if (Active(entity, index) || TeamActive(self, entity))
            return true;
    }
    return false;
}
} // namespace src_m7
