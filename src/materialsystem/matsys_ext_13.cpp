// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <string.h>

// --- Merged from rd1_shader_queue_tree.cpp ---
namespace src_u0 {
// Source Engine materialsystem: QueueReleaseStreamingSlots and ReleaseMaterialTree helpers.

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
} // namespace src_u0

// --- Merged from rd1_structured_buffer_large.cpp ---
namespace src_u1 {
// Source Engine materialsystem: CreateStructuredBuffer implementation.

namespace
{
struct BufferDesc
{
    unsigned width, usage, bind, cpu, misc, stride;
};
struct InitialData
{
    const void* data;
    unsigned pitch, depthPitch;
};
struct ViewDesc
{
    unsigned format, dimension, first, count, extra[2];
};
struct Device
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int CreateBuffer(const BufferDesc*, const InitialData*, void**) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual int CreateView(void*, const ViewDesc*, void**) = 0;
    virtual int CreateWritableView(void*, const ViewDesc*, void**) = 0;
};
extern "C" Device* g_Device_14D3F7F08;

struct StructuredBuffer
{
    void* buffer;
    void* view;
    void* writable;
    unsigned flags;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" unsigned AllocateSlot_1404363F0(void*);
extern "C" void* g_Table_167198940[4];
extern "C" void* g_Lock_167198960;
extern "C" StructuredBuffer g_StructuredBuffers_167198980[2048];
}

// @decomp va=0x1403f0640 symbol=CreateStructuredBuffer_1403F0640 status=cleaned name=CreateStructuredBuffer subsys=rendering
extern "C" DECOMP_NOINLINE unsigned CreateStructuredBuffer_1403F0640(unsigned stride, unsigned count, const void* data, const char*, u16 flags)
{
    AcquireSRWLockExclusive(&g_Lock_167198960);
    unsigned handle = AllocateSlot_1404363F0(g_Table_167198940);
    ReleaseSRWLockExclusive(&g_Lock_167198960);
    StructuredBuffer& slot = g_StructuredBuffers_167198980[handle & 0x7ff];
    memset(&slot, 0, sizeof(slot));
    slot.flags = flags;

    bool dynamic = (flags & 128) != 0;
    bool read = (flags & 64) != 0;
    bool writable = (flags & 32) != 0;
    BufferDesc desc;
    desc.width = stride * count;
    desc.usage = dynamic ? 2 : !writable;
    desc.bind = 8 | (writable ? 128 : 0);
    desc.cpu = (read ? 0x20000 : 0) | (dynamic ? 0x10000 : 0);
    desc.misc = 64;
    desc.stride = stride;
    if (data)
    {
        InitialData initial = { data, 0, 0 };
        g_Device_14D3F7F08->CreateBuffer(&desc, &initial, &slot.buffer);
    }
    else
        g_Device_14D3F7F08->CreateBuffer(&desc, nullptr, &slot.buffer);
    {
        ViewDesc view;
        view.format = 0;
        view.dimension = 1;
        view.first = 0;
        view.count = count;
        g_Device_14D3F7F08->CreateView(slot.buffer, &view, &slot.view);
    }
    if (writable)
    {
        ViewDesc view;
        view.format = 0;
        view.dimension = 1;
        view.first = 0;
        view.count = count;
        view.extra[0] = 0;
        g_Device_14D3F7F08->CreateWritableView(slot.buffer, &view, &slot.writable);
    }
    return handle;
}
} // namespace src_u1

// --- Merged from rd1_texture_copy_large.cpp ---
namespace src_u2 {
// Source Engine materialsystem: CopyTextureLevels implementation.

namespace
{
struct Context
{
    struct Methods
    {
        void* slots[46];
        void (*CopySubresourceRegion)(Context*, void*, unsigned, unsigned, unsigned, unsigned,
                                      void*, unsigned, const void*);
    }* methods;
};
struct Texture
{
    byte reserved[0x1e];
    byte slices;
    byte padding[0x141];
    void* resource;
};
struct CopyJob
{
    byte reserved[0x28];
    unsigned levels;
    byte pad[0x24];
    Texture* texture;
    void* view;
    unsigned srcLevel, dstLevel, count;
    void* resource;
    void* newView;
    unsigned frame;
};
static_assert(sizeof(CopyJob) == 0x88, "Texture copy record");
extern "C" Context* g_Context_14D3F7F10;
extern "C" unsigned g_FirstCopy_14C1E13C0;
extern "C" unsigned g_EndCopy_14C1E13C4;
extern "C" unsigned g_Frame_14C1E13D0;
extern "C" CopyJob g_QueuedCopies_14C1E13E8[8192];
}

// @decomp va=0x1403f00d0 symbol=CopyTextureLevels_1403F00D0 status=cleaned name=CopyTextureLevels subsys=rendering
extern "C" DECOMP_NOINLINE void CopyTextureLevels_1403F00D0(CopyJob* job)
{
    void* source = job->texture->resource;
    for (unsigned i = g_FirstCopy_14C1E13C0; i != g_EndCopy_14C1E13C4; ++i)
    {
        CopyJob* prev = &g_QueuedCopies_14C1E13E8[i & 8191];
        if (prev == job)
            break;
        if (prev->texture == job->texture)
            source = prev->resource;
    }

    unsigned count = job->count;
    unsigned srcLevels = job->srcLevel + count;
    byte slices = job->texture->slices;
    for (unsigned i = 0; i != count; ++i)
    {
        unsigned dst = job->dstLevel + i;
        unsigned src = job->srcLevel + i;
        for (unsigned slice = 0; slice < slices; ++slice)
        {
            g_Context_14D3F7F10->methods->CopySubresourceRegion(g_Context_14D3F7F10,
                job->resource, dst, 0, 0, 0, source, src, nullptr);
            dst += job->levels;
            src += srcLevels;
        }
    }
    job->frame = g_Frame_14C1E13D0;
}
} // namespace src_u2
