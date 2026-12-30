#include <intrin.h>
#include "tier0/memalloc.h"
#include "tier1/convar_registration.h"

using namespace ConsoleRegistration;

namespace
{
struct Resource
{
    struct Methods
    {
        void* reserved[2];
        void (*Release)(Resource*);
    }* methods;
};

struct Allocation
{
    void* reserved;
    void* data;
    Allocation* next;
};
struct Stack
{
    Resource* objects[4];
    Allocation* allocations[4];
};
extern "C" Stack g_Stack_163F0EA30;
extern "C" u32 g_Count_163F0F320;
extern "C" Resource* g_Singleton_14D3F7F08;
extern "C" void OperatorDelete_14117FCF0(void*, size_t);
extern "C" void* (*GetCurrentProcess_1412968E0)();
extern "C" int (*TerminateProcess_1412968D8)(void*, unsigned);
}

// @decomp va=0x1403bbcd0 symbol=MaterialSystem_Disconnect status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void MaterialSystem_Disconnect()
{
    while (g_Count_163F0F320)
    {
        --g_Count_163F0F320;
        while (g_Stack_163F0EA30.allocations[g_Count_163F0F320])
        {
            Allocation* node = g_Stack_163F0EA30.allocations[g_Count_163F0F320];
            g_Stack_163F0EA30.allocations[g_Count_163F0F320] = node->next;
            void* data = node->data;
            MemAlloc_Get()->FreeImpl(data);
            OperatorDelete_14117FCF0(node, sizeof(Allocation));
        }
        Resource* object = g_Stack_163F0EA30.objects[g_Count_163F0F320];
        object->methods->Release(object);
        g_Stack_163F0EA30.objects[g_Count_163F0F320] = nullptr;
        _ReadBarrier();
    }
    TerminateProcess_1412968D8(GetCurrentProcess_1412968E0(), 0);
    if (g_Singleton_14D3F7F08)
    {
        g_Singleton_14D3F7F08->methods->Release(g_Singleton_14D3F7F08);
        g_Singleton_14D3F7F08 = nullptr;
    }
    UnregisterCommands();
}
