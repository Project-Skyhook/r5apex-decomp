#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct ClientThreadContext
{
    byte reserved[0x34a34];
    u32 slot;
};

struct ClientThreadState
{
    u16 count;
    u16 flags;
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32 slot);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(u32 slot, void* value);
}

// @decomp va=0x1402c31f0 symbol=GetClientThreadState_1402C31F0 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE ClientThreadState* GetClientThreadState_1402C31F0(ClientThreadContext* context)
{
    auto* state = context->slot != ~0u ? static_cast<ClientThreadState*>(TlsGetValue(context->slot)) : nullptr;
    _ReadWriteBarrier();
    if (state)
        return state;

    auto* allocator = g_pMemAlloc_14D40B538;
    if (allocator == nullptr)
    {
        auto* const started = CreateGlobalMemAlloc_140462930();
        _ReadBarrier();
        g_pMemAlloc_14D40B538 = started;
        allocator = started;
    }

    state = static_cast<ClientThreadState*>(allocator->AllocImpl(sizeof(ClientThreadState)));
    if (state)
    {
        state->count = 0;
        state->flags &= 0xfffc;
    }
    else
    {
        state = nullptr;
    }

    if (context->slot != ~0u)
        TlsSetValue(context->slot, state);
    return state;
}
