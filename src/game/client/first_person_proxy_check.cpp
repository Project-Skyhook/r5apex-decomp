#include "game/client/entity_root_parent.h"

namespace ClientFirstPersonProxy
{
extern "C" int GetTeam_14066D190(u8*);
extern "C" bool BaseCheck_140618460(u8*);

static FORCEINLINE u8* Lookup(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    return g_entList_141f33f58[u16(handle)].serial == (handle >> 16)
        ? g_entList_141f33f58[u16(handle)].ent : nullptr;
}

// @decomp va=0x1409c9ac0 size=294 symbol=CheckFirstPersonProxy_1409C9AC0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CheckFirstPersonProxy_1409C9AC0(u8* self)
{
    if (self[0xa1e])
        return true;
    u8* owner = Lookup(*reinterpret_cast<u32*>(self + 0x42c));
    if (owner)
    {
        using Player = u8* (*)(u8*);
        u8* playerInput = (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner);
        u64 playerBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(playerInput)));
        u8* player = reinterpret_cast<u8*>(playerBits);
        if (GetTeam_14066D190(player) == 1)
            return false;
        u8* first = Lookup(*reinterpret_cast<u32*>(player + 0x2860));
        u8* base = self - 0x10;
        if (first != base &&
            Lookup(*reinterpret_cast<u32*>(player + 0x2898)) != base &&
            (Lookup(*reinterpret_cast<u32*>(player + 0x313c)) != base || player[0x452] != 12))
            return false;
    }
    return BaseCheck_140618460(self);
}
}
