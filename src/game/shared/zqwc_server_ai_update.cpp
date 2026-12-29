// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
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


