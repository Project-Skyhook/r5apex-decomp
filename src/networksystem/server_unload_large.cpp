// Source Engine networksystem: Server_Unload implementation.
#include "tier0/platform.h"

namespace NetworkStorage
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
}

struct ServerDLL
{
    void (**vtable)(ServerDLL*);
};

struct Resource
{
    void (**vtable)(Resource*, int);
};

struct Record
{
    byte pad[0x4c0];
    Resource* resource;
};

struct RecordList
{
    Record** data;
    size_t capacity;
    s64 growSize;
    int count;
};

extern "C" bool g_Loaded_1634DE419;
extern "C" ServerDLL* g_ServerDLL_141732048;
extern "C" RecordList g_Records_16066FAA0;
extern "C" int g_Count_14B37C4E4;
extern "C" void* g_Module_14B383120;
extern "C" void (*g_PreUnload_14C1DF330)();
extern "C" void* g_ServerTools_14B37DE78;
extern "C" void* g_ServerClients_14B383428;
extern "C" __declspec(dllimport) int FreeLibrary(void*);
}
using namespace NetworkStorage;

// @decomp va=0x140308f60 symbol=Server_Unload_140308F60 status=cleaned name=Server_Unload subsys=network
extern "C" DECOMP_NOINLINE void Server_Unload_140308F60()
{
    if (!g_Loaded_1634DE419)
        return;
    g_ServerDLL_141732048->vtable[12](g_ServerDLL_141732048);
    auto& records = g_Records_16066FAA0;
    for (int i = 0; i < records.count; ++i)
    {
        Resource* resource = records.data[i]->resource;
        if (resource)
            resource->vtable[0](resource, 1);
    }
    records.count = 0;
    if (records.growSize >= 0)
    {
        if (records.data)
        {
            EnsureAllocator();
            g_Allocator_14D40B538->methods->release(g_Allocator_14D40B538, records.data);
            records.data = nullptr;
        }
        records.capacity = 0;
    }

    g_Count_14B37C4E4 = 0;
    g_ServerDLL_141732048->vtable[10](g_ServerDLL_141732048);
    if (g_Module_14B383120)
    {
        g_PreUnload_14C1DF330();
        if (g_Module_14B383120)
            FreeLibrary(g_Module_14B383120);
        g_Module_14B383120 = nullptr;
        g_ServerDLL_141732048 = nullptr;
        g_ServerTools_14B37DE78 = nullptr;
        g_ServerClients_14B383428 = nullptr;
    }
    g_Loaded_1634DE419 = false;
}
