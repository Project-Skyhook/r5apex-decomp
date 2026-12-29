// Rendering: drains and executes queued render-thread callbacks.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};
union CommitTail
{
    s64 atomicValue;
    u32 low;
};
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void PlayStreamingCommand_14026AA50(CommandBuffer*);
extern "C" u32 g_nCommitHead_1635a7310;
extern "C" CommitTail g_nCommitTail_1635a7318;
extern "C" u8 g_RenderCallbackCount_14D3F143E;
extern "C" void (*g_CbListA_1671fc7e0[])();
}

// @decomp va=0x1404036c0 symbol=RunRenderCallbacks_1404036C0 status=cleaned name=RunRenderCallbacks subsys=rendering
extern "C" DECOMP_NOINLINE void RunRenderCallbacks_1404036C0()
{
    auto slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    const u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x14));
    if (*reinterpret_cast<const int*>(slots[0] + offset) == 1)
    {
        const u32 size = sizeof(&RunRenderCallbacks_1404036C0);
        auto* buffer = Reserve_1403DE660(PlayStreamingCommand_14026AA50, size, size - 1);
        *reinterpret_cast<void (**)()>(buffer->data + buffer->writeOffset) = RunRenderCallbacks_1404036C0;
        const u32 head = g_nCommitHead_1635a7310 + size;
        const u32 tail = g_nCommitTail_1635a7318.low;
        const s64 delta = static_cast<s64>(head) - tail;
        g_nCommitHead_1635a7310 = head;
        _InterlockedExchangeAdd64(&g_nCommitTail_1635a7318.atomicValue, delta);
        return;
    }

    for (size_t i = 0; i < g_RenderCallbackCount_14D3F143E; ++i)
        g_CbListA_1671fc7e0[i]();
}
