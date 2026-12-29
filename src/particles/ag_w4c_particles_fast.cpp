// Source Engine entity owner notification and dirty-flag helpers.

#include "tier0/platform.h"
#include <intrin.h>

struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

struct EntBase
{
    void** vtable;
    u8     pad_08[0x398];
    u32    ownerHdl3A0;
};

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    s16 flags[1];
};

struct GlobalsBase
{
    u8              pad_00[0x78];
    DirtyFlagTable* dirty;
};

extern "C" {
extern EntHandleEntry g_EntityList_14241f1a8[];
extern GlobalsBase*   g_pGlobals_14d4ec368;

void __fastcall Ent_OnOwnerValid_140bf49e0(EntBase* owner);
}

// @decomp va=0x140b447c0 symbol=Ent_NotifyOwnerIfValid_140B447C0 status=cleaned name=sub_140b447c0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_NotifyOwnerIfValid_140B447C0(EntBase* self)
{
    if (!reinterpret_cast<bool(*)(EntBase*)>(self->vtable[0x1b8 / 8])(self))
        return;
    u32 h = self->ownerHdl3A0;
    EntBase* owner = nullptr;
    if (h != 0xFFFFFFFFu)
    {
        EntHandleEntry* e = &g_EntityList_14241f1a8[static_cast<u16>(h)];
        if (e->serial == (h >> 16))
            owner = reinterpret_cast<EntBase*>(e->ent);
    }
    if (!owner)
        return;
    if (!reinterpret_cast<bool(*)(EntBase*)>(owner->vtable[0x2e8 / 8])(owner))
        return;
    Ent_OnOwnerValid_140bf49e0(owner);
}

// @decomp va=0x140b562e9 symbol=Entity_ResetContextIndex status=cleaned name=sub_140b562e9 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_ResetContextIndex(u8* self, void* unused, u8* owner)
{
    s16 idx = *reinterpret_cast<s16*>(self + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_14d4ec368->dirty->flags[idx], 0x200);
    *reinterpret_cast<s32*>(owner + 0x17fc) = 0;
}
