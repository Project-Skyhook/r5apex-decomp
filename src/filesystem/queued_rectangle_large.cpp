// Source Engine filesystem: CMatQueuedRenderContext::QueueRectangle implementation.
#include "tier0/platform.h"

#include <string.h>
#include <intrin.h>

namespace
{
struct Context
{
    u8 reserved[0x100];
    void* immediate;
};

struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

extern "C" void* Clear_14119FFD0(void*, int, size_t);


extern "C" void Playback_1403CB4C0(CommandBuffer*);
extern "C" void Dispatch_1403CC638();
struct Rect { int x, y, w, h; };
extern "C" void SetRect_1403D2970(Context*, void*, void*, const Rect*, int);
struct Command
{
    void (*dispatch)();
    void* immediate;
    void* source;
    void* target;
    Rect rect;
    int flags;
};
}

// @decomp va=0x1403b7100 symbol=QueueRectangle_1403B7100 status=cleaned name=CMatQueuedRenderContext::QueueRectangle subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueRectangle_1403B7100(Context* ctx, void* source, void* target, const Rect* rect, int flags)
{
    SetRect_1403D2970(ctx, source, target, rect, flags);
    alignas(16) Rect copy = *rect;
    void* immediate = ctx->immediate;
    auto* slot = Reserve<Command>(Playback_1403CB4C0);
    memset(slot, 0, sizeof(Command));
    slot->dispatch = Dispatch_1403CC638;
    slot->immediate = immediate;
    slot->source = source;
    slot->target = target;
    slot->rect = copy;
    slot->flags = flags;
    Commit_1403DF1B0(sizeof(Command));
}
