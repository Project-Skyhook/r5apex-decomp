// Source Engine engine: CMDLCache__GetHardwareData, CMDLCache__GetPhysicsGeometry, CMDLCache::GetModelReferenceData, and 2 more helpers.
#include "tier0/platform.h"

namespace
{
struct PhysicsGeometry
{
    byte reserved[0x10];
    void* data;
};

struct ModelHandleData
{
    u16 handle;
    byte reserved[0x1e];
    PhysicsGeometry* geometry;
};

struct ModelHardware
{
    struct ModelReference
    {
        void* data;
        const ModelHandleData* handles;
    }* reference;
    byte reserved[10];
    byte flags;
    byte padding[13];
    struct Hardware
    {
        byte reserved[0x40];
        u64 streamHandle;
        u32 streamCount;
    }* hardware;
    byte streamRequest[1];
};

struct CacheEntry
{
    byte reserved[0x10];
    ModelHardware* model;
};

extern "C" CacheEntry* g_ModelCacheEntries_14172E0A0;
extern "C" void* g_ModelCacheLock_14172E0C8;
extern "C" void* g_ModelDataLock_15FA44BC0;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" void CheckData_1401EB950(const u16*, size_t);
struct StreamBackend
{
    struct Methods
    {
        void* reserved[11];
        void (*release)(StreamBackend*, void*);
    }* methods;
};

extern "C" StreamBackend* g_StreamBackend_14D40B330;
extern "C" bool g_ModelCacheReady_165C4D15B;
extern "C" void* PrepareModel_1401E7900(void*, u16, void*);

struct ModelStamp
{
    byte state;
    byte reserved[15];
};
extern "C" ModelStamp g_ModelStamps_1660AD180[];
}

// @decomp va=0x1401e72d0 symbol=GetModelHardwareData_1401E72D0 status=cleaned name=CMDLCache__GetHardwareData subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetModelHardwareData_1401E72D0(void*, u16 handle)
{
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    const ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
    if (const auto* reference = model->reference)
    {
        const auto* handles = reference->handles;
        AcquireSRWLockExclusive(&g_ModelDataLock_15FA44BC0);
        CheckData_1401EB950(reinterpret_cast<const u16*>(handles), 1);
        ReleaseSRWLockExclusive(&g_ModelDataLock_15FA44BC0);
    }
    if (model->flags & 1)
        return reinterpret_cast<byte*>(model->hardware) + 0x10;
    return nullptr;
}

// @decomp va=0x1401e6590 symbol=GetModelPhysicsGeometry_1401E6590 status=cleaned name=CMDLCache__GetPhysicsGeometry subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetModelPhysicsGeometry_1401E6590(void*, u16 handle)
{
    if (handle != u16(-1))
    {
        EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
        const ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
        LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
        if (const auto* geometry = model->reference->handles->geometry)
            return geometry->data;
    }
    return nullptr;
}

// @decomp va=0x1401e7c90 symbol=GetModelReferenceData_1401E7C90 status=cleaned name=CMDLCache::GetModelReferenceData subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetModelReferenceData_1401E7C90(void* cache, u16 handle)
{
    void* data = PrepareModel_1401E7900(cache, handle, nullptr);
    if (!data)
        return data;
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    const ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
    return model->reference->data;
}

// @decomp va=0x1401e5d50 symbol=ReleaseModelStream_1401E5D50 status=cleaned name=CMDLCache::ReleaseModelStream subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseModelStream_1401E5D50(void*, u16 handle)
{
    if (g_ModelCacheReady_165C4D15B)
    {
        EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
        ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
        LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
        g_StreamBackend_14D40B330->methods->release(g_StreamBackend_14D40B330, model->streamRequest);
        if (auto* hardware = model->hardware)
        {
            hardware->streamHandle = 0;
            hardware->streamCount = 0;
        }
    }
}

// @decomp va=0x1401e7200 symbol=CheckModelState_1401E7200 status=cleaned name=CMDLCache::CheckModelState subsys=engine_core
extern "C" DECOMP_NOINLINE bool CheckModelState_1401E7200(void*, u16 handle)
{
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    const ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
    if (const auto* reference = model->reference)
    {
        const u16 dataHandle = reference->handles->handle;
        AcquireSRWLockExclusive(&g_ModelDataLock_15FA44BC0);
        const bool ready = g_ModelStamps_1660AD180[dataHandle].state == 6;
        ReleaseSRWLockExclusive(&g_ModelDataLock_15FA44BC0);
        return ready;
    }
    return true;
}

