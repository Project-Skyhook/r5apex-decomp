#include "tier0/platform.h"

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[4];
        bool (*ShouldDraw)(Renderable*);
    }* vtbl;
};
struct Slot
{
    byte* entity;
    u32 serial;
    byte reserved[20];
};
extern "C" Slot g_EntitySlots_141F33F58[];
extern "C" byte* GetOwner_140626BA0(byte*);

static FORCEINLINE byte* Resolve(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    const Slot& slot = g_EntitySlots_141F33F58[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
}

// @decomp va=0x140626a30 symbol=ShouldDrawAttachment_140626A30 status=cleaned name=ShouldDrawAttachment subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldDrawAttachment_140626A30(byte* self)
{
    byte* entity = Resolve(*reinterpret_cast<u32*>(self + 0x108));
    if (!entity)
        return false;
    auto* renderable = reinterpret_cast<Renderable*>(entity + 0x10);
    bool visible = renderable->vtbl->ShouldDraw(renderable);
    if (visible)
        return visible;
    byte* owner = GetOwner_140626BA0(self - 0x10);
    if (!owner)
        return false;
    auto* ownerRenderable = reinterpret_cast<Renderable*>(owner + 0x10);
    return ownerRenderable->vtbl->ShouldDraw(ownerRenderable);
}
