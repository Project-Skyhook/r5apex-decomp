// @decomp-flags /d2SSAOptimizer-
// CInputSystem window detach and input state reset helpers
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
extern void ResetKeys_1403A0260(System*, int, int);
extern void ResetAnalog_1403A0350(System*, int, int);
extern void SetActive_14039F120(System*, bool);
static FORCEINLINE void Reset(System* self)
{
    ResetKeys_1403A0260(self, 0, 308);
    ResetAnalog_1403A0350(self, 0, 25);
    SetActive_14039F120(self, false);
}
}
using namespace InputWindow;

// @decomp va=0x14039f090 symbol=InputSystem_DetachWindow status=cleaned name=CInputSystem::vfunc_9 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void InputSystem_DetachWindow(System* self)
{
    if (self->window)
    {
        Reset(self);
        if (self->oldProc)
        {
            SetLastError(0);
            SetWindowLongPtrW(self->window, GWLP_WNDPROC, self->oldProc);
            self->oldProc = 0;
        }
        self->window = nullptr;
    }
}

// @decomp va=0x14039f210 symbol=InputSystem_ResetInputState status=cleaned name=CInputSystem::vfunc_24 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void InputSystem_ResetInputState(System* self)
{
    Reset(self);
}
