#include "game/client/entity_handle_lookup.h"
#include "tier0/platform.h"

namespace
{
union PlayerHandle
{
    int value;
    struct { u16 index, serial; };
};

struct Player
{
    byte pad[0x19B8];
    bool registered;
    byte pad1[0x2240 - 0x19B9];
    byte* properties;
};

struct PlayerNetworkable
{
    byte pad[0x2F28];
    int attached;
    byte pad1[0x3A7A - 0x2F2C];
    bool local;
    byte pad2[0x3BDC - 0x3A7B];
    int state;
};

extern "C" PlayerHandle g_LocalPlayer_14172E9CC;
extern "C" unsigned g_PropOffset_142388218;
extern "C" void Deregister_1409A7690(Player*);
extern "C" void ClearEffects_140682650(Player*, bool);
extern "C" void ClearAttachments_140682FC0(Player*, bool);
extern "C" void Rumble_1406713F0(Player*, int, int, int);
extern "C" void RemoveEntity_1406207F0(Player*);
extern "C" void Reset_14089E300(Player*, int, bool);
extern "C" void Detach_1407CD800(Player*, bool);
extern "C" void Remove_1407CDBA0(Player*);
extern "C" void BaseLeave_14061E720(PlayerNetworkable*);

FORCEINLINE Player* Lookup(int handle)
{
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
    return slot.serial == u32(handle) >> 16 ? reinterpret_cast<Player*>(slot.entity) : nullptr;
}

FORCEINLINE Player* Lookup(PlayerHandle handle)
{
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[handle.index];
    return slot.serial == handle.serial ? reinterpret_cast<Player*>(slot.entity) : nullptr;
}
}

// @decomp va=0x14066e170 symbol=Player_Leave status=cleaned name=C_Player::vfunc_21 subsys=client_entities
extern "C" void Player_Leave(PlayerNetworkable* networkable)
{
    [&]() -> void
    {
        auto player = reinterpret_cast<Player*>(reinterpret_cast<byte*>(networkable) - 0x18);
        if (player->registered)
        {
            if (**reinterpret_cast<const char**>(player->properties + g_PropOffset_142388218))
                Deregister_1409A7690(player);
            player->registered = false;
        }
        ClearEffects_140682650(player, true);
        ClearAttachments_140682FC0(player, true);
        if (networkable->local)
        {
            Rumble_1406713F0(player, 0, 0, 0);
        }
        networkable->local = false;

        if (networkable->attached != -1 && Lookup(networkable->attached))
        {
            RemoveEntity_1406207F0(Lookup(networkable->attached));
            networkable->attached = -1;
        }
        Reset_14089E300(player, 0, true);
        Detach_1407CD800(player, true);
        Remove_1407CDBA0(player);
        BaseLeave_14061E720(networkable);
        networkable->state = 4;
        Player* local = g_LocalPlayer_14172E9CC.value != -1 ? Lookup(g_LocalPlayer_14172E9CC) : nullptr;
        if (player == local)
            g_LocalPlayer_14172E9CC.value = -1;
    }();
}
