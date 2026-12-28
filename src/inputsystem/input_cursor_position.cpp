// @decomp-flags /d2ssa-sdsu-trees- /d2ssa-pre-
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace InputWindow
{
struct Object { void** methods; };
struct System : Object
{
    LONG_PTR oldProc;
    HWND window;
};
extern Object* surface_14D40B378;
template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}
}
using namespace InputWindow;

// @decomp va=0x1403a0520 symbol=InputSystem_GetCursorPosition status=matched name=CInputSystem::vfunc_36 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void InputSystem_GetCursorPosition(System* self, int* x, int* __restrict y)
{
    if (!self->window)
    {
        *x = *y = 0;
        return;
    }
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(self->window, &pt);
    auto surface = surface_14D40B378;
    *x = pt.x;
    *y = pt.y;
    Call<147, void>(surface, x, y);
}
