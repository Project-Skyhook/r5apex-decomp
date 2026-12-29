// Source Engine tier1: CommitTo implementation.
#include "tier0/platform.h"

namespace
{
struct Stack
{
    byte* next;
    byte* committed;
    byte* limit;
    byte pad[24];
    bool registered, physical;
    byte reserved[38];
    size_t granularity;
};
struct Allocator
{
    struct Methods
    {
        void* slots[33];
        void (*OutOfMemory)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" __declspec(dllimport) void* VirtualAlloc(void*, size_t, unsigned, unsigned);
extern "C" __declspec(dllimport) int VirtualFree(void*, size_t, unsigned);

static FORCEINLINE byte* Align(byte* p, size_t alignment)
{
    return reinterpret_cast<byte*>((uintptr_t(p) + alignment - 1) & ~(alignment - 1));
}
}

// @decomp va=0x140479980 symbol=CommitTo_140479980 status=cleaned name=CommitTo subsys=engine_core
extern "C" DECOMP_NOINLINE bool CommitTo_140479980(Stack* stack, byte* requested)
{
    if (stack->physical)
        return false;
    byte* target = Align(requested, stack->granularity);
    size_t size = target - stack->committed;
    if (target > stack->limit)
        return false;
    if (target > stack->committed)
    {
        stack->registered = false;
        if (!VirtualAlloc(stack->committed, size, 0x1000, 4))
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->OutOfMemory(g_Allocator_14D40B538, size);
            return false;
        }
        stack->committed = target;
        stack->registered = true;
    }
    else if (target < stack->committed)
    {
        if (stack->next > target)
            target = Align(stack->next, stack->granularity);
        if (target < stack->committed)
        {
            stack->registered = false;
            VirtualFree(target, stack->committed - target, 0x4000);
            stack->committed = target;
            stack->registered = true;
        }
    }
    return true;
}
