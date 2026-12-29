// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientClip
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
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE byte* ResolveOwner(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int Update_140A5C3C0(Weapon*, byte*);
extern "C" const char* Name_1407DC230(byte*);

// @decomp va=0x140a502b0 symbol=SetClip_140A502B0 status=cleaned name=SetClip subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetClip_140A502B0(Weapon* self, int count, bool check, bool reset)
{
    using Check = bool (*)(byte*);
    using Player = byte* (*)(byte*);
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner || !(*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner) || !owner[0x3a92])
    {
        Error_1408DDB70("Cannot be called on weapon owned by non-local player (%s)", Name_1407DC230(Resolve(self->Field<unsigned>(0x1300))));
        return;
    }
    int size = self->Field<int>(0x1b58);
    if (size <= 0)
    {
        Error_1408DDB70("Weapon doesn't use an ammo clip.");
        return;
    }
    if (count > size)
    {
        Error_1408DDB70("[%d] is greater than the weapon's max clip size [%d].", count, size);
        return;
    }
    if (count < 0)
    {
        Error_1408DDB70("Count [%d] is negative.", count);
        return;
    }
    if (reset && self->Field<float>(0x1ba0) > 0.f)
        self->Field<float>(0x1658) = -2.f;
    if (check && unsigned(count) < self->Field<unsigned>(0x1334) && self->Field<byte>(0x1b84))
        return;
    self->Field<unsigned>(0x1334) = unsigned(count) < unsigned(size) ? unsigned(count) : unsigned(size);
    self->Field<int>(0x13fc) = 0;
    owner = ResolveOwner(self->Field<unsigned>(0x1300));
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    if (player && player[0x3a92])
        self->Field<int>(0x63f8) = Update_140A5C3C0(self, player);
}
}


