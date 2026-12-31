// @decomp-flags /d2SSAOptimizerCFG-
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "game/shared/entity_handle.h"
#include "game/client/local_player_handle.h"
#include "tier0/index_bits.h"

namespace CloneVisibility
{
using ClientHandles::g_ClientEntList_141F33F58;
using ClientHandles::g_LocalPlayer_14172E9CC;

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
    byte pad[0x730-8];
    bool dormant;
    byte pad1[0x9e8-0x731];
    u64 visibility;
    byte pad2[0x178c-0x9f0];
    bool hidden;
    float start, end;
    byte pad3[0x3a92 - 0x1798];
    bool active;

    FORCEINLINE bool Active() { return vt->IsPlayer(this) && active; }
    FORCEINLINE bool InRange();
};
struct Weapon
{
    byte pad[0x1300];
    Handle owner;
    FORCEINLINE Player *Owner()
    {
        const u32 handle = owner.value;
        if (!EntityHandles::IsAssigned(handle))
            return nullptr;
        const auto& slot = g_ClientEntList_141F33F58[u16(handle)];
        Player *parent = slot.serial == handle >> 16 ? reinterpret_cast<Player*>(slot.entity) : nullptr;
        if (!parent)
            return nullptr;
        Player *player = parent->vt->GetPlayer(parent);
        return player && player->Active() ? player : nullptr;
    }
};
struct Clone
{
    byte pad[0x1338];
    Weapon *weapon;
};
struct Globals { byte pad[0x28]; float time; };
struct ConVar { byte pad[0x6c]; int value; };
extern "C"
{
    extern ConVar *g_Visibility_1422E4388;
    extern Globals *gpGlobals_14171F448;
    bool BaseHidden_140618120(void*, int);
    int ViewMode_140672250(Player*, int);
}

static FORCEINLINE Player* LocalPlayer()
{
    const u32 handle = IndexOps::ThroughCarry(g_LocalPlayer_14172E9CC.value);
    if (handle == ~0u)
        return nullptr;
    const u32 index = u16(handle);
    auto& slot = g_ClientEntList_141F33F58[index];
    if (slot.serial == g_LocalPlayer_14172E9CC.fields.serial)
        return reinterpret_cast<Player*>(slot.entity);
    return nullptr;
}

FORCEINLINE bool Player::InRange()
{
    return !dormant && gpGlobals_14171F448->time >= start && end >= gpGlobals_14171F448->time;
}

// @decomp va=0x14062d0b0 symbol=CloneHidden_14062D0B0 status=cleaned name=C_CombatWeaponClone::vfunc_102 subsys=client_entities
extern "C" bool CloneHidden_14062D0B0(Clone* self, int slot)
{
    if (BaseHidden_140618120(self, slot))
        return true;
    auto player = self->weapon->Owner();
    if (!player)
        return false;
    auto local = LocalPlayer();
    if (player->InRange())
    {
        if ((!local || !local->InRange()) && player != local && player->hidden)
            return true;
    }
    else if (local)
    {
        const u64 mask = local->visibility;
        _ReadBarrier();
        if (!(player->visibility & mask))
            goto hidden;
    }
    if (BaseHidden_140618120(player, slot))
        goto hidden;
    if (g_Visibility_1422E4388->value)
        goto visible;
    {
        const int mode = ViewMode_140672250(player, slot);
        if (mode != 1)
            goto visible;
    }

hidden:
    _ReadWriteBarrier();
    return true;
visible:
    return false;
}
}
