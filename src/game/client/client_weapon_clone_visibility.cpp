// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "player_view_checks.h"
#include "game/client/local_player_lookup.h"

namespace CloneVisibility
{
struct Player;
using ClientHandles::Entry;
using ClientHandles::g_ClientEntList_141F33F58;
struct Handle
{
    unsigned value;
};

struct Player
{
    struct Table
    {
        void *pad[151];
        bool (*IsPlayer)(Player*);
        void *pad2[18];
        Player *(*GetPlayer)(Player*);
    } *vt;
    byte reserved08[0x2890];
    Handle target;
    byte pad4[0x28c8-0x289c];
    int mode;
    byte pad5[0x2988-0x28cc];
    bool hideTarget;
    byte pad6[0x2c90-0x2989];
    int view;
    byte pad7[0x3a92-0x2c94];
    bool active;

    FORCEINLINE bool Active() { return vt->IsPlayer(this) && active; }
};
struct Weapon
{
    byte pad[0x1300];
    Handle owner;
    FORCEINLINE Player *Owner()
    {
        const u32 handle = owner.value;
        if (handle == ~0u)
            return nullptr;
        Entry& slot = g_ClientEntList_141F33F58[u16(handle)];
        Player *parent = slot.serial == handle >> 16 ? reinterpret_cast<Player*>(slot.entity) : nullptr;
        if (!parent)
            return nullptr;
        Player *player = parent->vt->GetPlayer(parent);
        return player && player->Active() ? player : nullptr;
    }
};
struct Renderable
{
    byte pad[0x1328];
    Weapon *weapon;
};
extern "C"
{
    bool WeaponVisible_140A3AF50(Weapon*);
    unsigned char DrawModel_140618460(Renderable*);
}

static FORCEINLINE Player* LocalPlayer()
{
    return reinterpret_cast<Player*>(ClientHandles::ResolveLocalByIndex(
        ClientHandles::g_LocalPlayer_14172E9CC));
}

static FORCEINLINE bool OwnerCanDraw(Player* player)
{
    byte* render = reinterpret_cast<byte*>(player) + 16;
    if (!RenderableAllowsView_1407D22C0(render))
        return false;
    if (!render[0x720])
    {
        auto* view = reinterpret_cast<Player*>(render - 16);
        if (view && view->Active() && HasCamera_1405F5580(player))
            return true;
        Player *local = LocalPlayer();
        if (local)
        {
            const unsigned handle = local->target.value;
            if (handle != ~0u)
            {
                const unsigned index = u16(handle);
                const unsigned serial = handle >> 16;
                const auto* entries = g_ClientEntList_141F33F58;
                const auto& entry = entries[index];
                if (entry.serial == serial && entry.entity && local->mode > 0)
                {
                    const auto preserved = IndexOps::ThroughCarry<unsigned>(handle);
                    const unsigned selected = preserved != ~0u ? index : 0xffffu;
                    const auto& target = entries[selected];
                    auto* observer = target.serial == serial ? reinterpret_cast<Player*>(target.entity) : nullptr;
                    if (observer == view && local->hideTarget)
                        return false;
                }
            }
        }
        if (HasCamera_1405F5580(player))
            return false;
        return true;
    }
    return true;
}

// @decomp va=0x14062d250 symbol=CloneShouldDraw_14062D250 status=cleaned name=C_CombatWeaponClone::vfunc_4 subsys=client_entities
extern "C" bool CloneShouldDraw_14062D250(Renderable *self)
{
    auto player = self->weapon->Owner();
    if (player)
    {
        if (!OwnerCanDraw(player))
            return false;
        if (player->view == 4)
            return false;
    }
    if (!WeaponVisible_140A3AF50(self->weapon))
        return false;
    return DrawModel_140618460(self) != 0;
}
}
