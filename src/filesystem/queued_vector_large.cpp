// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise
// Source Engine filesystem: CMaterial::QueueVector implementation.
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

extern "C" void Playback_1403B1F00(CommandBuffer*);
extern "C" void Dispatch_1403B2074();

struct Command
{
    void (*dispatch)();
    void* immediate;
    short index;
    float x, y;
};
}

// @decomp va=0x1403b10a0 symbol=QueueVector_1403B10A0 status=cleaned name=CMaterial::QueueVector subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueVector_1403B10A0(Material* __restrict mat, short index, float x, float y)
{
    int mode = g_MaterialMode;
    auto* values = reinterpret_cast<float*>(mat->data[mode] + mat->parameters[index].offset);
    if (values[0] == x && values[1] == y)
        return;
    values[0] = x;
    values[1] = y;
    if (mode == 1)
    {
        mat->changes += mat->parameters[index].flags & 1;
        return;
    }
    auto* slot = Reserve<Command>(Playback_1403B1F00);
    memset(slot, 0, sizeof(Command));
    slot->dispatch = Dispatch_1403B2074;
    slot->immediate = mat;
    slot->index = index;
    slot->x = x;
    slot->y = y;
    Commit_1403DF1B0(sizeof(Command));
}
