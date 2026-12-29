// Source Engine filesystem: CMatQueuedRenderContext::QueueMode implementation.
#include "tier0/platform.h"

#include <string.h>
#include <intrin.h>

namespace
{
struct Target
{
    u8 pad[136];
    u16 texture;
    u8 tail[22];
};

struct Context
{
    u8 reserved[0x58];
    Target* targets;
    u64 storage[2];
    int count;
    u8 pad[0x8c];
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
    u32 size = sizeof(Command);
    CommandBuffer* buffer = Reserve_1403DE660(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

extern "C" void Playback_140223ED0(CommandBuffer*);
extern "C" void Dispatch_1403CC230();
extern "C" short g_TextureBase_141322DF8;
struct Command
{
    void (*dispatch)();
    void* immediate;
    int mode;
};
}

// @decomp va=0x1403b71b0 symbol=QueueMode_1403B71B0 status=cleaned name=CMatQueuedRenderContext::QueueMode subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueMode_1403B71B0(Context* ctx, int mode)
{
    Target* top = ctx->targets + ctx->count - 1;
    switch (mode)
    {
    case 0: top->texture = 0; break;
    case 1: top->texture = g_TextureBase_141322DF8 + 37; break;
    case 2: top->texture = g_TextureBase_141322DF8 + 38; break;
    }

    void* immediate = ctx->immediate;
    auto* slot = Reserve<Command>(Playback_140223ED0);
    memset(slot, 0, sizeof(Command));
    slot->dispatch = Dispatch_1403CC230;
    slot->immediate = immediate;
    slot->mode = mode;
    Commit_1403DF1B0(sizeof(Command));
}
