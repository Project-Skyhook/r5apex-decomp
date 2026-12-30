#include "tier0/platform.h"
#include <intrin.h>

struct CmdBuf { u8 pad_00[0x08]; u8* base; u32 offset; };
struct MatQueuedRC
{
    struct Vtbl { void* pad[0x660 / 8]; void (*OnEnd)(MatQueuedRC*); }* vtbl;
    u8    pad_08[0x68];
    s32   depth;
    u8    pad_74[0x8c];
    void* innerCtx;
};

extern "C" {
void    __fastcall QRC_Exec_1402A0370();
void    __fastcall QRC_Handler_1403CC4F0();
CmdBuf* __fastcall RenderQueue_Alloc_1403DE660(void* fn, s32 sz, s32 align);
void    __fastcall RenderQueue_Commit_1403DF1B0(s32 sz);
}

// @decomp va=0x1403b8ee0 symbol=CMatQueuedRenderContext_vfunc_144 status=cleaned name=CMatQueuedRenderContext::vfunc_144 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_vfunc_144(MatQueuedRC* self)
{
    self->depth -= 1;
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(self));
    self = reinterpret_cast<MatQueuedRC*>(_mm_cvtsi128_si64(address));
    _ReadWriteBarrier();
    self->vtbl->OnEnd(self);
    void* inner = self->innerCtx;
    CmdBuf* buf = RenderQueue_Alloc_1403DE660(reinterpret_cast<void*>(&QRC_Exec_1402A0370), 0x10, 7);
    struct Cmd { void* fn; void* tgt; };
    Cmd* cmd = reinterpret_cast<Cmd*>(buf->base + buf->offset);
    cmd->fn = reinterpret_cast<void*>(&QRC_Handler_1403CC4F0);
    cmd->tgt = inner;
    RenderQueue_Commit_1403DF1B0(0x10);
}
