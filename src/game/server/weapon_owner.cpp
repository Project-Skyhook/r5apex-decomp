#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ServerEntInfo
{
    void* pEntity;
    s32 serial;
    u8 pad[0x24];
};

struct BaseServerEnt
{
    struct Methods
    {
        void* first[0x230 / 8];
        bool (*IsPlayer)(BaseServerEnt*);
        void* middle[(0xa58 - 0x238) / 8];
        void* (*Inventory)(BaseServerEnt*);
    }* vtbl;

    u8 pad[0x11e8];
    u32 m_hOwner;
};

extern "C" ServerEntInfo g_ServerEntList_14241F1A8[];
extern "C" s32 GetWeaponSlot_140B545F0(void* inv, void* wep);
extern "C" void OnActiveWeaponChanged_140E99230(void* owner, s32 slot, void* a, void* b);

static inline BaseServerEnt* SrvLookup(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    auto* p = &g_ServerEntList_14241F1A8[static_cast<u16>(h)];
    return (p->serial == static_cast<s32>(h >> 16)) ? static_cast<BaseServerEnt*>(p->pEntity) : nullptr;
}
}

// @decomp va=0x14101b780 size=164 symbol=NotifyWeaponOwner_14101B780 status=cleaned name=sub_14101b780 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void NotifyWeaponOwner_14101B780(BaseServerEnt* self)
{
    BaseServerEnt* owner = SrvLookup(self->m_hOwner);
    if (!owner)
        return;
    if (!owner->vtbl->IsPlayer(owner))
        return;
    void* inv = owner->vtbl->Inventory(owner);
    u32 slot;
    _addcarry_u32(0, GetWeaponSlot_140B545F0(inv, self), 0, &slot);
    if (slot < 3)
    {
        bool isPlayer = owner->vtbl->IsPlayer(owner);
        OnActiveWeaponChanged_140E99230(isPlayer ? owner : nullptr, slot, self, self);
    }
}