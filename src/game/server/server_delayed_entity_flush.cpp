#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntitySlot
{
    u8* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntitySlot g_ServerEntityList_14241F1A8[];

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    EntitySlot& slot = g_ServerEntityList_14241F1A8[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
}

struct DelayedNode
{
    DelayedNode* next;  // +0x00
    u8 pad08[0x08];
    u32 hEnt;           // +0x10
    u8 pad14[0x5f04];
    u8 dataA[0x5e0];    // +0x5f18
    u8 dataB[0x5f0];    // +0x64f8
};

struct FreeNode
{
    byte pad[8];
    FreeNode* next;
};

extern "C" DelayedNode* g_pDelayedHead_1427BCB58;
extern "C" u64 g_uDelayedState_1427BCBAC;
extern "C" FreeNode* g_pFreeHead_1427BCB68;
extern "C" u8 g_bProcessingDelayed_1427BCBA8;
extern "C" void ProcessDelayedNode_140DE7D30(u32, u8*, DelayedNode*, u8*, u8*);
extern "C" void FreeBlock_14117FCF0(void*, size_t);

// @decomp va=0x140de7370 size=189 symbol=FlushDelayedEntities_140DE7370 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void FlushDelayedEntities_140DE7370()
{
    DelayedNode* node = g_pDelayedHead_1427BCB58;
    g_uDelayedState_1427BCBAC = 0xffffffffffffffffull;
    while (node)
    {
        u32 handle = node->hEnt;
        u8* ent = ResolveHandle(handle);
        if (ent)
            ProcessDelayedNode_140DE7D30(handle >> 16, ent, node, node->dataA, node->dataB);
        node = node->next;
    }

    while (FreeNode* freeNode = g_pFreeHead_1427BCB68)
    {
        g_pFreeHead_1427BCB68 = freeNode->next;
        FreeBlock_14117FCF0(freeNode, 0x6ae8);
    }
    g_bProcessingDelayed_1427BCBA8 = 0;
}
