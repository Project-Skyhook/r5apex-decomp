// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine filesystem: CMaterial::QueueReset implementation.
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
    u32 size = sizeof(Command);
    CommandBuffer* buffer = Reserve_1403DE660(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

extern "C" void* Clear_14119FFD0(void*, int, size_t);

extern "C" __declspec(thread) int g_MaterialMode; // TLS +0x20

struct Parameter
{
    u16 id, offset;
    byte type, flags;
};
struct Material
{
    byte pad[0x38];
    Parameter* parameters;
    byte* data[2];
    byte pad50[0xd4];
    int changes;
};

extern "C" void Playback_1403B1E40(CommandBuffer*);
extern "C" void Dispatch_1403B2050();
extern "C" bool Reset_1403DD950(Parameter**, int, int, int);
struct Command
{
    void (*dispatch)();
    void* immediate;
    short index;
};
}

// @decomp va=0x1403b0a70 symbol=QueueReset_1403B0A70 status=cleaned name=CMaterial::QueueReset subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueReset_1403B0A70(Material* mat, short index)
{
    int mode = g_MaterialMode;
    if (!Reset_1403DD950(&mat->parameters, index, mode, 0))
        return;
    if (mode == 1)
    {
        mat->changes += mat->parameters[index].flags & 1;
        return;
    }
    auto* slot = Reserve<Command>(Playback_1403B1E40);
    memset(slot, 0, sizeof(Command));
    slot->dispatch = Dispatch_1403B2050;
    slot->immediate = mat;
    slot->index = index;
    Commit_1403DF1B0(sizeof(Command));
}
