// @decomp-ltcg
#include "game/client/entity_root_parent.h"

static DECOMP_NOINLINE u8* FindRootParent_1407D8850(u8* entity)
{
    return FindRootParent(entity);
}

static FORCEINLINE u8* ResolveFilterOwner(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntSlot& slot = g_entList_141f33f58[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.ent : nullptr;
}

extern "C" void* g_Filter_14D4D96F0;
extern "C" bool BaseTrace_1408AE210(u8*, u8*, int);

// @decomp va=0x1408ae4b0 symbol=ShouldHitLinkedEntity_1408AE4B0 status=cleaned name=ShouldHitLinkedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldHitLinkedEntity_1408AE4B0(u8* self, u8* target, int mask)
{
    using Get = u8* (*)(u8*);
    u8* entity = (*reinterpret_cast<Get**>(target))[0x30 / 8](target);
    if (!entity)
        return false;
    u8* ignore = *reinterpret_cast<u8**>(self + 0xd0);
    if (ignore)
    {
        if (ignore == FindRootParent_1407D8850(entity))
            return false;
        u32 handle = *reinterpret_cast<u32*>(entity + 0x43c);
        if (ResolveFilterOwner(handle) && ignore == FindRootParent_1407D8850(ResolveFilterOwner(handle)))
            return false;
    }
    if (self[0xe0])
    {
        using Query = bool (*)(void*, void*, u8*);
        if ((*reinterpret_cast<Query**>(g_Filter_14D4D96F0))[3](g_Filter_14D4D96F0, *reinterpret_cast<void**>(self + 0xd8), entity))
            return false;
    }
    return BaseTrace_1408AE210(self, target, mask);
}
