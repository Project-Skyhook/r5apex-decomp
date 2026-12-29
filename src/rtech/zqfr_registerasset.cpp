// Register an asset type and reuse a dispatch queue with matching priority and worker mask.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AssetType
{
    u32 id, version;
    const char* name;
    void* load;
    void* unload;
    void* replace;
    void* patch;
    u32 headerSize, assetSize, alignment, state;
};
struct Registry
{
    AssetType types[64];
    byte gap[0xc98940 - 4096];
    byte queue[64];
    byte reserved[64];
    byte ids[4], priorities[4];
    u32 masks[4];
};
struct Queue
{
    void (*job)();
    void* context;
    void* callback;
    u64 size;
    const char* name;
    volatile int priority;
    u32 flags, reserved;
    byte active;
    byte pad[11];
    u64 limit;
    byte gap[56];
};
struct Worker
{
    byte reserved[8];
    s64 queues, enabled;
    byte rest[40];
};
extern "C" Registry g_PakRegistry_16723FB30;
extern "C" s64 g_Active_167EDD950;
extern "C" char g_Next_167EDD96C[];
extern "C" s64 g_Disabled_167F4C820;
extern "C" Queue g_Queues_167EE1E00[];
extern "C" u32 g_Count_167EDD940;
extern "C" Worker g_Workers_167F4CA38[];
extern "C" void Dispatch_14043D200();
}

// @decomp va=0x14043cab0 symbol=Pak_RegisterAsset_14043CAB0 status=cleaned name=Pak_RegisterAsset subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Pak_RegisterAsset_14043CAB0(u32 id, u32 version, const char* name, void* load,
    void* unload, void* replace, void* patch, u32 headerSize, u32 assetSize, u32 alignment, int priority, u32 mask)
{
    auto& registry = g_PakRegistry_16723FB30;
    unsigned index = (u64(id * 0x1020601u) >> 24) & 63;
    AssetType& type = registry.types[index];
    type.id = id;
    type.version = version;
    type.name = name;
    type.load = load;
    type.unload = unload;
    type.replace = replace;
    type.patch = patch;
    type.headerSize = headerSize;
    type.assetSize = assetSize;
    type.alignment = alignment;
    type.state = 2;

    byte queueId;
    if (load)
    {
        unsigned slot = 0;
        for (;; ++slot)
        {
            if (priority == registry.priorities[slot] && mask == registry.masks[slot])
            {
                queueId = registry.ids[slot];
                break;
            }
            if (!registry.ids[slot])
            {
                unsigned value = byte(_InterlockedExchangeAdd8(g_Next_167EDD96C + priority, 1));
                _InterlockedOr64(&g_Active_167EDD950, 1ULL << value);
                Queue& queue = g_Queues_167EE1E00[value];
                queue.job = Dispatch_14043D200;
                queue.context = nullptr;
                queue.callback = nullptr;
                queue.name = "PakDispatchLoad";
                queue.priority = priority;
                queue.flags = 0;
                queue.reserved = 0;
                queue.active = 0;
                queue.size = 0x20000;
                queue.limit = 0x400000;
                queueId = byte(value);
                const u64 bit = 1ULL << queueId;
                const u64 clear = ~bit;
                _ReadWriteBarrier();
                for (u64 i = 0; i < g_Count_167EDD940; ++i)
                {
                    Worker& worker = g_Workers_167F4CA38[i];
                    if (mask & (1u << i))
                    {
                        _InterlockedOr64(&worker.queues, bit);
                        _InterlockedOr64(&worker.enabled, bit);
                    }
                    else
                    {
                        _InterlockedAnd64(&worker.queues, clear);
                        _InterlockedAnd64(&worker.enabled, clear);
                    }
                }
                if (!priority)
                    _InterlockedAnd64(&g_Disabled_167F4C820, clear);
                registry.priorities[slot] = byte(priority);
                registry.masks[slot] = mask;
                registry.ids[slot] = queueId;
                break;
            }
        }
    }
    else
        queueId = 0;
    registry.queue[index] = queueId;
}
