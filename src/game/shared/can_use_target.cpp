#include "game/client/entity_handle_lookup.h"
#include "game/server/entity_handle_cast.h"

namespace
{
extern "C" u32 classOffset_1423880E0;
extern "C" bool ClientBusy_140869210(byte*);
extern "C" bool ServerBusy_140BF45D0(byte*);

FORCEINLINE void* ClientParent(const u32& id)
{
    if (id == ~0u)
        return nullptr;
    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[u16(id)];
    return entry.serial == (id >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE u32 ClassKind(byte* data, u32 offset)
{
    return *reinterpret_cast<const volatile u32*>(data + offset);
}

template<bool server>
FORCEINLINE bool CanUseTarget(byte* player)
{
    if (player[server ? 0x499 : 0x730])
        return false;
    const u32 kind = ClassKind(*reinterpret_cast<byte**>(player + (server ? 0x5f08 : 0x2240)), classOffset_1423880E0);
    if (((kind - 1u) & ~2u) == 0)
        return false;
    if (server ? ServerBusy_140BF45D0(player) : ClientBusy_140869210(player))
        return false;
    if (player[server ? 0xdc0 : 0xa2e])
        return false;
    const u32& parent = *reinterpret_cast<u32*>(player + (server ? 0x310 : 0x118));
    if (server ? ServerHandles::ResolveEntity<byte>(parent) : ClientParent(parent))
        return false;
    int state = *reinterpret_cast<int*>(player + (server ? 0x17fc : 0x1764));
    if (state != 9 && state != 0)
        return false;
    return player[server ? 0x67d0 : 0x2994] != 0;
}
}

// @decomp va=0x140a0d550 size=144 symbol=Client_CanUseTarget_140A0D550 status=cleaned name=CanUseTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Client_CanUseTarget_140A0D550(byte* player)
{
    return CanUseTarget<false>(player);
}

// @decomp va=0x140fd0b20 size=147 symbol=Server_CanUseTarget_140FD0B20 status=cleaned name=CanUseTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Server_CanUseTarget_140FD0B20(byte* player)
{
    return CanUseTarget<true>(player);
}
