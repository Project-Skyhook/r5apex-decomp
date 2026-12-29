// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"

// --- Merged from rd1_copy_worker_large.cpp ---
namespace src_u0 {
// Source Engine materialsystem: TextureCopyWorker implementation.

namespace
{
struct Resource
{
    virtual void QueryInterface() = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
};
struct Texture
{
    byte reserved[0x1e];
    byte slices;
    byte padding[0x141];
    Resource* resource;
    Resource* view;
};
struct CopyJob
{
    void* pending;
    byte reserved[0x20];
    unsigned levels;
    byte pad[0x24];
    Texture* texture;
    void* view;
    unsigned srcLevel, dstLevel, count;
    Resource* resource;
    Resource* newView;
    unsigned frame;
};
static_assert(sizeof(CopyJob) == 0x88, "Texture copy record");
struct CopyQueue
{
    void* reserved;
    void* lock;
    void* state;
    void* ready;
    unsigned first, copied;
    union
    {
        struct { unsigned submitted, next; };
        u64 cursors;
    };
    unsigned frame, count, completed, updated;
    byte reserved2;
    bool stopping;
    CopyJob jobs[8192];
};
extern "C" CopyQueue g_Queue_14C1E13A0;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" __declspec(dllimport) int SleepConditionVariableSRW(void*, void*, unsigned, unsigned);
extern "C" __declspec(dllimport) void WakeAllConditionVariable(void*);
extern "C" __declspec(thread) unsigned g_ThreadIndex_8;
extern "C" volatile __int64 g_ThreadMask_14D40B3D8;
extern "C" void PrepareTextureCopy_1403EFF70(CopyJob*);
}

// @decomp va=0x1403f0230 symbol=TextureCopyWorker_1403F0230 status=cleaned name=TextureCopyWorker subsys=rendering
extern "C" DECOMP_NOINLINE unsigned TextureCopyWorker_1403F0230(void*)
{
    _InterlockedOr64(&g_ThreadMask_14D40B3D8, 1LL << 32);
    g_ThreadIndex_8 = 32;
    auto& queue = g_Queue_14C1E13A0;
    for (;;)
    {
        AcquireSRWLockExclusive(&queue.lock);
        while (queue.submitted == queue.next && !queue.stopping)
            SleepConditionVariableSRW(&queue.state, &queue.lock, ~0u, 0);
        ReleaseSRWLockExclusive(&queue.lock);
        if (queue.stopping)
            return 0;

        PrepareTextureCopy_1403EFF70(&queue.jobs[queue.cursors & 8191]);
        AcquireSRWLockExclusive(&queue.lock);
        ++queue.submitted;
        ReleaseSRWLockExclusive(&queue.lock);
        WakeAllConditionVariable(&queue.ready);
    }
}
} // namespace src_u0

// --- Merged from rd1_release_targets_large.cpp ---
namespace src_u1 {
// Source Engine materialsystem: ReleaseRenderTargets implementation.

namespace
{
struct Targets
{
    byte reserved[0x980];
    bool active;
    u16 handle[9];
};
struct Context
{
    struct Methods
    {
        void* slots[20];
        void (*Reset)(Context*, int);
    }* methods;
};
struct Graphics
{
    struct Methods
    {
        void* slots[8];
        void (*SetTextures)(Graphics*, int, int, void**);
    }* methods;
};
extern "C" __declspec(thread) Context* g_RenderContext_18;
extern "C" Graphics* g_Graphics_14D3F7F10;
extern "C" unsigned g_ReleaseCount_14D403070;
extern "C" void CopyRTSlot(u16, u16);
extern "C" void ReleaseTexHandle_140410F80(u16, bool);

static FORCEINLINE void Clear(u16 slot, u16& handle)
{
    CopyRTSlot(slot, 0);
    u16 old = handle;
    ++g_ReleaseCount_14D403070;
    ReleaseTexHandle_140410F80(old, true);
    handle = 0;
}
}

// @decomp va=0x1403c2060 symbol=ReleaseRenderTargets_1403C2060 status=cleaned name=ReleaseRenderTargets subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseRenderTargets_1403C2060(Targets* targets)
{
    if (!targets->active)
        return;

    CopyRTSlot(8, 0);
    CopyRTSlot(9, 0);
    Context* context = g_RenderContext_18;
    context->methods->Reset(context, -1);
    CopyRTSlot(35, 0);
    CopyRTSlot(36, 0);
    Clear(2, targets->handle[6]);
    Clear(3, targets->handle[7]);
    Clear(4, targets->handle[2]);
    Clear(5, targets->handle[3]);
    Clear(6, targets->handle[5]);
    Clear(1, targets->handle[1]);
    Clear(0, targets->handle[0]);
    Clear(7, targets->handle[4]);

    void* texture = nullptr;
    g_Graphics_14D3F7F10->methods->SetTextures(g_Graphics_14D3F7F10, 64, 1, &texture);
    Clear(34, targets->handle[8]);
    targets->active = false;
}
} // namespace src_u1

// --- Merged from rd1_texture_entry_large.cpp ---
namespace src_u2 {
// Source Engine materialsystem: LookupEntry implementation.

namespace
{
struct TextureEntry
{
    unsigned id;
    u16 next;
    u16 state;

    TextureEntry()
    {
        _ReadWriteBarrier();
        id = ~0u;
        next = 0xffff;
        state = 1;
    }
};
struct Node
{
    TextureEntry entry;
    byte storage[16];
};
struct Table
{
    void* compare;
    Node* nodes;
};
}

// @decomp va=0x1403e7710 symbol=LookupEntry_1403E7710 status=cleaned name=LookupEntry subsys=rendering
extern "C" DECOMP_NOINLINE TextureEntry* LookupEntry_1403E7710(Table* table, u16 index)
{
    static TextureEntry empty;
    if (index != 0xffff)
        return &table->nodes[index].entry;
    return &empty;
}

// @decomp va=0x1403e7b80 symbol=LookupEntry_1403E7B80 status=cleaned name=LookupEntry subsys=rendering
extern "C" DECOMP_NOINLINE TextureEntry* LookupEntry_1403E7B80(Table* table, u16 index)
{
    static TextureEntry empty;
    if (index != 0xffff)
        return &table->nodes[index].entry;
    return &empty;
}
} // namespace src_u2
