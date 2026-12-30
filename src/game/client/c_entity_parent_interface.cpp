#include <intrin.h>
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

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    // Keep the original handle available for the slot lookup during the sentinel test.
    const u32 test = PreserveHandle ? u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(h))) : h;
    if (test == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

// @decomp va=0x1407dbcc0 symbol=FindParentInterface_1407DBCC0 status=cleaned name=FindParentInterface subsys=animation
extern "C" DECOMP_NOINLINE u8* FindParentInterface_1407DBCC0(u8* ent)
{
    while (ent)
    {
        using Query = u8* (*)(u8*);
        if (ent)
        {
            u8* result = reinterpret_cast<Query>((*reinterpret_cast<void***>(ent))[0x550 / 8])(ent);
            if (result)
                return result;
        }
        u8* parent = ResolveClientHandle(*reinterpret_cast<u32*>(ent + 0x43c));
        if (ent == parent)
            break;
        ent = parent;
    }
    return nullptr;
}

// @decomp va=0x1407cf5e0 symbol=CheckSlotRange_1407CF5E0 status=cleaned name=CheckSlotRange subsys=animation
extern "C" DECOMP_NOINLINE bool CheckSlotRange_1407CF5E0(void* self, u32 index)
{
    using GetSlots = u32* (*)(void*);
    u32* slots = (*reinterpret_cast<GetSlots**>(self))[0x850 / 8](self);
    u32 handle = slots[0x44 / 4 + size_t(index)];
    u8* entity = ResolveClientHandle<true>(handle);
    if (entity)
    {
        u32 value = *reinterpret_cast<const u32*>(entity + 0x27e0);
        if (value >= 1u && value <= 5u)
            return true;
    }
    return false;
}

// @decomp va=0x1406c3800 symbol=HasMarkedParent_1406C3800 status=cleaned name=HasMarkedParent subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasMarkedParent_1406C3800(u8* ent)
{
    while (ent)
    {
        using Query = u8* (*)(u8*);
        if (ent)
        {
            u8* result = reinterpret_cast<Query>((*reinterpret_cast<void***>(ent))[0x550 / 8])(ent);
            if (result && result[0x3a92])
                return true;
        }
        u32 h = *reinterpret_cast<u32*>(ent + 0x118);
        if (h == 0xffffffffu)
            break;
        ent = ResolveClientHandle(h);
        _ReadBarrier();
    }
    return false;
}
