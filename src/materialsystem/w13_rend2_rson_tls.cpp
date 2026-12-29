#include "tier0/platform.h"
#include <string.h>

namespace W13Rend2RsonTls
{

struct MemoryBasicInfo
{
    void* BaseAddress;
    void* AllocationBase;
    u32 AllocationProtect;
    u32 pad14;
    size_t RegionSize;
    u32 State;
    u32 Protect;
    u32 Type;
    u32 pad2C;
};

extern "C" __declspec(dllimport) size_t __stdcall VirtualQuery(const void* lpAddress, MemoryBasicInfo* lpBuffer, size_t dwLength);

// @decomp va=0x140447820 symbol=IsReadableCommittedPtr_140447820 status=matched name=sub_140447820 subsys=rendering
extern "C" bool IsReadableCommittedPtr_140447820(const void* ptr)
{
    MemoryBasicInfo mbi = {};
    if (VirtualQuery(ptr, &mbi, sizeof(ptr)) < sizeof(mbi))
        return false;
    if (mbi.Protect & 1u)
        return false;
    if ((mbi.Protect & 6u) == 0)
        return false;
    return (mbi.State & 0x1000u) != 0;
}

struct StartupInfoA
{
    u32 cb;
    u8 pad[0x64];
};

struct ProcessInfo
{
    void* hProcess;
    void* hThread;
    u32 dwProcessId;
    u32 dwThreadId;
};

extern "C" __declspec(dllimport) int __stdcall CreateProcessA(
    const char* appName, char* cmdLine, void* procAttr, void* threadAttr,
    int inheritHandles, u32 creationFlags, void* env, const char* curDir,
    StartupInfoA* si, ProcessInfo* pi);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" u8 g_ProcessSpawnedOnce_14D40B2A7;

// @decomp va=0x140447590 symbol=SpawnProcessOnce_140447590 status=matched name=sub_140447590 subsys=rendering
extern "C" void SpawnProcessOnce_140447590(char* cmdLine)
{
    if (g_ProcessSpawnedOnce_14D40B2A7)
        return;
    g_ProcessSpawnedOnce_14D40B2A7 = 1;

    StartupInfoA si;
    ProcessInfo pi;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    if (CreateProcessA(nullptr, cmdLine, nullptr, nullptr, 1, 0x08000000u, nullptr, nullptr, &si, &pi))
    {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

} // namespace W13Rend2RsonTls
