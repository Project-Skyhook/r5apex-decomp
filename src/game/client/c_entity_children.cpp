#include "game/client/entity_root_parent.h"

// @decomp va=0x1407dc660 symbol=SetChildCollisionMask_1407DC660 status=cleaned name=SetChildCollisionMask subsys=animation
extern "C" DECOMP_NOINLINE void SetChildCollisionMask_1407DC660(u8* self, u64 mask)
{
    *reinterpret_cast<volatile u64*>(self + 0x9e8) = mask;
    u8* child = ResolveClientHandle(*reinterpret_cast<volatile u32*>(self + 0x80c));
    while (child)
    {
        SetChildCollisionMask_1407DC660(child, mask);
        child = ResolveClientHandle(*reinterpret_cast<u32*>(child + 0x810));
    }
}

// @decomp va=0x140716630 symbol=ApplyChildFlags_140716630 status=cleaned name=ApplyChildFlags subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyChildFlags_140716630(u8* self, u64 flags, bool)
{
    *reinterpret_cast<u32*>(self + 0x58) |= static_cast<u32>(flags);
    _ReadWriteBarrier();
    u8* child = ResolveClientHandle(*reinterpret_cast<u32*>(self + 0x80c));
    while (child)
    {
        ApplyChildFlags_140716630(child, flags, false);
        child = ResolveClientHandle(*reinterpret_cast<u32*>(child + 0x810));
    }
}
