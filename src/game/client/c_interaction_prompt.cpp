#include "tier0/platform.h"

namespace
{
struct C_Player
{
    byte pad[0x9e8];
    u64 m_InteractMask;
    byte pad9f0[0x2554];
    u32 m_hPromptEnt;
};

struct Entry
{
    C_Player* entity;
    u32 serial;
    byte pad[0x14];
};

union Handle
{
    u32 value;
    struct { u16 index, serial; };
};

extern "C" volatile Handle g_LocalPlayer_14172E9CC;
extern "C" Entry g_EntitySlots_141F33F58[];

struct EntityHandle
{
    u32 value;

    FORCEINLINE void* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const Entry& slot = g_EntitySlots_141F33F58[u16(value)];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

static FORCEINLINE C_Player* LocalPlayer()
{
    u32 handle = g_LocalPlayer_14172E9CC.value;
    if (handle != ~0u)
    {
        Entry& slot = g_EntitySlots_141F33F58[u16(handle)];
        if (slot.serial == g_LocalPlayer_14172E9CC.serial)
            return slot.entity;
    }
    return nullptr;
}

static FORCEINLINE void* PromptEntity(C_Player* player)
{
    u32 handle = player->m_hPromptEnt;
    if (handle != ~0u)
    {
        Entry& slot = g_EntitySlots_141F33F58[u16(handle)];
        return slot.serial == handle >> 16 ? slot.entity : nullptr;
    }
    return nullptr;
}
}

// @decomp va=0x14071bf00 symbol=HasPromptEntity_14071BF00 status=cleaned name=HasPromptEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasPromptEntity_14071BF00()
{
    C_Player* player = LocalPlayer();
    if (!player)
        return false;
    return PromptEntity(player) != nullptr;
}

// @decomp va=0x14071be70 symbol=HasInteractionGroup_14071BE70 status=cleaned name=HasInteractionGroup subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasInteractionGroup_14071BE70(C_Player* player, u32 group)
{
    return (player->m_InteractMask & (1ULL << group)) != 0;
}

// @decomp va=0x14089e2a0 symbol=EqualEntityHandles_14089E2A0 status=cleaned name=EqualEntityHandles subsys=client_entities
extern "C" DECOMP_NOINLINE bool EqualEntityHandles_14089E2A0(const EntityHandle& a, const EntityHandle& b)
{
    void* right = b.Get();
    return a.Get() == right;
}
