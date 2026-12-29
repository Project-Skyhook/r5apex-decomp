// Source Engine materialsystem: QueueReleaseStreamingSlots and ReleaseMaterialTree helpers.
#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};
struct MaterialSystem
{
    void** methods;
};
struct BlendState
{
    u8 padding[0x15];
    u8 flags;
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" CommandBuffer* (*g_TaskAlloc_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
extern "C" void (*g_TaskSubmit_14C1DF328)(u32);
extern "C" void PlayStreamingCommand_14026AA50(CommandBuffer*);
extern "C" void StreamingSlots_ReleasePair();
}

// @decomp va=0x1403ff250 symbol=QueueReleaseStreamingSlots_1403FF250 status=cleaned name=QueueReleaseStreamingSlots subsys=rendering
extern "C" DECOMP_NOINLINE void QueueReleaseStreamingSlots_1403FF250()
{
    auto* shader = g_MaterialSystem_14D40B378;
    auto* blend = reinterpret_cast<const BlendState* (*)(MaterialSystem*)>(shader->methods[0x180 / 8])(shader);
    if (blend->flags & 3)
    {
        constexpr u32 bytes = sizeof(&StreamingSlots_ReleasePair);
        auto* buffer = g_TaskAlloc_14C1DF318(PlayStreamingCommand_14026AA50, bytes, bytes - 1);
        *reinterpret_cast<void (**)()>(buffer->data + buffer->writeOffset) = StreamingSlots_ReleasePair;
        g_TaskSubmit_14C1DF328(bytes);
    }
}

namespace
{
struct Allocator
{
    void** methods;
};
struct MaterialTree
{
    u64 state;
    void* storage;
    u64 capacity;
    s64 growSize;
    u16 root, size, firstFree, lastAlloc;
};
extern "C" MaterialTree g_MaterialTree_141986B60;
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void TreeRemoveAll_1403E6EE0(UtlTree::CUtlRBTree<u16, 24>*);
}

// @decomp va=0x1403e70c0 symbol=ReleaseMaterialTree_1403E70C0 status=cleaned name=ReleaseMaterialTree subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseMaterialTree_1403E70C0()
{
    TreeRemoveAll_1403E6EE0(reinterpret_cast<UtlTree::CUtlRBTree<u16, 24>*>(&g_MaterialTree_141986B60));
    g_MaterialTree_141986B60.firstFree = 0xffff;
    if (g_MaterialTree_141986B60.growSize >= 0)
    {
        if (g_MaterialTree_141986B60.storage)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            reinterpret_cast<void (*)(Allocator*, void*)>(g_pMemAlloc_14D40B538->methods[5])(
                g_pMemAlloc_14D40B538, g_MaterialTree_141986B60.storage);
            g_MaterialTree_141986B60.storage = nullptr;
        }
        g_MaterialTree_141986B60.capacity = 0;
    }
    g_MaterialTree_141986B60.lastAlloc = 0xffff;
}


