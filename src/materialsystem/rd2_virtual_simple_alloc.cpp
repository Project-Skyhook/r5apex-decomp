// Source Engine materialsystem: Sys_VirtualSimple_Alloc implementation.
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct SystemInfo
{
    u32 architecture;
    u32 pageSize;
    void* minimumAddress;
    void* maximumAddress;
    size_t processorMask;
    u32 processors;
    u32 processorType;
    u32 allocationGranularity;
    u16 processorLevel;
    u16 processorRevision;
};

extern "C" __declspec(dllimport) void GetSystemInfo(SystemInfo*);
extern "C" __declspec(dllimport) void* VirtualAlloc(void*, size_t, u32, u32);
extern "C" int Sprintf_1401DBD00(char*, const char*, ...);
extern "C" void ReportAllocationFailure_14045EA30(size_t, const char*);
extern "C" volatile s64 g_ZeroSizeAllocations_167F4F4B0;
extern "C" size_t g_SystemPageSize_167EDD928;
extern "C" void* g_AllocationFailureMarker_167EDD920;
}

// @decomp va=0x14043c860 symbol=Sys_VirtualSimple_Alloc status=cleaned name=Sys_VirtualSimple_Alloc subsys=rendering
extern "C" DECOMP_NOINLINE void* Sys_VirtualSimple_Alloc(void*, size_t size)
{
    void* memory;
    if (!size)
    {
        _InterlockedIncrement64(&g_ZeroSizeAllocations_167F4F4B0);
        memory = reinterpret_cast<void*>((g_ZeroSizeAllocations_167F4F4B0 & 0xffffffffffull) | 0xabcdef0000000000ull);
    }
    else
    {
        size_t pageSize = g_SystemPageSize_167EDD928;
        if (!pageSize)
        {
            SystemInfo info;
            GetSystemInfo(&info);
            pageSize = info.pageSize;
            g_SystemPageSize_167EDD928 = pageSize;
        }

        const size_t rounded = (size + pageSize - 1) & ~(pageSize - 1);
        memory = VirtualAlloc(nullptr, rounded, 0x3000, 4);
    }

    if (!memory)
    {
        char message[512];
        const u32 reportedSize = static_cast<u32>(size);
        const u32 allocationType = static_cast<u32>(reinterpret_cast<size_t>(memory));
        Sprintf_1401DBD00(message, "%s failed for size %zu, type %u.", "Sys_VirtualSimple_Alloc", reportedSize, allocationType);
        if (g_AllocationFailureMarker_167EDD920 == memory)
            ReportAllocationFailure_14045EA30(size, message);
    }
    return memory;
}
