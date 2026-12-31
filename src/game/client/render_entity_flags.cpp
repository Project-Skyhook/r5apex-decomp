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

namespace
{
struct Screen
{
    byte reserved0[0x741];
    bool hasRenderHandle;
    u16 renderHandle;
    byte reserved1[0xa34 - 0x744];
    struct
    {
        unsigned reserved0 : 5;
        unsigned depthTest : 1;
        unsigned drawInWorld : 1;
        unsigned translucent : 1;
    } flags;
};

extern "C" void UpdateBaseFlags_140617DC0(Screen*);

static DECOMP_FORCEINLINE void SetRenderFlag(RenderList* list, Screen* screen, unsigned mask, bool on)
{
    auto& flags = list->entries[screen->renderHandle].flags;
    flags = on ? flags | mask : flags & ~mask;
}
}

// @decomp va=0x1406e43e0 symbol=UpdateVGuiScreenRenderFlags status=cleaned name=C_VGuiScreen::vfunc_101 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateVGuiScreenRenderFlags(Screen* screen)
{
    UpdateBaseFlags_140617DC0(screen);
    if (screen->hasRenderHandle)
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(&g_RenderList_16434FF20), 0, &address);
        auto* list = reinterpret_cast<RenderList*>(address);
        SetRenderFlag(list, screen, 1u << 25, screen->flags.drawInWorld);
        SetRenderFlag(list, screen, 1u << 27, screen->flags.translucent);
        u32 renderHandle;
        _addcarry_u32(0, screen->renderHandle, 0, &renderHandle);
        const u16 index = static_cast<u16>(renderHandle);
        const bool enabled = screen->flags.depthTest;
        auto& flags = list->entries[index].flags;
        unsigned updated = flags;
        if (enabled)
        {
            updated |= 1u << 28;
            _ReadWriteBarrier();
        }
        else
        {
            u32 cleared;
            _addcarry_u32(0, updated & ~(1u << 28), 0, &cleared);
            updated = cleared;
        }
        flags = updated;
    }
    UpdateRenderGroup_14061A4D0(reinterpret_cast<RenderEntity*>(screen));
    UpdateVisibility_14061A530(reinterpret_cast<RenderEntity*>(screen));
}
