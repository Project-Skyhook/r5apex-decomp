// @decomp-flags /fp:precise
// CMaterial queued parameter setter (/fp:precise).

#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace QueuedMatFPW4C
{
struct CommandBuffer
{
    void* reserved;
    u8*   data;
    u32   writeOffset;
};

struct MatContextData
{
    u32   flags;
    u8    pad04[0x10];
    float f14;
};

struct MatBase
{
    u8              pad00[0x26];
    u8              state;  // +0x26
    u8              pad27[0x19];
    MatContextData* ctx[2]; // +0x40
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);
extern "C" void Prepare_1403AD7E0(MatBase*, void*, s32, s32);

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

struct CmdMatFloat
{
    void* fn;
    void* mat;
    float val;
    u32   pad14;
};
static_assert(sizeof(CmdMatFloat) == 0x18, "CmdMatFloat size");
}

using namespace QueuedMatFPW4C;

extern "C" void Play_1403B1DE0(CommandBuffer*);
extern "C" void QueuedFn_1403AD4C0(void*, float);

// @decomp va=0x1403ad4e0 symbol=CMaterial_vfunc_39 status=cleaned name=CMaterial::vfunc_39 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc_39(MatBase* self, float val)
{
    if (!(self->state & 0x18))
        Prepare_1403AD7E0(self, nullptr, 0, 0);
    if (self->ctx[0]->f14 == val)
        return;
    CmdMatFloat* cmd = Reserve<CmdMatFloat>(Play_1403B1DE0);
    ClearSlot(cmd, 0x10);
    cmd->fn = reinterpret_cast<void*>(&QueuedFn_1403AD4C0);
    cmd->val = val;
    cmd->mat = self;
    Commit_1403DF1B0(sizeof(CmdMatFloat));
    self->ctx[0]->f14 = val;
}
