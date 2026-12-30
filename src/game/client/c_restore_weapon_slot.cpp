#include "tier0/platform.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

extern "C" u8* GetAlternate_1407CFAB0(u8*, u32);
extern "C" bool CanRestore_1407CE580(u8*, u8*);
extern "C" bool IsBlocked_1407CF1D0(u8*, u8*);
extern "C" void SetSlot_1407CE9F0(u8*, u32, u8*);

// @decomp va=0x1407cfc90 symbol=RestoreWeaponSlot_1407CFC90 status=cleaned name=RestoreWeaponSlot subsys=animation
extern "C" DECOMP_NOINLINE void RestoreWeaponSlot_1407CFC90(u8* self, u32 slot)
{
    u8* item;
    if (slot < 2)
    {
        item = GetAlternate_1407CFAB0(self, slot);
        if (!item)
        {
            item = ResolveClientHandle(reinterpret_cast<u32*>(self + 0x1704)[slot]);
            if (!item || !item[0x1348] || ResolveClientHandle(reinterpret_cast<u32*>(self + 0x16f4)[slot]) == item)
                item = nullptr;
        }
        if (item && (!CanRestore_1407CE580(self + 0x16b0, item) || IsBlocked_1407CF1D0(self + 0x16b0, item)))
            item = nullptr;
    }
    else
        item = nullptr;
    SetSlot_1407CE9F0(self, slot, item);
    (self + 0x1716)[slot] = 0xff;
}
