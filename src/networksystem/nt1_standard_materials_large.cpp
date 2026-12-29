// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine networksystem: InitializeStandardMaterials implementation.
#include "tier0/platform.h"

namespace
{
extern "C" __declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void*, u32);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

struct MaterialLock
{
    alignas(8) byte storage[40];

    explicit MaterialLock(u32 spinCount)
    {
        InitializeCriticalSectionAndSpinCount(storage, spinCount);
    }

    ~MaterialLock()
    {
        DeleteCriticalSection(storage);
    }
};

struct MaterialEntry
{
    volatile u64 hash;
    u64 relatedHash;
    void* material;
    void* metadata;
};

struct MaterialTable
{
    byte header[0x1000];
    MaterialEntry entries[0x40000];
};

extern "C" MaterialTable g_MaterialTable_16723FB30;
extern "C" bool g_StandardMaterialsInitialized_14C05F517;
extern "C" void* g_StandardMaterial_14C1174D0;
extern "C" void* g_StandardMaterial_14C1174C8;
extern "C" void* g_StandardMaterial_14C1174A0;
extern "C" void* g_StandardMaterial_14C1174A8;

template <u64 Hash>
__forceinline void* FindStandardMaterial()
{
    constexpr u32 mask = 0x3ffff;
    auto& table = g_MaterialTable_16723FB30;
    u32 slot = Hash & mask;
    u64 current = table.entries[slot].hash;
    while (current != Hash)
    {
        if (current == 0)
            return nullptr;
        slot = (slot + 1) & mask;
        current = table.entries[slot].hash;
    }
    return table.entries[slot].material;
}
}

// @decomp va=0x1403367a0 symbol=InitializeStandardMaterials status=cleaned name=InitializeStandardMaterials subsys=network
extern "C" DECOMP_NOINLINE void InitializeStandardMaterials()
{
    static MaterialLock lock(4000);
    EnterCriticalSection(lock.storage);
    if (!g_StandardMaterialsInitialized_14C05F517)
    {
        g_StandardMaterialsInitialized_14C05F517 = true;
        g_StandardMaterial_14C1174D0 = FindStandardMaterial<0x0806f90858662be1>();
        FindStandardMaterial<0x3f1e05ac469dc972>();
        g_StandardMaterial_14C1174C8 = FindStandardMaterial<0xf71e21ade96060dd>();
        FindStandardMaterial<0x662939a38429a0c2>();
        g_StandardMaterial_14C1174A0 = FindStandardMaterial<0xb44428ccb685b37d>();
        FindStandardMaterial<0x3da3ba5c7a7b554e>();
        g_StandardMaterial_14C1174A8 = FindStandardMaterial<0xbca47d1557c6a58c>();
        FindStandardMaterial<0x2d267b758f3da738>();
    }
    LeaveCriticalSection(lock.storage);
}

