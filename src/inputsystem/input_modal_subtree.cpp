// @decomp-ltcg
#include "inputsystem/input_context_state.h"

using namespace InputContexts;

static DECOMP_NOINLINE void InputWin32_SetModalState_140521AA0(Input* self, void*, bool state)
{
    PostModalState(self, state);
}

// @decomp va=0x140521b50 size=238 symbol=CInputWin32_SetMouseCapture_140521B50 status=cleaned name=CInputWin32::vfunc_62 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CInputWin32_SetMouseCapture_140521B50(Input* self, Object* target, void* param, bool flag)
{
    Context* ctx = self->Get(self->current);
    if (!ctx)
        return;
    if (ctx->subtree && ctx->subtree != target)
    {
        Context* cur = self->Get(self->current);
        if (cur)
        {
            if (cur->subtree)
                InputWin32_SetModalState_140521AA0(self, cur->subtree, false);
            cur->subtree = nullptr;
            cur->listener = nullptr;
            cur->restrictToSubtree = 0;
            cur->subtreeExclusive = 0;
        }
    }
    if (target)
    {
        ctx->subtree = target;
        ctx->listener = param;
        ctx->restrictToSubtree = flag;
        ctx->subtreeExclusive = 0;
        InputWin32_SetModalState_140521AA0(self, target, true);
    }
}
