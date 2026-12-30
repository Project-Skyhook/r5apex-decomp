#include "tier0/platform.h"
#include <intrin.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace
{
struct Win32Surface;
struct Win32Window
{
    struct Methods
    {
        void* reserved[2];
        HWND* (*GetPlatform)(Win32Window*);
        void* padding[0x118 / 8];
        bool (*IsValid)(Win32Window*);
        void* padding138[0x30 / 8];
        Win32Window* (*GetParent)(Win32Window*);
    }* methods;
};
}

// @decomp va=0x1405182b0 symbol=CWin32Surface_vfunc_66 status=cleaned name=CWin32Surface::vfunc_66 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_vfunc_66(Win32Surface*, Win32Window* wnd)
{
    while (wnd)
    {
        if (wnd->methods->GetPlatform(wnd))
        {
            wnd = reinterpret_cast<Win32Window*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(wnd))));
            if (wnd && wnd->methods->GetPlatform(wnd) && wnd->methods->IsValid(wnd))
            {
                HWND* plat = wnd->methods->GetPlatform(wnd);
                InvalidateRect(*plat, nullptr, FALSE);
            }
            return;
        }
        wnd = wnd->methods->GetParent(wnd);
    }
}
