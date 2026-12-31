// @decomp-flags /d2SSAOptimizer-
#include "player_view_checks.h"
#include "game/client/local_player_lookup.h"

namespace
{
struct Player
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        bool (*IsPlayer)(Player*);
    }* methods;
    byte reserved08[0x2890];
    unsigned observer;
    byte reserved289C[0x2c];
    int observerCount;
    byte reserved28CC[0xbc];
    byte suppressObserver;
    byte reserved2989[0x1109];
    byte cameraActive;
};
static_assert(offsetof(Player, observer) == 0x2898, "Observer handle offset");
static_assert(offsetof(Player, cameraActive) == 0x3a92, "Camera active offset");

}

// @decomp va=0x140681120 symbol=AcceptPlayerView_140681120 status=cleaned name=C_Player::vfunc_4 subsys=client_entities
extern "C" DECOMP_NOINLINE bool AcceptPlayerView_140681120(u8* self)
{
    if (!RenderableAllowsView_1407D22C0(self))
        return false;
    if (self[0x720])
        return true;
    auto* player = reinterpret_cast<Player*>(reinterpret_cast<u64>(self) - 0x10);
    if (player && player->methods->IsPlayer(player) && player->cameraActive && HasCamera_1405F5580(player))
        return true;
    const auto& localHandle = ClientHandles::g_LocalPlayer_14172E9CC;
    auto* local = reinterpret_cast<Player*>(ClientHandles::ResolveLocalByIndex(localHandle));
    if (local)
    {
        const unsigned handle = local->observer;
        if (handle != ~0u)
        {
            const unsigned index = u16(handle);
            const unsigned serial = handle >> 16;
            const auto* entries = ClientHandles::g_ClientEntList_141F33F58;
            const auto& entry = entries[index];
            if (entry.serial == serial && entry.entity && local->observerCount > 0)
            {
                const unsigned preserved = IndexOps::ThroughCarry<unsigned>(handle);
                const unsigned selected = preserved != ~0u ? index : 0xffffu;
                const auto& target = entries[selected];
                auto* observer = target.serial == serial ? reinterpret_cast<Player*>(target.entity) : nullptr;
                if (observer == player && local->suppressObserver)
                    return false;
            }
        }
    }

    return !HasCamera_1405F5580(player);
}
