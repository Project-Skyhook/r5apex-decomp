// @decomp-ltcg
#include "game/client/entity_handle_lookup.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"

namespace
{
using ClientHandles::Entry;
using ClientHandles::g_ClientEntList_141F33F58;

struct Player
{
    void** vtbl;
    u8 pad_0008[0x3a8a];
    u8 m_b3a92;
};

struct Weapon
{
    u8 pad_0000[0x1300];
    u32 m_hOwner;
    u8 pad_1304[0x130];
    s32 slot;
    u8 pad_1438[0x280];
    const byte* weaponData;
    u8 pad_16c0[0x1146];
    u16 flags;
};

static_assert(offsetof(Weapon, flags) == 0x2806, "Weapon flags offset");
static_assert(offsetof(Weapon, weaponData) == 0x16b8, "Weapon data offset");
extern "C" bool Ent674_IsReady_140674A50(void*);
extern "C" void* CPlayer_GetViewModelByName_140678300(void*, const char*);

static FORCEINLINE void* ClientLookupEntity(u32 handle)
{
    if (handle == 0xFFFFFFFF)
        return nullptr;
    const Entry* p = &g_ClientEntList_141F33F58[static_cast<u16>(handle)];
    if (p->serial != (handle >> 16))
        return nullptr;
    return PointerOps::ThroughCarry(p->entity);
}

}

// @decomp va=0x140a358c0 size=270 symbol=Weapon_GetViewModel_140a358c0 status=cleaned name=C_WeaponX::GetViewModel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Weapon_GetViewModel_140a358c0(Weapon* self)
{
    void* owner = ClientLookupEntity(self->m_hOwner);
    if (owner)
    {
        Player* player = static_cast<Player*>(
            reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner));
        if (player && reinterpret_cast<bool(*)(void*)>(player->vtbl[0x4b8 / 8])(player) &&
            player->m_b3a92 && !Ent674_IsReady_140674A50(player))
        {
            if (void* view = CPlayer_GetViewModelByName_140678300(player, reinterpret_cast<const char*>(self)))
                return view;
        }
    }
    if ((self->slot >= 0 && self->weaponData[static_cast<size_t>(self->slot) * 256 + 0x581d8]) || self->flags)
        return self;
    const u32 h = self->m_hOwner;
    const u32 copiedSlot = IndexOps::ThroughCarry(h);
    if (copiedSlot != 0xFFFFFFFF)
    {
        const u32 idx = h == ~0u ? 65535 : int(h & 65535);
        const Entry* p = &g_ClientEntList_141F33F58[idx];
        if (p->serial == (h >> 16))
            return p->entity;
    }
    return nullptr;
}
