// Source Engine materialsystem: ProcessPending implementation.
#include "tier0/platform.h"

namespace
{
struct Lock;
extern "C" u64 g_Pending_167ED7BC0;
extern "C" u16 g_Read_167ED7C6C;
extern "C" u16 g_Write_167ED7C6E;
extern "C" Lock g_RenderLock_167ED7BE0;
extern "C" unsigned g_MainThread_1641E443C;
extern "C" bool g_LockHeld_167208B0C;
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
extern "C" bool TryLock_14045C0A0(Lock*);
extern "C" bool WaitForLock_14045C070(Lock*);
extern "C" bool Help_14045BAC0(bool (*)(Lock*), Lock*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(bool (*)(Lock*), Lock*, u64, u64, void*, bool);
extern "C" void Release_14045C1E0(Lock*);
extern "C" void Update_140441220();
}

// @decomp va=0x140441400 symbol=ProcessPending_140441400 status=cleaned name=ProcessPending subsys=rendering
extern "C" DECOMP_NOINLINE void ProcessPending_140441400()
{
    if (!g_Pending_167ED7BC0 && g_Read_167ED7C6C == g_Write_167ED7C6E)
        return;
    if (!TryLock_14045C0A0(&g_RenderLock_167ED7BE0) &&
        !Help_14045BAC0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0))
    {
        HelpOrSleep_14045A1D0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0, nullptr, true);
    }
    Update_140441220();
    if (GetCurrentThreadId() == g_MainThread_1641E443C && g_LockHeld_167208B0C)
    {
        g_LockHeld_167208B0C = false;
        Release_14045C1E0(&g_RenderLock_167ED7BE0);
    }
    Release_14045C1E0(&g_RenderLock_167ED7BE0);
}
