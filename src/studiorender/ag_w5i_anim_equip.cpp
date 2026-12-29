// Animation entity slot equipment routine.
#include "tier0/platform.h"

namespace
{
struct AnimEnt
{
    void** vtbl;
    u8     pad_08[0x133c];
    s32    d1344; // +0x1344
    u8     pad_1348[0x6ad];
    u8     b19f5; // +0x19f5
    u8     pad_19f6[0xdea];
    s32    d27e0; // +0x27e0
};

struct EntHandleEntry
{
    AnimEnt* ent;
    u32      serial;
    u8       pad_0c[0x14];
};
static_assert(sizeof(EntHandleEntry) == 0x20, "EntHandleEntry size");

extern "C"
{
    extern EntHandleEntry g_EntList_141F33F58[];

    bool Weapon_IsModelEnabled_A50FE0(AnimEnt* item);
    bool ClientStart_140A43B60(AnimEnt* item, u8 flag);
    bool ClientSelect_140A440A0(AnimEnt* item, u8 flag);
    void UpdateSecondary_1407CE760(AnimEnt* self, AnimEnt* item);
    void SetSlot_1407CE9F0(AnimEnt* self, u32 slot, AnimEnt* item);
}

static FORCEINLINE AnimEnt* GetEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry& e = g_EntList_141F33F58[h & 0xFFFFu];
    return (e.serial == (h >> 16)) ? e.ent : nullptr;
}
} // namespace

// @decomp va=0x1407ce650 size=267 symbol=AnimEntity_EquipSlot_1407CE650 status=cleaned name=shared_vfunc_7ce650 subsys=animation
extern "C" DECOMP_NOINLINE bool AnimEntity_EquipSlot_1407CE650(AnimEnt* self, u32 slot, AnimEnt* item)
{
    if (!item)
        return false;

    typedef u32* (__fastcall* GetSlotsFn)(AnimEnt*);
    typedef bool (__fastcall* CanEquipFn)(AnimEnt*, AnimEnt*, bool);

    u32* slots = reinterpret_cast<GetSlotsFn>(self->vtbl[0x848 / 8])(self);
    AnimEnt* cur = GetEnt(reinterpret_cast<u32*>(reinterpret_cast<u8*>(slots) + 0x44)[slot]);
    if (cur && cur->d1344 == 11)
        return false;

    if (cur == item)
    {
        if (Weapon_IsModelEnabled_A50FE0(item))
            return false;
        return ClientStart_140A43B60(item, 0);
    }

    if (!reinterpret_cast<CanEquipFn>(self->vtbl[0x820 / 8])(self, item, false))
        return false;
    if (cur && !ClientSelect_140A440A0(cur, 0))
        return false;
    SetSlot_1407CE9F0(self, slot, item);
    if (static_cast<u32>(item->d27e0 - 1) > 4u && slot == 0)
        UpdateSecondary_1407CE760(self, item);
    return ClientStart_140A43B60(item, cur ? cur->b19f5 : 0);
}
