// CMatQueuedRenderContext queued command enqueuers.

#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace QueuedRenderW4C
{
struct Context
{
    u8    reserved[0x100];
    void* immediate;
};

struct CommandBuffer
{
    void* reserved;
    u8*   data;
    u32   writeOffset;
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    CommandBuffer* buffer = Reserve_1403DE660(playback, sizeof(Command), alignof(Command) - 1);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

static FORCEINLINE void ClearSlot(void* command, size_t offset)
{
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

struct Cmd3Bool
{
    void* fn;
    void* immediate;
    u8    a;
    u8    b;
    u8    c;
    u8    pad[5];
};
static_assert(sizeof(Cmd3Bool) == 0x18, "Cmd3Bool size");

struct Cmd4Bool
{
    void* fn;
    void* immediate;
    u8    a;
    u8    b;
    u8    c;
    u8    d;
    u8    pad[4];
};
static_assert(sizeof(Cmd4Bool) == 0x18, "Cmd4Bool size");
}

using namespace QueuedRenderW4C;

extern "C" void Play_1403CB590(CommandBuffer*);
extern "C" void Play_1403CB6C0(CommandBuffer*);
extern "C" void QueuedFn_1403CC574(void*, u8, u8, u8);
extern "C" void QueuedFn_1403CC4A0(void*, u8, u8, u8);
extern "C" void QueuedFn_1403CC258(void*, u8, u8, u8, u8);

// @decomp va=0x1403b7730 symbol=CMatQueuedRenderContext_vfunc_26 status=cleaned name=CMatQueuedRenderContext::vfunc_26 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_26(Context* self, u8 a, u8 b, u8 c)
{
    void* imm = self->immediate;
    Cmd3Bool* cmd = Reserve<Cmd3Bool>(Play_1403CB590);
    ClearSlot(cmd, 0x10);
    cmd->fn = reinterpret_cast<void*>(&QueuedFn_1403CC574);
    cmd->immediate = imm;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    Commit_1403DF1B0(sizeof(Cmd3Bool));
}

// @decomp va=0x1403b8760 symbol=CMatQueuedRenderContext_vfunc_107 status=cleaned name=CMatQueuedRenderContext::vfunc_107 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_107(Context* self, u8 a, u8 b, u8 c)
{
    void* imm = self->immediate;
    Cmd3Bool* cmd = Reserve<Cmd3Bool>(Play_1403CB590);
    ClearSlot(cmd, 0x10);
    cmd->fn = reinterpret_cast<void*>(&QueuedFn_1403CC4A0);
    cmd->immediate = imm;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    Commit_1403DF1B0(sizeof(Cmd3Bool));
}

// @decomp va=0x1403b87f0 symbol=CMatQueuedRenderContext_vfunc_108 status=cleaned name=CMatQueuedRenderContext::vfunc_108 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_108(Context* self, u8 a, u8 b, u8 c, u8 d)
{
    void* imm = self->immediate;
    Cmd4Bool* cmd = Reserve<Cmd4Bool>(Play_1403CB6C0);
    ClearSlot(cmd, 0x10);
    cmd->fn = reinterpret_cast<void*>(&QueuedFn_1403CC258);
    cmd->d = d;
    cmd->immediate = imm;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    Commit_1403DF1B0(sizeof(Cmd4Bool));
}
