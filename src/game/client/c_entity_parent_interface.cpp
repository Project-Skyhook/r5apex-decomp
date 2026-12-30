#include <intrin.h>
#include "game/shared/entity_handle.h"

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
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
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

// @decomp va=0x14087faf0 symbol=HasClientSlot_14087FAF0 status=cleaned name=HasClientSlot subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasClientSlot_14087FAF0(u8* self, int index)
{
    using SupportsSlots = bool (*)(u8*);
    if (!(*reinterpret_cast<SupportsSlots**>(self))[0x518 / 8](self) || u32(index) > 7)
        return false;
    const u32 handle = reinterpret_cast<const u32*>(self + 0xa08)[index];
    if (ResolveClientHandle<true>(handle))
        return true;
    return false;
}

// @decomp va=0x14089ba60 symbol=QueryAttachedTransform_14089BA60 status=cleaned name=QueryAttachedTransform subsys=client_entities
extern "C" DECOMP_NOINLINE void QueryAttachedTransform_14089BA60(u8* self, void* out)
{
    const u32 handle = *reinterpret_cast<const u32*>(self + 0xa18);
    if (!ResolveClientHandle(handle))
        return;
    const auto& slot = g_entList_141f33f58[static_cast<u16>(handle)];
    u8* entity = slot.serial == (handle >> 16) ? slot.ent : nullptr;
    using Query = u8* (*)(u8*);
    u8* owner = (*reinterpret_cast<Query**>(entity))[6](entity);
    if (owner)
    {
        using Transform = void (*)(u8*, int, void*, float*);
        float angles[3];
        u8* renderable = owner + 0x10;
        (*reinterpret_cast<Transform**>(renderable))[0xd8 / 8](renderable,
            *reinterpret_cast<int*>(self + 0xa1c), out, angles);
    }
}

// @decomp va=0x1407d18f0 symbol=CheckSecondSlot_1407D18F0 status=cleaned name=CheckSecondSlot subsys=animation
extern "C" DECOMP_NOINLINE bool CheckSecondSlot_1407D18F0(void* self)
{
    using GetSlots = u32* (*)(void*);
    u32* slots = (*reinterpret_cast<GetSlots**>(self))[0x850 / 8](self);
    if (!ResolveClientHandle(slots[0x44 / 4]))
        return false;
    u8* entity = ResolveClientHandle<true>(slots[0x48 / 4]);
    if (!entity)
        return false;
    u32 value = *reinterpret_cast<const u32*>(entity + 0x27e0);
    return value - 1 > 4;
}

// @decomp va=0x1407bedf0 symbol=IsClientLinkedOwner_1407BEDF0 status=cleaned name=IsClientLinkedOwner subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsClientLinkedOwner_1407BEDF0(u8* self)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0xa00);
    if (!ResolveClientHandle(handle))
        return false;
    const auto& slot = g_entList_141f33f58[static_cast<u16>(handle)];
    u8* link = slot.serial == (handle >> 16) ? slot.ent : nullptr;
    u8* entity = ResolveClientHandle<true>(*reinterpret_cast<u32*>(link + 0x1788));
    if (entity && entity == self)
        return true;
    return false;
}
