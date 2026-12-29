// CInputWin32 input context destruction, cursor position, and modal state helpers
#include "tier1/utl_buffer_purge.h"

namespace InputContexts
{
using namespace BufferCleanup;
struct Object { void** methods; };
struct Context
{
    Object* root;
    byte buttons[0x152];
    bool typed[0x136];
    byte pad[0x2a0];
    Object* modal;
    byte capture[8];
    int x, y;
    byte cursor[17];
    bool enabled, restrictToSubtree;
    Object* subtree;
    void* listener;
    Buffer unhandled;
    int count;
    s64 state[6];
    byte rest[16];
    bool pending;
};
struct Entry { Context context; int prev, next; };
struct List
{
    Entry* entries;
    s64 capacity, growth;
    int head, tail, freeHead, count;
};
struct Input
{
    byte panel[0x368];
    Context local;
    int current;
    List contexts;
    FORCEINLINE Context* Get(int index)
    {
        return index == -1 ? &local : &contexts.entries[index].context;
    }
};
static_assert(sizeof(Context) == 0x5d8, "context layout");
extern void Unlink_14052E370(List*, int);
extern Object pool_141F105C0;
extern Object vgui_1641E5740;
extern Object* surface_14D40B320;
extern void* NewState_140472FB0(void*, const char*, const char*, bool);
template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}
}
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
    auto context = self->Get(self->current);
    if (context->subtree)
    {
        auto mem = Call<1, void*>(&pool_141F105C0, 0x50);
        auto message = mem ? NewState_140472FB0(mem, "ModalSubTree", "state", state) : nullptr;
        Call<23, void>(&vgui_1641E5740, context->subtree, message, nullptr, 0.0f);
    }
}
