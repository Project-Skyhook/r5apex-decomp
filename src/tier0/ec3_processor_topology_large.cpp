// Source Engine tier0: CreateProcessorTopology implementation.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace
{
struct Topology
{
    void (**vtable)(Topology*, unsigned);
};

struct LogicalProcessors : Topology
{
    SYSTEM_LOGICAL_PROCESSOR_INFORMATION* entries;
    unsigned count;
};

using Query = BOOL (WINAPI*)(SYSTEM_LOGICAL_PROCESSOR_INFORMATION*, DWORD*);
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t size) = 0;
};

extern "C"
{
    Query GetQuery_140463FB0();
    int IsVendor_140464240(const char*);
    Topology* InitLegacy_1404642F0(void*);
    extern Allocator* g_MemAlloc_14D40B538;
    Allocator* GetAllocator_140462930();
    extern void (*g_LogicalMethods_14136B480[])(Topology*, unsigned);
    extern void (*g_DefaultMethods_14136B450[])(Topology*, unsigned);
}

FORCEINLINE void* Allocate(size_t size)
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = GetAllocator_140462930();
    return g_MemAlloc_14D40B538->Alloc(size);
}

FORCEINLINE bool CanSetAffinity()
{
    DWORD_PTR processMask, systemMask;
    HANDLE process = GetCurrentProcess();
    BOOL ok = GetProcessAffinityMask(process, &processMask, &systemMask);
    if (!ok)
        return false;
    if (processMask != systemMask)
    {
        if (!SetProcessAffinityMask(process, systemMask))
            return false;
        ok = SetProcessAffinityMask(process, processMask);
    }
    if (ok && systemMask > 1)
    {
        HANDLE thread = GetCurrentThread();
        DWORD_PTR previous = SetThreadAffinityMask(thread, processMask);
        if (!previous)
            return false;
        ok = SetThreadAffinityMask(thread, previous) != 0;
    }
    return ok != 0;
}
}

// @decomp va=0x140464a00 symbol=CreateProcessorTopology status=cleaned name=CreateProcessorTopology subsys=engine_core
extern "C" DECOMP_NOINLINE void CreateProcessorTopology(Topology** current, DWORD bytes)
{
    if (*current)
        (*current)->vtable[0](*current, 1);
    *current = nullptr;
    if (GetQuery_140463FB0())
    {
        auto* topology = static_cast<LogicalProcessors*>(Allocate(sizeof(LogicalProcessors)));
        if (topology)
        {
            topology->vtable = g_LogicalMethods_14136B480;
            topology->entries = nullptr;
            topology->count = 0;
            Query query = GetQuery_140463FB0();
            bytes = 0;
            query(nullptr, &bytes);
            topology->entries = static_cast<SYSTEM_LOGICAL_PROCESSOR_INFORMATION*>(Allocate(bytes));
            query(topology->entries, &bytes);
            topology->count = unsigned(bytes / sizeof(*topology->entries));
        }
        else
        {
            topology = nullptr;
        }
        *current = topology;
        return;
    }

    if ((IsVendor_140464240("GenuineIntel") || IsVendor_140464240("AuthenticAMD")) && CanSetAffinity())
    {
        void* memory = Allocate(0x58);
        *current = memory ? InitLegacy_1404642F0(memory) : nullptr;
        return;
    }
    auto* topology = static_cast<Topology*>(Allocate(sizeof(Topology)));
    if (topology)
        topology->vtable = g_DefaultMethods_14136B450;
    else
        topology = nullptr;
    *current = topology;
}
