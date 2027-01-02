#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"
#include <cassert>

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8*   data;
    u32   writeOffset;
};

struct SimpleCmd
{
    void (*dispatch)(u64);
    void* immediate;
};

struct QueuedCtx
{
    u8    pad_00[0x58];
    u8*   stackBase;
    s64   stackAlloc;
    s64   stackMax;
    s32   stackTop;
    s32   pad_74;
    u8*   stackCur;
    u8    pad_80[0x80];
    void* immediate;
};

using Playback = void (*)(CommandBuffer*);
}

extern "C"
{
CommandBuffer* ReserveCommand_1403DE660(Playback fn, u32 bytes, u32 alignMask);
void CommitCommand_1403DF1B0(u32 bytes);
void IssueQueuedCall_1402A0370(CommandBuffer*);
void Dispatch_1403CC29C(u64); // CVCallThunkTable::Slot_143
s32 UtlVec160_AddToTail_1403D4C30(void*,const void*);
void Error_140464C60(const char*, ...);
}

// @decomp va=0x1403b8dc0 symbol=CMatQueuedRenderContext_vfunc_143 status=cleaned name=CMatQueuedRenderContext::vfunc_143 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_143(QueuedCtx* self)
{
    auto* selfRef = PointerOps::ThroughCarry(self);
    s64 needed = static_cast<s64>(self->stackTop + 1);
    if (self->stackAlloc < needed)
    {
        if (self->stackMax < 0)
            Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", needed, self->stackAlloc);
        auto* base = selfRef->stackBase;
        auto* manager = g_pMemAlloc_14D40B538;
        selfRef->stackAlloc = needed;
        if (base)
        {
            auto* allocator = PointerOps::ThroughSimd(manager);
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                base = selfRef->stackBase;
                needed = selfRef->stackAlloc;
                g_pMemAlloc_14D40B538 = allocator;
            }
            selfRef->stackBase = static_cast<u8*>(allocator->ReallocImpl(base, static_cast<size_t>(needed) * 0xa0));
        }
        else
        {
            size_t bytes = static_cast<size_t>(needed) * 0xa0;
            auto* allocator = manager;
            if (!allocator)
                g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
            selfRef->stackBase = static_cast<u8*>(allocator->AllocImpl(bytes));
        }
    }
    assert(selfRef->stackBase && self->stackTop > 0);
    selfRef->stackCur = selfRef->stackBase;
    UtlVec160_AddToTail_1403D4C30(&selfRef->stackBase, selfRef->stackBase + static_cast<s64>(self->stackTop - 1) * 0xa0);

    void* immediate = selfRef->immediate;
    CommandBuffer* queue = ReserveCommand_1403DE660(IssueQueuedCall_1402A0370, sizeof(SimpleCmd), alignof(SimpleCmd) - 1);
    auto* cmd = reinterpret_cast<SimpleCmd*>(queue->data + queue->writeOffset);
    cmd->dispatch = Dispatch_1403CC29C;
    cmd->immediate = immediate;
    CommitCommand_1403DF1B0(sizeof(SimpleCmd));
}
