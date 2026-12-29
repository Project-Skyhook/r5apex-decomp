// Source Engine filesystem: DestroyContext implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* ops;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Context
{
    u8 pad[0x100];
    void* data;
    u64 capacity;
    s64 growSize;
    int count;
};

static FORCEINLINE void Purge(Context* ctx)
{
    if (ctx->growSize >= 0)
    {
        void* data = ctx->data;
        if (data)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                data = ctx->data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->ops->free(allocator, data);
            ctx->data = nullptr;
        }
        ctx->capacity = 0;
    }
}

extern "C" void DestroyBase_1403B9D70(Context*);
}

// @decomp va=0x1403bb460 symbol=DestroyContext_1403BB460 status=cleaned name=DestroyContext subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyContext_1403BB460(Context* ctx)
{
    ctx->count = 0;
    _ReadWriteBarrier();
    Purge(ctx);
    _ReadWriteBarrier();
    Purge(ctx);
    DestroyBase_1403B9D70(ctx);
}
