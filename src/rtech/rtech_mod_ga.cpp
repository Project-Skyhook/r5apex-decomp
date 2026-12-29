// @decomp-flags /GA
// @decomp-remove-flag /GT
// Wait for an asynchronous pack load while helping with outstanding jobs.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
extern "C" __declspec(thread) unsigned g_ThreadIndex_8;
struct Lock { unsigned word; };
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

struct Request
{
    unsigned handle;
    int status;
    byte reserved[0xb0];
};
extern "C" Request g_Requests_167D40B70[512];

static FORCEINLINE void AcquireLock()
{
    if (!TryLock_14045C0A0(&g_RenderLock_167ED7BE0) &&
        !Help_14045BAC0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0))
    {
        HelpOrSleep_14045A1D0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0, nullptr, true);
    }
}

static FORCEINLINE void ReleaseLock()
{
    if (GetCurrentThreadId() == g_MainThread_1641E443C && g_LockHeld_167208B0C)
    {
        g_LockHeld_167208B0C = false;
        Release_14045C1E0(&g_RenderLock_167ED7BE0);
    }
    Release_14045C1E0(&g_RenderLock_167ED7BE0);
}

static FORCEINLINE void Process()
{
    AcquireLock();
    Update_140441220();
    ReleaseLock();
}

struct Config { byte gap[0x6c]; int enabled; };
extern "C" Config* Config_141F075A8;
extern "C" unsigned RenderThread_14171BC88;
extern "C" void Idle_1401B3280();
extern "C" bool Ready_1404414C0(s64);
extern "C" bool HelpTimed_14045BAC0(bool (*)(s64), s64, u64, u64);
extern "C" void UnloadPak_140441ED0(unsigned);
extern "C" void WaitForRequest_1404418A0(unsigned);
extern "C" __declspec(dllimport) int QueryPerformanceCounter(s64*);

static FORCEINLINE void HelpWait()
{
    s64 now;
    QueryPerformanceCounter(&now);
    HelpTimed_14045BAC0(Ready_1404414C0, now, ~u64(0), Config_141F075A8->enabled ? ~u64(0) : 0);
}

}

// @decomp va=0x140441520 symbol=Pak_WaitAsync_140441520 status=cleaned name=Pak_WaitAsync subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Pak_WaitAsync_140441520(unsigned handle, void (*idle)())
{
    if (!idle)
        idle = Idle_1401B3280;
    int& status = g_Requests_167D40B70[handle & 511].status;
    bool success;
    while (status != 13)
    {
        if (status == 9)
        {
            success = true;
            goto done;
        }
        if (GetCurrentThreadId() == g_MainThread_1641E443C)
        {
            HelpWait();
            if (g_Pending_167ED7BC0 || g_Read_167ED7C6C != g_Write_167ED7C6E)
            {
                if (!g_LockHeld_167208B0C)
                {
                    TryLock_14045C0A0(&g_RenderLock_167ED7BE0);
                    g_LockHeld_167208B0C = true;
                }
                unsigned id = g_ThreadIndex_8;
                unsigned owner = g_RenderLock_167ED7BE0.word & 63;
                _ReadBarrier();
                if (owner == id)
                {
                    Update_140441220();
                    g_LockHeld_167208B0C = false;
                    ReleaseLock();
                }
            }
        }
        else
        {
            if (GetCurrentThreadId() == RenderThread_14171BC88)
                HelpWait();
            if (g_Pending_167ED7BC0 || g_Read_167ED7C6C != g_Write_167ED7C6E)
                Process();
        }
        idle();
    }
    UnloadPak_140441ED0(handle);
    WaitForRequest_1404418A0(handle);
    success = false;
done:
    if (g_Pending_167ED7BC0)
        Process();
    if (GetCurrentThreadId() == g_MainThread_1641E443C && g_LockHeld_167208B0C)
    {
        AcquireLock();
        ReleaseLock();
    }
    return success;
}
