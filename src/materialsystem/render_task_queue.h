#pragma once

#include "tier0/platform.h"

namespace RenderTaskQueue
{
struct CommandBuffer
{
    void* reserved;
    byte* data;
    u32 writeOffset;
};

extern "C" {
    extern CommandBuffer* (*g_TaskAlloc_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
    extern void (*g_TaskSubmit_14C1DF328)(u32);
    void Flush_1403DF090();
    void IssueQueuedCall_14026AA50(CommandBuffer*);
}

static FORCEINLINE void Queue(void (*task)())
{
    constexpr u32 size = sizeof(task);
    auto buffer = g_TaskAlloc_14C1DF318(IssueQueuedCall_14026AA50, size, size - 1);
    *reinterpret_cast<void (**)()>(buffer->data + buffer->writeOffset) = task;
    g_TaskSubmit_14C1DF328(size);
}
}
