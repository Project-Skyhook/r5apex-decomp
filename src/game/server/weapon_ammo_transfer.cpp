#include "tier0/index_bits.h"
#include "game/server/entity_list_iteration.h"
#include "game/server/weapon_clip_network.h"

namespace
{
struct Weapon
{
    byte pad[0x58];
    u16 index;
    byte reserved[0x1224 - 0x5a];
    unsigned clip, stockpile;
    byte reserved2[0x1590 - 0x122c];
    int weaponId;
    byte gap[0x1ac8 - 0x1594];
    int initialClip, initialStockpile;
};

using ServerEntityIteration::g_EntList_14241F1A8;

struct Character
{
    byte reserved[0x2c];
    static constexpr int OffhandCount = 6;
    unsigned offhands[OffhandCount];

    FORCEINLINE bool IsValidOffhand(int slot) const
    {
        return unsigned(slot) < OffhandCount;
    }
};

static FORCEINLINE unsigned Min(unsigned a, unsigned b)
{
    return a < b ? a : b;
}

static FORCEINLINE void Set(Weapon* w, unsigned& field, unsigned amount)
{
    if (field != amount)
    {
        NetworkScript::MarkNetworkChange(reinterpret_cast<const u8*>(&w->index));
        field = amount;
    }
}
}

// @decomp va=0x140cd9e80 size=425 symbol=TransferAmmo_140CD9E80 status=cleaned name=TransferAmmo subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TransferAmmo_140CD9E80(Weapon* self, Character* player)
{
    for (int i = 0; i < Character::OffhandCount; ++i)
    {
        if (!player->IsValidOffhand(i))
            continue;
        unsigned h = player->offhands[i];
        if (h == ~0u)
            continue;
        auto* entry = &g_EntList_14241F1A8[u16(h)];
        if (entry->serial != h >> 16)
            continue;
        auto* other = reinterpret_cast<Weapon*>(entry->m_pEntity);
        if (!other || other->weaponId != self->weaponId)
            continue;
        unsigned clip = self->clip;
        unsigned stock = self->stockpile;
        unsigned limit = other->initialClip <= 0 ? 0 : other->initialClip;
        unsigned room = other->clip > limit ? 0 : limit - other->clip;
        unsigned reserveUsed = Min(stock, room);
        unsigned clipUsed = Min(clip, room - reserveUsed);
        Set(other, other->clip, Min(stock + other->clip + clip, limit));
        Set(self, self->stockpile, Min(reserveUsed, self->initialStockpile <= 0 ? 0 : self->initialStockpile));
        unsigned left = clip - clipUsed;
        Set(self, self->clip, Min(left, self->initialClip > 0 ? self->initialClip : 0));
        return reserveUsed || IndexOps::ThroughCarry(clipUsed);
    }
    return false;
}
