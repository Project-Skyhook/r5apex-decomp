#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct ViewState
{
    void* colorTargets[8];
    void* attachments[8];
    void* depthTarget;
    u16 mode;
    u16 reserved;
    int x, y, width, height;
    u32 flags;
};
struct ViewStack
{
    ViewState* states;
    u8 reserved[0x10];
    int count;
};
struct RenderContext
{
    u8 padding[0x58];
    ViewStack stack;
};
extern "C" void PushViewState_1403D4C30(ViewStack*, const ViewState*);
}

// @decomp va=0x1403d27c0 symbol=SetViewAttachment_1403D27C0 status=cleaned name=CMatRenderContextBase::vfunc_10 subsys=rendering
extern "C" DECOMP_NOINLINE void SetViewAttachment_1403D27C0(RenderContext* context, int index, void* target)
{
    auto* savedObject = PointerOps::ThroughCarry(context);
    ViewState state;
    {
        const ViewState* __restrict previous = &context->stack.states[context->stack.count - 1];
        state = *previous;
    }
    state.attachments[index] = target;
    --context->stack.count;
    PushViewState_1403D4C30(&savedObject->stack, &state);
}
