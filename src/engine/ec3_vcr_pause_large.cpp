// @decomp-remove-flag /GT
// @decomp-flags /GA
// Source Engine engine: VCR_EnterPausedState implementation.
#include "tier0/platform.h"
#include <windows.h>

extern "C" bool g_SingleStep_14B37D97A;
extern "C" bool g_StepHeld_14B37DEA0;

// @decomp va=0x140298480 symbol=VCR_EnterPausedState status=cleaned name=VCR_EnterPausedState subsys=engine_core
extern "C" DECOMP_NOINLINE void VCR_EnterPausedState()
{
    g_SingleStep_14B37D97A = false;
    static HMODULE user32 = LoadLibraryA("user32.dll");
    if (!user32)
        return;
    using KeyState = SHORT (WINAPI*)(int);
    static KeyState keyState = reinterpret_cast<KeyState>(GetProcAddress(user32, "GetAsyncKeyState"));
    if (!keyState)
        return;

    while (!(keyState('R') & 0x8000))
    {
        if (keyState('Q') & 0x8000)
            TerminateProcess(GetCurrentProcess(), 1);
        if (keyState('S') & 0x8000)
        {
            if (!g_StepHeld_14B37DEA0)
            {
                g_SingleStep_14B37D97A = true;
                g_StepHeld_14B37DEA0 = true;
                return;
            }
        }
        else
        {
            g_StepHeld_14B37DEA0 = false;
        }
        Sleep(2);
    }
}
