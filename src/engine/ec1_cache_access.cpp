// Source Engine engine: CDataCacheSection::GetCacheItemData and CDataCacheSection::DispatchCacheSection helpers.
#include "tier0/platform.h"

namespace
{
struct DataCacheOwner
{
    struct VTable
    {
        void* reserved[15];
        void (*callback)(DataCacheOwner*, int, void*);
    }* methods;
};

struct DataCacheSection
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void* GetCallbackContext() = 0;
    void* storage;
    byte reserved[0x58];
    DataCacheOwner* owner;
    byte padding[0x10];
    void* lock;
};

struct CacheItem
{
    void* data;
};

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" CacheItem* GetCacheItem_140471500(void*, u64);

struct LockGuard
{
    void* lock;
    explicit LockGuard(void* p) : lock(p) { EnterCriticalSection(lock); }
    ~LockGuard() { LeaveCriticalSection(lock); }
};
}

// @decomp va=0x1401f6850 symbol=GetCacheItemData_1401F6850 status=cleaned name=CDataCacheSection::GetCacheItemData subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetCacheItemData_1401F6850(DataCacheSection* section, u64 handle)
{
    if (handle)
    {
        LockGuard guard(section->lock);
        if (const auto* item = GetCacheItem_140471500(section->storage, handle))
            return item->data;
    }
    return nullptr;
}

// @decomp va=0x1401f6b90 symbol=DispatchCacheSection_1401F6B90 status=cleaned name=CDataCacheSection::DispatchCacheSection subsys=engine_core
extern "C" DECOMP_NOINLINE void DispatchCacheSection_1401F6B90(DataCacheSection* section, int value)
{
    const auto* methods = section->owner->methods;
    void* context = section->GetCallbackContext();
    methods->callback(section->owner, value, context);
}

