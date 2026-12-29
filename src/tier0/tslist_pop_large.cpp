// TSList test pop operation implementation
#include "tier0/platform.h"
#include <intrin.h>

namespace TSListTests
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
struct Node
{
    byte link[16];
    int value;
};
extern "C" bool g_LockList_14D40BAD4;
extern "C" byte g_List_1641E48D0[], g_Lock_1641E4938[];
extern "C" volatile long g_Popped_1641E4890;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) Node* InterlockedPopEntrySList(void*);
}
using namespace TSListTests;

// @decomp va=0x1404670f0 symbol=ListOps_Pop_1404670F0 status=cleaned name=TSListTests::CListOps::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE bool ListOps_Pop_1404670F0(void*, int* result)
{
    if (g_LockList_14D40BAD4)
        EnterCriticalSection(g_Lock_1641E4938);
    Node* node = InterlockedPopEntrySList(g_List_1641E48D0);
    if (node)
    {
        *result = node->value;
        void* allocation = reinterpret_cast<void**>(uintptr_t(node) & ~uintptr_t(7))[-1];
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->Free(allocation);
        if (g_LockList_14D40BAD4)
            LeaveCriticalSection(g_Lock_1641E4938);
        _InterlockedIncrement(&g_Popped_1641E4890);
        return true;
    }
    if (g_LockList_14D40BAD4)
        LeaveCriticalSection(g_Lock_1641E4938);
    return false;
}
