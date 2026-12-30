// @decomp-ltcg
#include "render_state_record.h"

namespace QueuedRenderBlock
{
static DECOMP_NOINLINE RenderRecord* CopyRecord_1403CB1D0(RenderRecord* dst, const RenderRecord* src)
{
    return AssignRecord(dst, src);
}

static DECOMP_NOINLINE RenderBlockRecord* CopyRef_1403CAF40(RenderBlockRecord* dst, const RenderBlockRecord* src)
{
    return AssignBlock(dst, src);
}

struct CmdBuf
{
    u8  pad_00[0x08];
    u8* base;
    u32 offset;
};

struct QueuedRenderContext
{
    u8    pad[0x100];
    void* inner;
};

struct RenderStateReference
{
    s32 count;
    u8  flag;
    u8  pad[3];
    RenderBlockRecord data;
};
static_assert(sizeof(RenderStateReference) == 0x128, "RenderStateReference size");

extern "C" {
CmdBuf* __fastcall RenderQueue_Alloc_1403DE660(void* fn, s32 sz, s32 align);
void    __fastcall RenderQueue_Commit_1403DF1B0(s32 sz);

void    QRC_Exec_1403CB860();
void    QRC_Handler_1403B208C();
}

static FORCEINLINE u8* ReserveCmd(void* execFn, s32 size, s32 align)
{
    CmdBuf* buf = RenderQueue_Alloc_1403DE660(execFn, size, align);
    return buf->base + buf->offset;
}

// @decomp va=0x1403b92f0 symbol=QueueRenderState_1403B92F0 status=cleaned name=CMatQueuedRenderContext::QueueRenderState subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueRenderState_1403B92F0(QueuedRenderContext* self, const RenderStateReference* src)
{
    RenderStateReference refs[2];
    RenderStateReference& state = refs[0];
    state.count = src->count;
    state.flag = src->flag;
    CopyRef_1403CAF40(&state.data, &src->data);
    void* inner = self->inner;
    struct Cmd
    {
        void* fn;
        void* inner;
        s32 count;
        u8 flag;
        u8 pad[3];
        RenderRecord data;
    };
    static_assert(sizeof(Cmd) == 0x138, "Cmd size");
    Cmd* cmd = reinterpret_cast<Cmd*>(ReserveCmd(reinterpret_cast<void*>(&QRC_Exec_1403CB860), sizeof(Cmd), 7));
    cmd->fn = reinterpret_cast<void*>(&QRC_Handler_1403B208C);
    RenderStateReference& copy = refs[1];
    copy.count = state.count;
    copy.flag = state.flag;
    cmd->inner = inner;
    CopyRef_1403CAF40(&copy.data, &state.data);
    state.count = copy.count;
    state.flag = copy.flag;
    CopyRef_1403CAF40(&state.data, &copy.data);
    _ReadBarrier();
    cmd->count = state.count;
    cmd->flag = state.flag;
    CopyRecord_1403CB1D0(&cmd->data, reinterpret_cast<RenderRecord*>(&state.data));
    RenderQueue_Commit_1403DF1B0(sizeof(Cmd));
}
}
