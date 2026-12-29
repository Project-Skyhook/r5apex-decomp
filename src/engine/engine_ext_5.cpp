// Source Engine engine: Sys_OutOfMemory implementation.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define PSAPI_VERSION 1
#include <psapi.h>
extern "C" __declspec(dllimport) BOOL WINAPI K32GetProcessMemoryInfo(HANDLE, PPROCESS_MEMORY_COUNTERS, DWORD);

namespace
{
struct Report
{
    void* file;
    bool writeFile;
    bool console;
};
struct Allocator
{
    virtual void* Allocate(size_t) = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void Unused2() = 0;
    virtual void Unused3() = 0;
    virtual void Unused4() = 0;
    virtual void Free(void*) = 0;
};
extern "C"
{
    extern Allocator* g_MemAlloc_14D40B538;
    extern void* g_EmergencyMemory_167EDD918;
    extern size_t g_FailedAllocation_167EDD920;
    Allocator* GetAllocator_140462930();
    long long Time_1411BBD44(long long*);
    const char* LogDirectory_140436340();
    void FormatPath_140362950(char*, const char*, ...);
    void* Open_1411B2A54(const char*, const char*);
    int Close_1411B2AE4(void*);
    void PrintReport_14045E9A0(Report*, const char*, ...);
    void DumpMemory_14045EBD0(Report*);
    void FormatCommand_14029A4D0(char*, const char*, ...);
    void RunCommand_140447590(char*);
}
}

// @decomp va=0x14045ea30 symbol=Sys_OutOfMemory status=cleaned name=Sys_OutOfMemory subsys=engine_core
extern "C" DECOMP_NOINLINE void Sys_OutOfMemory(size_t size, const char* info)
{
    void* reserve = g_EmergencyMemory_167EDD918;
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = GetAllocator_140462930();
    g_MemAlloc_14D40B538->Free(reserve);
    g_FailedAllocation_167EDD920 = size;

    Report report;
    report.writeFile = true;
    report.console = false;
    char path[MAX_PATH];
    unsigned stamp = static_cast<unsigned>(Time_1411BBD44(nullptr));
    FormatPath_140362950(path, "%smem_%s_%08x.txt", LogDirectory_140436340(), "oom", stamp);
    report.file = Open_1411B2A54(path, "w");
    PrintReport_14045E9A0(&report, !report.file ?
        "Sys_Mem_Report_Begin: Couldn't open \"%s\" for write!\n" :
        "Sys_Mem_Report_Begin: Also writing report to \"%s\"\n", path);
    PrintReport_14045E9A0(&report, "Out of memory on size %I64u: %s\n",
                          size, info ? info : "<no extra info>");
    DumpMemory_14045EBD0(&report);
    PrintReport_14045E9A0(&report, "End. Now asserting...\n");
    if (report.file)
    {
        Close_1411B2AE4(report.file);
        report.file = nullptr;
    }

    PROCESS_MEMORY_COUNTERS_EX counters;
    K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&counters), sizeof(counters));
    size_t privateUsage = counters.PrivateUsage;
    size_t workingSet = counters.WorkingSetSize;
    char command[256];
    FormatCommand_14029A4D0(command, "bin\\crashmsg.exe memory %I64u %I64u %I64u %u",
                            size, workingSet, privateUsage, GetCurrentProcessId());
    RunCommand_140447590(command);
    *static_cast<volatile size_t*>(nullptr) = size;
}
