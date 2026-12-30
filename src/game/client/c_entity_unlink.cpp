// @decomp-ltcg
#include "game/client/entity_root_parent.h"

namespace
{
static FORCEINLINE u32& First(u8* entity) { return *reinterpret_cast<u32*>(entity + 0x80c); }
static FORCEINLINE u32& Next(u8* entity) { return *reinterpret_cast<u32*>(entity + 0x810); }
static FORCEINLINE u32& Prev(u8* entity) { return *reinterpret_cast<u32*>(entity + 0x814); }
static FORCEINLINE u32& Parent(u8* entity) { return *reinterpret_cast<u32*>(entity + 0x118); }

static FORCEINLINE u8* Lookup(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    EntSlot& slot = g_entList_141f33f58[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.ent : nullptr;
}
}

static DECOMP_NOINLINE void DetachClientChild_14061ABF0(void*, u8* parent, u8* child)
{
    if (parent)
    {
        if (*reinterpret_cast<int*>(child + 0x7ec) == 1)
            --*reinterpret_cast<s64*>(parent + 0x960);
        if (Lookup(First(parent)) == child)
            First(parent) = Next(child);
    }
    if (Lookup(Prev(child)))
        Next(Lookup(Prev(child))) = Next(child);
    if (Lookup(Next(child)))
        Prev(Lookup(Next(child))) = Prev(child);
    Next(child) = Prev(child) = Parent(child) = 0xffffffffu;
}

// @decomp va=0x14061b0f0 symbol=UnlinkClientEntity_14061B0F0 status=cleaned name=UnlinkClientEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void UnlinkClientEntity_14061B0F0(u8* self)
{
    u32 handle = Parent(self);
    if (handle != 0xffffffffu)
        DetachClientChild_14061ABF0(self, Lookup(handle), self);
    u8* child = ResolveClientHandle(First(self));
    while (child)
    {
        DetachClientChild_14061ABF0(self, self, child);
        child = ResolveClientHandle(First(self));
    }
}
