// Source Engine filesystem: CMatQueuedRenderContext::QueueFloats implementation.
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


extern "C" void Playback_1403CB900(CommandBuffer*);
extern "C" void Dispatch_1403CC414();
extern "C" byte g_Context_14187AA40[];
struct Command
{
    void (*dispatch)();
    void* immediate;
    float a, b, c, d, e;
};
}

// @decomp va=0x1403b98f0 symbol=QueueFloats_1403B98F0 status=cleaned name=CMatQueuedRenderContext::QueueFloats subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueFloats_1403B98F0(Context*, float a, float b, float c, float d, float e)
{

    auto* slot = Reserve<Command>(Playback_1403CB900);
    memset(slot, 0, sizeof(Command));
    slot->dispatch = Dispatch_1403CC414;
    slot->immediate = g_Context_14187AA40;
    slot->a = a;
    slot->b = b;
    slot->c = c;
    slot->d = d;
    slot->e = e;
    Commit_1403DF1B0(sizeof(Command));
}
