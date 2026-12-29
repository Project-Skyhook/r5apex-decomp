// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientMods
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" float Duration_140A4C820(Weapon*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" void Error_1408DDB70(const char*, ...);
extern "C" bool Parse_1408E71A0(byte*, int, void*, unsigned*);
extern "C" bool Apply_140A58780(Weapon*);
extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" void Refresh_1407E2D90(void*, Weapon*, void*, void*);

static FORCEINLINE unsigned Capacity(int count)
{
    return count > 0 ? count : 0;
}

static FORCEINLINE unsigned Limit(unsigned count, unsigned max)
{
    return count < max ? count : max;
}

// @decomp va=0x140a5b480 symbol=SetMods_140A5B480 status=cleaned name=SetMods subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SetMods_140A5B480(Weapon* self, byte* vm)
{
    if (*reinterpret_cast<int*>(*reinterpret_cast<byte**>(vm + 0x58) + 0x10) != 0x8000040)
    {
        Error_1408DDB70("Argument must be array of mod names.");
        return 0;
    }
    if (!self->Field<byte>(0x7fc))
    {
        Error_1408DDB70("Cannot be called on nonpredicted weapons from client script");
        return 0;
    }
    unsigned bits;
    if (!Parse_1408E71A0(vm, 2, self->Field<void*>(0x16b8), &bits))
    {
        Error_1408DDB70("Error calculating bitfield for mods on weapon '%s'. See console log for details.", &self->Field<char>(0x16c0));
        return 0;
    }
    unsigned mods = bits;
    self->Field<unsigned>(0x168c) = self->Field<unsigned>(0x1684) | mods;
    if (!Apply_140A58780(self))
    {
        Error_1408DDB70("Error setting mods on weapon '%s'. See console log for details.", &self->Field<char>(0x16c0));
        return 0;
    }
    self->Field<unsigned>(0x1688) = mods;
    _ReadWriteBarrier();
    if (!Resolve(self->Field<unsigned>(0x1300)))
    {
        Apply_140A58780(self);
        int amount = self->Field<int>(0x1b60);
        int size = self->Field<int>(0x1b58);
        if (amount < 0)
            amount = size <= 0 ? 0 : size;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(size)) > 0)
        {
            unsigned maximum = size <= 0 ? 0 : size;
            unsigned clip = unsigned(amount) >= maximum ? maximum : amount;
            self->Field<unsigned>(0x1334) = clip < maximum ? clip : (self->Field<int>(0x1b58) <= 0 ? 0 : self->Field<int>(0x1b58));
            if (!AmmoType_140A5A6A0(self))
            {
                unsigned remaining = amount - clip;
                unsigned capacity = Capacity(self->Field<int>(0x1b5c));
                self->Field<unsigned>(0x1338) = Limit(remaining, capacity);
            }
            else
                self->Field<unsigned>(0x1338) = Limit(0, Capacity(self->Field<int>(0x1b5c)));
        }
        else
        {
            if (!AmmoType_140A5A6A0(self))
                self->Field<unsigned>(0x1338) = Limit(amount, Capacity(self->Field<int>(0x1b5c)));
            else
                self->Field<unsigned>(0x1338) = Limit(0, Capacity(self->Field<int>(0x1b5c)));
        }
        int charges = self->Field<int>(0x1b98);
        self->Field<int>(0x133c) = charges < 0 ? -1 : charges;
        Refresh_1407E2D90(nullptr, self, self->Field<void*>(0x16b8), &self->Field<byte>(0x1870));
    }
    return 0;
}
}


