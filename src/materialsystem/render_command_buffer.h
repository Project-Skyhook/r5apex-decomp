#pragma once

#include "tier0/platform.h"
#include <intrin.h>

namespace RenderCommands
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

extern "C"
{
CommandBuffer* __fastcall Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Commit_1403DF1B0(u32 bytes);
}

template<class Command>
static __forceinline Command* Reserve(Playback playback)
{
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(playback, size, alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

}
