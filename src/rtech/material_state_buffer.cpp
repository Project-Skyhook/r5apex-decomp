#include "tier0/memalloc.h"
#include <cstring>

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8*   data;
    u32   writeOffset;
};

struct SimpleCmd
{
    void (*dispatch)();
    void* immediate;
};

struct MatSysState
{
    u32   elementCount;
    s32   field4;
    u8    pad_08[0x08];
    void* storage;
    void* ptr18;
    void* ptr20;
    void* ptr28;
    u8    flag30;
};

struct MatSysObj
{
    u8          pad_00[0x460];
    MatSysState state460;
};

using Playback = void (*)(CommandBuffer*);
struct MaterialAllocation {};
}

FORCEINLINE void* operator new[](size_t bytes, MaterialAllocation)
{
    return MemAlloc_Get()->AllocImpl(bytes);
}

extern "C"
{
extern u8 g_ClearBuf_14d3fbf90[0x200];
extern s32 g_StateSize_14d3fbf78;
CommandBuffer* ReserveCommand_1403DE660(Playback fn, u32 bytes, u32 alignMask);
void CommitCommand_1403DF1B0(u32 bytes);
void UpdateMaterialState_1403C1230(MatSysObj* self);
void IssueQueuedCall_1402A0370(CommandBuffer*);
void Dispatch_1403cc750();
}

// @decomp va=0x1403ba3d0 symbol=CMaterialSystem_vfunc_122 status=cleaned name=CMaterialSystem::vfunc_122 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_122(
    MatSysObj* self, void* p18, void* p20, void* p28, s32 f4, bool flag30)
{
    MatSysState* st = &self->state460;
    st->field4 = f4;
    st->flag30 = flag30;
    st->ptr18 = p18;
    st->ptr20 = p20;
    st->ptr28 = p28;
    g_StateSize_14d3fbf78 = st->elementCount;
    std::memset(g_ClearBuf_14d3fbf90, 0, 0x200);

    u32 stride = 2;
    if (st->ptr20)
        stride = st->flag30 ? 4 : 5;
    u16* buf = new (MaterialAllocation{}) u16[st->elementCount * stride];
    st->storage = buf;
    std::memset(buf, 0, static_cast<size_t>(st->elementCount) * stride * sizeof(u16));

    CommandBuffer* queue = ReserveCommand_1403DE660(IssueQueuedCall_1402A0370, sizeof(SimpleCmd), alignof(SimpleCmd) - 1);
    auto* cmd = reinterpret_cast<SimpleCmd*>(queue->data + queue->writeOffset);
    cmd->dispatch = Dispatch_1403cc750;
    cmd->immediate = st;
    CommitCommand_1403DF1B0(sizeof(SimpleCmd));
    UpdateMaterialState_1403C1230(self);
}
