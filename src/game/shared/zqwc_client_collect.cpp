// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>


namespace ClientWeaponCollect
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" u16 g_Ids_142371A50[35];

// @decomp va=0x140a396c0 symbol=CollectWeaponIds_140A396C0 status=cleaned name=CollectWeaponIds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CollectWeaponIds_140A396C0(Weapon* self, u16* out)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner)
        return 0;
    using Get = byte*(*)(byte*);
    byte* player = (*reinterpret_cast<Get**>(owner))[0x550/8](owner);
    if (!player)
        return 0;
    int count = 0;
    for (int i=0; i<35; ++i)
        if (player[0x32b0+i])
            out[count++] = g_Ids_142371A50[i];
    if (self->Field<int>(0x29c0) == 1)
        out[count++] = *reinterpret_cast<volatile u16*>(&g_Ids_142371A50[12]);
    if (player[0x3ebe])
        out[count++] = *reinterpret_cast<u16*>(player + 0x3ebc);
    return count;
}
}

