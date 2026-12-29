// Source Engine: CMDLCache entry data accessor and resource update handler.

#include "tier0/platform.h"

namespace
{
struct ModelCache;
struct Header
{
    u8 reserved[0xe8];
    void* data;
    u8 reserved2[0x10];
    int count;
};

struct Entry
{
    u8 reserved[0x20];
    u8* model;
    u64 resource;
    u32 flags;
    u8 reserved2[0x2c];
    void* data;
    u8 reserved3[0x10];
    int count;
};

struct Slot
{
    u8 reserved[0x10];
    Entry* entry;
};

struct ModelSystem
{
    struct Methods
    {
        void* reserved[10];
        void (*update)(ModelSystem*, void*, u64*, u8*);
    }* methods;
};
}

extern "C" Slot* g_modelSlots_14172E0A0;
extern "C" u8 g_modelLock_14172E0C8[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" u8* GetModel_1401E7900(ModelCache*, u16, int);
extern "C" Header* GetHeader_1401E6CC0(ModelCache*, u8*, u16);
extern "C" bool g_updateModels_165C4D15B;
extern "C" ModelSystem* g_modelSystem_14D40B330;

static FORCEINLINE Entry* LookupEntry(u16 handle)
{
    EnterCriticalSection(g_modelLock_14172E0C8);
    Entry* entry = g_modelSlots_14172E0A0[handle].entry;
    LeaveCriticalSection(g_modelLock_14172E0C8);
    return entry;
}

// @decomp va=0x1401e6620 symbol=ModelCache_GetEntryData_1401E6620 status=cleaned name=CMDLCache::GetEntryData subsys=engine_core
extern "C" DECOMP_NOINLINE int ModelCache_GetEntryData_1401E6620(ModelCache* cache, u16 handle, void** out)
{
    if (auto* model = GetModel_1401E7900(cache, handle, 0))
    {
        if (auto* header = GetHeader_1401E6CC0(cache, model, handle))
        {
            *out = header->data;
            return header->count;
        }
    }
    Entry* entry = LookupEntry(handle);
    *out = entry->data;
    return entry->count;
}

// @decomp va=0x1401e5cb0 symbol=ModelCache_UpdateResource_1401E5CB0 status=cleaned name=CMDLCache::UpdateResource subsys=engine_core
extern "C" DECOMP_NOINLINE void ModelCache_UpdateResource_1401E5CB0(ModelCache* cache, u16 handle)
{
    if (!g_updateModels_165C4D15B)
        return;
    Entry* entry = LookupEntry(handle);
    auto* model = GetModel_1401E7900(cache, handle, 0);
    auto* system = g_modelSystem_14D40B330;
    system->methods->update(system, model, &entry->resource, model + 0x9c);
    if (u8* destination = entry->model)
    {
        *reinterpret_cast<u64*>(destination + 0x40) = entry->resource;
        *reinterpret_cast<u32*>(destination + 0x48) = entry->flags;
    }
}
