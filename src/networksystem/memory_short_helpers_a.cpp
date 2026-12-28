// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkMemoryOps
{
struct Allocator;
struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, u64);
    void* reserved1[3];
    void (*free)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator;
}

struct Payload
{
    u8 reserved[32];
    u64 length;
};

struct LockedBuffer
{
    void* storage;
    u8 reserved[12];
    long lock;
};

struct Node
{
    void* data;
    Node* left;
    Node* right;
};
}

using namespace NetworkMemoryOps;

// @decomp va=0x140340f70 symbol=AllocateMessageBuffer status=cleaned name=sub_140340f70 subsys=network
extern "C" DECOMP_NOINLINE void* AllocateMessageBuffer(Payload* self)
{
    const u64 length = self->length;
    auto* allocator = GetAllocator();
    return allocator->methods->allocate(allocator, length + 1);
}

// @decomp va=0x140341260 symbol=ReleaseLockedMessageBuffer status=cleaned name=sub_140341260 subsys=network
extern "C" DECOMP_NOINLINE void ReleaseLockedMessageBuffer(LockedBuffer* self)
{
    while (_InterlockedCompareExchange(&self->lock, 1, 0) != 0)
    {
    }
    auto* allocator = GetAllocator();
    allocator->methods->free(allocator, self->storage);
    self->storage = nullptr;
    _InterlockedExchange(&self->lock, 0);
}

// @decomp va=0x140350a20 symbol=FreeMessageTree status=cleaned name=sub_140350a20 subsys=network
extern "C" DECOMP_NOINLINE void FreeMessageTree(Node* node)
{
    if (node->left)
    {
        FreeMessageTree(node->left);
        FreeMessageTree(node->right);
    }
    auto* allocator = GetAllocator();
    allocator->methods->free(allocator, node);
}
