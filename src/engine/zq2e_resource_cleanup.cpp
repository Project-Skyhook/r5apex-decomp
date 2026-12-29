struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
#include "tier0/platform.h"

namespace
{
struct Allocator;
struct AllocatorMethods
{
    void* slots[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator
{
    AllocatorMethods* methods;
};

struct Resource
{
    void* data;
    byte reserved[8];
    byte handle[0x40];
};
static_assert(sizeof(Resource) == 0x50, "Resource size");

struct ResourceNode
{
    Resource* resource;
    u16 previous;
    u16 next;
    unsigned flags;
};
struct ResourceList
{
    ResourceNode* data;
    size_t capacity;
    ptrdiff_t grow;
    u16 head;
    u16 tail;
    u16 free;
    u16 allocated;
    u16 count;
    u16 last;
    ResourceNode* elements;
};

struct HandleManager
{
    struct Methods
    {
        void* reserved;
        void (*Release)(HandleManager*);
        void* pad[78];
        void (*ReleaseHandle)(HandleManager*, byte*);
    }* methods;
};
struct Services;
struct ServicesMethods
{
    void* slots[126];
    HandleManager* (*GetManager)(Services*);
};
struct Services
{
    ServicesMethods* methods;
};

struct Model
{
    byte reserved[0x150];
    u16 resourceIndex;
};
struct ModelInfo;
struct ModelInfoMethods
{
    void* slots[8];
    Model* (*FindModel)(ModelInfo*, const char*);
};
struct ModelInfo
{
    ModelInfoMethods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Services* g_ResourceServices_14D40B378;
extern "C" ResourceList g_Resources_1417314F0;
extern "C" _RTL_CRITICAL_SECTION g_ResourceLock_15FA45CD8;
extern "C" int* g_ModelTable_141740D58;
extern "C" ModelInfo g_ModelInfo_14173B210;
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void ClearRegistry_1402236B0();
extern "C" void FormatModelName_140222150(char*, const char*, ...);

static FORCEINLINE void Destroy(Resource* resource)
{
    Allocator* allocator = g_Allocator_14D40B538;
    void* data = resource->data;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
    allocator->methods->Free(allocator, data);

    Services* services = g_ResourceServices_14D40B378;
    resource->data = nullptr;
    union { HandleManager* manager; u64 managerBits; };
    manager = services->methods->GetManager(services);
    manager->methods->ReleaseHandle(manager, resource->handle);
    manager->methods->Release(manager);
    Delete_14117FCF0(resource, sizeof(Resource));
}
}

// @decomp va=0x1401f9cb0 symbol=ClearRegisteredResources_1401F9CB0 status=cleaned name=ClearRegisteredResources subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearRegisteredResources_1401F9CB0()
{
    EnterCriticalSection(&g_ResourceLock_15FA45CD8);
    const u16 invalid = 0xffff;
    u16 index = g_Resources_1417314F0.head;
    while (index != invalid)
    {
        Resource* resource = g_Resources_1417314F0.data[index].resource;
        index = g_Resources_1417314F0.data[index].next;
        if (resource)
            Destroy(resource);
    }

    ClearRegistry_1402236B0();
    if (g_Resources_1417314F0.grow >= 0)
    {
        ResourceNode* data = g_Resources_1417314F0.data;
        if (data)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_Allocator_14D40B538 = allocator;
                data = g_Resources_1417314F0.data;
            }
            allocator->methods->Free(allocator, data);
            g_Resources_1417314F0.data = nullptr;
        }
        g_Resources_1417314F0.capacity = 0;
    }
    g_Resources_1417314F0.elements = g_Resources_1417314F0.data;
    g_Resources_1417314F0.free = invalid;
    g_Resources_1417314F0.count = 0;
    g_Resources_1417314F0.last = invalid;

    for (int model = 1; model < *g_ModelTable_141740D58; ++model)
    {
        char name[8];
        FormatModelName_140222150(name, "*%i", model);
        g_ModelInfo_14173B210.methods->FindModel(&g_ModelInfo_14173B210, name)->resourceIndex = 0;
    }
    LeaveCriticalSection(&g_ResourceLock_15FA45CD8);
}
