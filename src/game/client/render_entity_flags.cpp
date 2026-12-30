#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderEntity
{
    struct Methods
    {
        void* reserved[0x310 / 8];
        unsigned (*GetGroup)(RenderEntity*, int);
        bool (*IsVisible)(RenderEntity*);
    }* methods;
    byte reserved[0x741 - 8];
    bool registered;
    u16 handle;
};
struct RenderList
{
    struct Entry
    {
        byte reserved[12];
        u32 flags;
    };
    byte reserved[0x2c38];
    Entry entries[65536];
};
extern "C" RenderList g_RenderList_16434FF20;
}


// @decomp va=0x14061a4d0 symbol=UpdateRenderGroup_14061A4D0 status=cleaned name=UpdateRenderGroup subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateRenderGroup_14061A4D0(RenderEntity* entity)
{
    if (entity->registered)
    {
        const u32 value = entity->methods->GetGroup(entity, -1);
        const u16 handle = entity->handle;
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(&g_RenderList_16434FF20), 0, &address);
        auto* list = reinterpret_cast<RenderList*>(address);
        list->entries[handle].flags &= ~0x18u;
        list->entries[handle].flags |= value << 3;
    }
}

// @decomp va=0x14061a530 symbol=UpdateVisibility_14061A530 status=cleaned name=UpdateVisibility subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateVisibility_14061A530(RenderEntity* entity)
{
    if (entity->registered)
    {
        const auto value = entity->methods->IsVisible(entity);
        const u16 handle = entity->handle;
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(&g_RenderList_16434FF20), 0, &address);
        auto* list = reinterpret_cast<RenderList*>(address);
        list->entries[handle].flags &= ~0x800u;
        list->entries[handle].flags |= value << 11;
    }
}
