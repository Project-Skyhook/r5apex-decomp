#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct BaseServerEnt
{
    void** vtbl;
    u8 pad[0x11f0 - 8];
    u32 m_hOwner;
    u8 reserved[0x1688 - 0x11f4];
    u8 m_weaponInventory[0x6390 - 0x1688];
    u32 m_slots[3];
};

struct ServerEntInfo
{
    void* pEntity;
    int32_t serial;
    u8 pad[0x24];
};
}

extern "C" ServerEntInfo g_ServerEntList_14241F1A8[];
extern "C" int32_t GetWeaponSlot_140B545F0(void* inventory, void* weapon);
extern "C" void Sub_140B69CC0(void* ent, int32_t a, int32_t b);
extern "C" void Sub_140B6A2D0(void* ent);

static inline BaseServerEnt* ServerLookupEntity(uint32_t handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(handle)];
    if (p->serial != static_cast<int32_t>(handle >> 16))
        return nullptr;
    return static_cast<BaseServerEnt*>(p->pEntity);
}

// @decomp va=0x140ffcc80 size=188 symbol=DropWeaponSlot_140FFCC80 status=cleaned name=sub_140ffcc80 subsys=weapons_and_combat
extern "C" void DropWeaponSlot_140FFCC80(BaseServerEnt* self)
{
    BaseServerEnt* owner = ServerLookupEntity(self->m_hOwner);
    if (!owner)
        return;
    if (!reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x2e8 / 8])(owner))
        return;

    int32_t slot = GetWeaponSlot_140B545F0(owner->m_weaponInventory, self);
    if (static_cast<uint32_t>(slot) >= 3)
        return;

    uint32_t h = owner->m_slots[slot];
    BaseServerEnt* target;
    if (h == 0xFFFFFFFFu)
        target = nullptr;
    else
    {
        ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(h)];
        target = p->serial == static_cast<int32_t>(h >> 16) ? static_cast<BaseServerEnt*>(p->pEntity) : nullptr;
    }
    _ReadBarrier();
    if (target)
    {
        Sub_140B69CC0(target, 0, 0);
        Sub_140B6A2D0(target);
    }
}
