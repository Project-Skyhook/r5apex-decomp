// @decomp-flags /fp:precise
// Source Engine: Material color modulation update with precise FP comparisons.
#include "tier0/platform.h"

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
