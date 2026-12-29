// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>


namespace ServerWeaponCollect
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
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


extern "C" u16 g_Ids_142371A50[35];

// @decomp va=0x140ffcf80 symbol=CollectWeaponIds_140FFCF80 status=cleaned name=CollectWeaponIds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CollectWeaponIds_140FFCF80(Weapon* self, u16* out)
{
    byte* player = Resolve(self->Field<unsigned>(0x11f0));
    using IsPlayer = bool(*)(byte*);
    if (!player || !(*reinterpret_cast<IsPlayer**>(player))[0x2e8/8](player))
        return 0;
    int count = 0;
    for (int i=0; i<35; ++i)
        if (player[0x636c+i])
            out[count++] = g_Ids_142371A50[i];
    if (self->Field<int>(0x2930) == 1)
        out[count++] = *reinterpret_cast<volatile u16*>(&g_Ids_142371A50[12]);
    if (player[0x74a6])
        out[count++] = *reinterpret_cast<u16*>(player + 0x74a4);
    return count;
}
}



