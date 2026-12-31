#include <intrin.h>
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
struct SystemInfo
{
    u32 architecture, pageSize;
    u64 details[5];
};
struct MemoryStack
{
    byte* base;
    byte* next;
    byte* limit;
    byte* span;
    byte details[17];
    bool physical;
    char* owner;
    size_t blockSize, maxSize, alignment, commitSize, initialCommit;
};

extern "C" __declspec(dllimport) __declspec(noalias) void GetSystemInfo(SystemInfo*);
extern "C" size_t g_SystemPageSize_167EDD928;
extern "C" char* CopyString_1401B3310(const char*);
extern "C" void* Sys_VirtualSpan_CreateChecked(void*, size_t, u32, void*);
static FORCEINLINE size_t Align(size_t size, size_t alignment)
{
    return (size + alignment - 1) & ~(alignment - 1);
}
}

// @decomp va=0x140479770 symbol=MemoryStack_Init status=cleaned name=CMemoryStack::Init subsys=engine_core
extern "C" DECOMP_NOINLINE bool MemoryStack_Init(MemoryStack* stack, const char* owner, size_t maxSize,
    size_t commitSize, size_t, size_t alignment)
{
    stack->physical = false;
    stack->blockSize = 0x100000;
    stack->initialCommit = 0;
    stack->maxSize = maxSize;
    stack->alignment = Align(alignment, 4);
    if (owner && strcmp(stack->owner, owner))
    {
        auto* allocator = g_pMemAlloc_14D40B538;
        char* oldOwner = stack->owner;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            oldOwner = stack->owner;
            g_pMemAlloc_14D40B538 = allocator;
        }
        allocator->FreeImpl(oldOwner);
        stack->owner = CopyString_1401B3310(owner);
    }
    size_t page = g_SystemPageSize_167EDD928;
    stack->commitSize = commitSize;
    if (!page)
    {
        struct PageQuery
        {
            size_t pageSize, commitSize;
            SystemInfo info;
        } query;
        GetSystemInfo(&query.info);
        _ReadBarrier();
        query.pageSize = query.info.pageSize;
        query.commitSize = stack->commitSize;
        page = query.pageSize;
        commitSize = query.commitSize;
        g_SystemPageSize_167EDD928 = page;
    }
    if (!commitSize)
    {
        stack->commitSize = page;
        _WriteBarrier();
    }
    else
    {
        size_t step;
        _subborrow_u64(0, page, 1, &step);
        const size_t sum = step + commitSize;
        stack->commitSize = sum & ~(page - 1);
    }
    stack->maxSize = Align(stack->maxSize, stack->commitSize);
    Sys_VirtualSpan_CreateChecked(&stack->span, stack->maxSize, 0, reinterpret_cast<void*>(page));
    if (!stack->span)
    {
        auto* allocator = MemAlloc_Get();
        auto** methods = *reinterpret_cast<void***>(allocator);
        reinterpret_cast<void (*)(IMemAlloc*, size_t)>(methods[33])(allocator, 0);
        return false;
    }
    stack->base = stack->span;
    stack->next = stack->base;
    stack->limit = stack->base + stack->maxSize;
    return true;
}
