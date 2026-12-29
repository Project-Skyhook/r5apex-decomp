// Source Engine filesystem: CMatQueuedRenderContext::QueueBinding implementation.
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


extern "C" void Playback_1403CB480(CommandBuffer*);
extern "C" void Dispatch_1403B201C();
extern "C" void Bind_1403D2880(Context*, int, void*, bool, int);
struct Command
{
    void (*dispatch)();
    void* immediate;
    int index;
    void* value;
    bool enable;
    int flags;
};
}

// @decomp va=0x1403b6fe0 symbol=QueueBinding_1403B6FE0 status=cleaned name=CMatQueuedRenderContext::QueueBinding subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueBinding_1403B6FE0(Context* ctx, int index, void* value, bool enable, int flags)
{
    Bind_1403D2880(ctx, index, value, enable, flags);
    void* immediate = ctx->immediate;
    auto* slot = Reserve<Command>(Playback_1403CB480);
    memset(slot, 0, sizeof(Command));
    slot->dispatch = Dispatch_1403B201C;
    slot->immediate = immediate;
    slot->index = index;
    slot->value = value;
    slot->enable = enable;
    slot->flags = flags;
    Commit_1403DF1B0(sizeof(Command));
}
