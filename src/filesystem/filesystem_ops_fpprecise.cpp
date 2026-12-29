// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from filesystem_ops_fpprecise.cpp ---
namespace ag_u0 {
// Source Engine: Material color modulation update with precise FP comparisons.

struct MatColorState
{
    u8 pad00[0x08];
    f32 r, g, b; // +0x08
};

struct MatColorObj
{
    u8 pad00[0x26];
    u8 flags26;           // +0x26
    u8 pad27[0x19];
    MatColorState* state; // +0x40
};

struct MatCmdBuf
{
    u8 pad00[0x08];
    u8* base;   // +0x08
    u32 offset; // +0x10
};

struct MatColorCmd
{
    void* fn;  // +0x00
    void* mat; // +0x08
    u64 q10;   // +0x10
    u64 q18;   // +0x18
}; // size 0x20

extern u8 g_MatCmdQueue[]; // 0x1403b1e10
extern "C" void __fastcall MatColor_CmdThunk(void* cmd); // 0x1403ad570
extern "C" void __fastcall Mat_EnsureLoaded(MatColorObj* self, s32 a, s32 b, s32 c); // 0x1403ad7e0
extern "C" MatCmdBuf* __fastcall MatCmd_Alloc(void* queue, u32 size, s32 align); // 0x1403de660
extern "C" void __fastcall MatCmd_Commit(u32 size); // 0x1403df1b0

// @decomp va=0x1403ad5a0 symbol=CMaterial_SetColorModulate status=cleaned name=CMaterial_SetColorModulate subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_SetColorModulate(MatColorObj* self, f32 r, f32 g, f32 b)
{
    if (!(self->flags26 & 0x18))
        Mat_EnsureLoaded(self, 0, 0, 0);

    MatColorState* st = self->state;
    if (st->r == r && st->g == g && st->b == b)
        return;

    MatCmdBuf* buf = MatCmd_Alloc(g_MatCmdQueue, sizeof(MatColorCmd), 7);
    MatColorCmd* cmd = reinterpret_cast<MatColorCmd*>(buf->base + buf->offset);
    cmd->q10 = 0;
    cmd->q18 = 0;
    cmd->fn = reinterpret_cast<void*>(&MatColor_CmdThunk);
    f32* color = reinterpret_cast<f32*>(&cmd->q10);
    color[0] = r;
    color[1] = g;
    color[2] = b;
    cmd->mat = self;
    MatCmd_Commit(sizeof(MatColorCmd));

    st = self->state;
    st->r = r;
    st->g = g;
    st->b = b;
}
} // namespace ag_u0

// --- Merged from filesystem_ops_fpprecise_2.cpp ---
namespace ag_u1 {
// CMaterial queued parameter setter (/fp:precise).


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
} // namespace ag_u1
