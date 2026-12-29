// Source Engine tier1: CMemoryStack constructor initializing unattributed stack buffer.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
struct MemoryStack
{
    u8* base;
    u8* next;
    u8* commitLimit;
    u8* allocLimit;
    u8 reserved[0x10];
    bool registered;
    char* owner;
    u8 pad[8];
    size_t commitSize;
    size_t alignment;
    size_t initialCommit;
    size_t maxSize;
};
}
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

// @decomp va=0x1404796e0 symbol=MemoryStack_Construct status=cleaned name=CMemoryStack::CMemoryStack subsys=engine_core
extern "C" DECOMP_NOINLINE MemoryStack* MemoryStack_Construct(MemoryStack* self)
{
    self->base = nullptr;
    self->next = nullptr;
    self->commitLimit = nullptr;
    self->registered = false;
    self->commitSize = 0;
    self->alignment = 16;
    self->initialCommit = 0;
    self->maxSize = 0;
    self->allocLimit = nullptr;
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateAllocator_140462930();
    const char* label = "CMemoryStack unattributed";
    auto* owner = static_cast<char*>(g_pMemAlloc_14D40B538->Alloc(26));
    if (owner)
        strcpy(owner, label);
    self->owner = owner;
    return self;
}
