#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
struct SharedResource
{
    virtual void Delete(unsigned) = 0;
    virtual bool Release() = 0;
    long references;
};
struct ResourcePair
{
    byte reserved[0x18];
    SharedResource* primary;
    SharedResource* secondary;
};
struct Owner
{
    void* reserved0;
    ResourcePair* pair;
    const char* name;
    byte reserved[0x10];
    void* scratch;
    void* buffer;
};
struct CacheRecord
{
    byte reserved[0x10];
    s16 references;
    u16 flags;
};
struct Slot
{
    byte reserved[0x10];
    CacheRecord* record;
};
static_assert(sizeof(ResourcePair) == 0x28, "Owned resource pair size");
static_assert(sizeof(Slot) == 0x18, "Model slot stride");

extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" byte g_ModelCache_14172E090[];
extern "C" Slot* g_modelSlots_14172E0A0;
extern "C" byte g_modelLock_14172E0C8[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" u16 FindModelHandle_1401E5F00(void*, const char*);
extern "C" int ReleaseHandle_1401E6310(void*, u16);
extern "C" void RemoveRecord_1401E5AF0(void*, CacheRecord*);

static FORCEINLINE void FreeOwnedBuffer(void*& buffer, void* data)
{
    if (data)
    {
        MemAlloc_Get()->FreeImpl(data);
        buffer = nullptr;
    }
}

static FORCEINLINE CacheRecord* GetRecord(u16 handle)
{
    EnterCriticalSection(g_modelLock_14172E0C8);
    CacheRecord* record = g_modelSlots_14172E0A0[handle].record;
    LeaveCriticalSection(g_modelLock_14172E0C8);
    return record;
}
}

// @decomp va=0x1401e40e0 symbol=ReleaseModelOwner_1401E40E0 status=cleaned name=ReleaseModelOwner subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseModelOwner_1401E40E0(Owner* owner)
{
    if (auto* resource = owner->pair->primary)
    {
        if (_InterlockedExchangeAdd(&resource->references, -1) == 1 && resource->Release())
            resource->Delete(1);
        owner->pair->primary = nullptr;
    }

    if (auto* resource = owner->pair->secondary)
    {
        if (_InterlockedExchangeAdd(&resource->references, -1) - 1 == 0 && resource->Release())
            resource->Delete(1);
        owner->pair->secondary = nullptr;
    }
    SizedDelete_14117FCF0(owner->pair, sizeof(ResourcePair));
    void* buffer = owner->buffer;
    owner->pair = nullptr;
    FreeOwnedBuffer(owner->buffer, buffer);
    FreeOwnedBuffer(owner->scratch, owner->scratch);

    // Hold the cache lock across lookup and both reference updates.
    EnterCriticalSection(g_modelLock_14172E0C8);
    const u16 handle = FindModelHandle_1401E5F00(g_ModelCache_14172E090, owner->name);
    owner = PointerOps::ThroughCarry(owner);
    const CacheRecord* record = GetRecord(handle);
    // Dropping the lookup reference preserves the record only when another owner remains.
    const s16 references = record->references;
    ReleaseHandle_1401E6310(g_ModelCache_14172E090, handle);
    if (references > 1 && !(record->flags & 0x400))
    {
        auto* current = GetRecord(handle);
        RemoveRecord_1401E5AF0(g_ModelCache_14172E090, current);
        ReleaseHandle_1401E6310(g_ModelCache_14172E090, handle);
    }
    LeaveCriticalSection(g_modelLock_14172E0C8);
}
