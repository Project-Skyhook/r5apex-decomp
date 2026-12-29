// Queued render parameter pair, flag, and value enqueuers
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace QueuedParameters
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

// Clear all bytes in a command slot, including padding.
static FORCEINLINE void ClearSlot(void* command, size_t offset)
{
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}
}

using namespace QueuedParameters;

struct Values { float data[4]; };
struct Pair { Values values[2]; };


extern "C" void Play_1403F9B60(CommandBuffer*);
extern "C" void Dispatch_1403F98E0(const Pair*);

// @decomp va=0x1403f99e0 symbol=QueueRenderPair status=cleaned name=QueueRenderPair subsys=rendering
extern "C" DECOMP_NOINLINE void QueueRenderPair(const Pair* input)
{
    struct Command
    {
        decltype(&Dispatch_1403F98E0) execute;
        Pair data;
    };
    alignas(16) Pair data = *input;
    auto* cmd = Reserve<Command>(Play_1403F9B60);
    cmd->execute = Dispatch_1403F98E0;
    cmd->data = data;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" u8 Enabled_1671FB7E4;
extern "C" void Play_1403CB950(CommandBuffer*);
extern "C" void Dispatch_1403F8E40(void*, int, u8);

// @decomp va=0x1403f9870 symbol=QueueRenderFlag status=cleaned name=QueueRenderFlag subsys=rendering
extern "C" DECOMP_NOINLINE void QueueRenderFlag(void* object, int slot)
{
    struct Command
    {
        decltype(&Dispatch_1403F8E40) execute;
        void* object;
        int slot;
        u8 enabled;
    };
    u8 enabled = Enabled_1671FB7E4;
    auto* cmd = Reserve<Command>(Play_1403CB950);
    ClearSlot(cmd, 16);
    cmd->execute = Dispatch_1403F8E40;
    cmd->object = object;
    cmd->slot = slot;
    cmd->enabled = enabled;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Play_1403FEE30(CommandBuffer*);
extern "C" void Dispatch_1403FE440(const Values*, void*);

// @decomp va=0x1403feba0 symbol=QueueRenderValues status=cleaned name=QueueRenderValues subsys=rendering
extern "C" DECOMP_NOINLINE void QueueRenderValues(const Values* input, void* target)
{
    struct Command
    {
        decltype(&Dispatch_1403FE440) execute;
        Values data;
        void* target;
    };
    alignas(16) Values data = *input;
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    auto* buffer = Reserve_1403DE660(Play_1403FEE30, size, size - (sizeof(Command) - alignof(Command) + 1));
    u32 offset;
    _addcarry_u32(0, buffer->writeOffset, 0, &offset);
    u64 address;
    _addcarry_u64(0, offset, reinterpret_cast<u64>(buffer->data), &address);
    auto* cmd = reinterpret_cast<Command*>(address);
    cmd->execute = Dispatch_1403FE440;
    cmd->data = data;
    cmd->target = target;
    Commit_1403DF1B0(sizeof(Command));
}
