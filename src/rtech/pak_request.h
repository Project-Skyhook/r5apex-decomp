#pragma once

#include "tier0/platform.h"

namespace PakRequests
{
using Lock = u32;
extern "C" u64 g_Pending_167ED7BC0;
extern "C" u16 g_Read_167ED7C6C;
extern "C" u16 g_Write_167ED7C6E;
extern "C" Lock g_RenderLock_167ED7BE0;
extern "C" unsigned g_MainThread_1641E443C;
extern "C" bool g_LockHeld_167208B0C;
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
extern "C" bool TryLock_14045C0A0(Lock*);
extern "C" bool IsCurrentWorker(const Lock*);
extern "C" bool Help_14045BAC0(bool (*)(const Lock*), Lock*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(bool (*)(const Lock*), Lock*, u64, u64, void*, bool);
extern "C" void Release_14045C1E0(Lock*);
extern "C" void Update_140441220();

struct Slot
{
    void* data;
    int offsets[4];
    int count;
};
struct Request
{
    unsigned handle;
    int status;
    u64 job;
    int priority, index;
    char* name;
    void* allocator;
    void* owner;
    u64 reserved[4];
    byte info[16];
    void* resource;
    Slot slots[2];
    int asset;
    bool async;
    void* extra;
};
static_assert(sizeof(Request) == 0xb8, "Request layout");
extern "C" Request g_Requests_167D40B70[512];

static FORCEINLINE void AcquireLock()
{
    if (!TryLock_14045C0A0(&g_RenderLock_167ED7BE0) &&
        !Help_14045BAC0(IsCurrentWorker, &g_RenderLock_167ED7BE0, ~u64(0), 0))
    {
        HelpOrSleep_14045A1D0(IsCurrentWorker, &g_RenderLock_167ED7BE0, ~u64(0), 0, nullptr, true);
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
}
