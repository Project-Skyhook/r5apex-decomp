#include "inputsystem/input_context_state.h"

using namespace InputContexts;

// @decomp va=0x14051bcb0 symbol=InputWin32_DestroyContext status=cleaned name=CInputWin32::vfunc_91 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InputWin32_DestroyContext(Input* self, int index)
{
    if (self->current == index)
        self->current = -1;
    auto& list = self->contexts;
    Unlink_14052E370(&list, index);
    auto& entry = list.entries[index];
    entry.context.count = 0;
    Purge(entry.context.unhandled);
    Purge(entry.context.unhandled);
    entry.next = list.freeHead;
    list.freeHead = index;
}

// @decomp va=0x14051df40 symbol=InputWin32_GetCursorPosition status=cleaned name=CInputWin32::vfunc_10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InputWin32_GetCursorPosition(Input* self, int* x, int* __restrict y)
{
    auto context = self->Get(self->current);
    *x = context->x;
    *y = context->y;
    auto surface = surface_14D40B320;
    Call<147, void>(surface, x, y);
}

// @decomp va=0x140521aa0 symbol=InputWin32_SetModalState status=cleaned name=InputWin32_SetModalState subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InputWin32_SetModalState(Input* self, void*, bool state)
{
    PostModalState(self, state);
}
