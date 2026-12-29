// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqfr_createcolor.cpp ---
namespace src_m0 {
namespace
{
template<class T> struct Entries
{
    T* entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        u64 result;
        _addcarry_u64(0, grow - previous % grow, previous, &result);
        return result;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

template<class T> static FORCEINLINE void Grow(Entries<T>& list, s64 needed)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;

    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    Allocator* cached = g_Allocator_14D40B538;
    list.capacity = capacity;
    _ReadWriteBarrier();
    T* current = list.entries;

    if (current)
    {
        T* memory = current;
        long long size = capacity;
        Allocator* allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)cached)));
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.entries;
            g_Allocator_14D40B538 = allocator;
        }
        list.entries = (T*)allocator->Realloc(memory, size * sizeof(T));
    }
    else
    {
        unsigned long long size = capacity * sizeof(T);
        Allocator* allocator = cached;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.entries = (T*)allocator->Alloc(size);
    }
}

struct ColorLookup
{
    int id;
    void* texture;
    void* colors;
    bool active;
    float weight;
    bool enabled;
};

struct CorrectionSystem
{
    void* owner;
    Entries<ColorLookup*> list;

    FORCEINLINE ColorLookup* FindByHandle(int id)
    {
        int index = 0;
        if (list.count <= 0)
            return nullptr;
        s64 n = list.count;
        s64 i = 0;
        ColorLookup** cursor = list.entries;
        do
        {
            if ((*cursor)->id == id)
                return list.entries[index];
            ++index;
            ++i;
            ++cursor;
        } while (i < n);
        return nullptr;
    }
};

extern "C" void RefreshColorLookups_1403a8990(CorrectionSystem*);
extern "C" void ResetLookup_1403A9A10(CorrectionSystem*, int);
extern "C" void CreateColorCorrectionTexture_1403A7F30(ColorLookup*);
struct FileSystem
{
    struct Methods
    {
        void* pad[41];
        int (*Handle)(FileSystem*, const char*);
    }* methods;
};
extern "C" FileSystem* g_FileSystem_14D40B390;

static FORCEINLINE void* Allocate(size_t size)
{
    auto allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    return allocator->Alloc(size);
}
}

// @decomp va=0x1403a8ac0 symbol=CreateHandleAndAddLookup_1403A8AC0 status=cleaned name=CreateHandleAndAddLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CreateHandleAndAddLookup_1403A8AC0(CorrectionSystem* self, const char* path)
{
    auto fs = g_FileSystem_14D40B390;
    int id = fs->methods->Handle(fs, path);
    if (self->FindByHandle(id))
        return id;
    ColorLookup* item = static_cast<ColorLookup*>(Allocate(sizeof(ColorLookup)));
    if (item)
    {
        item->id = id;
        item->active = false;
        item->weight = 1.0f;
        item->enabled = true;
        item->colors = Allocate(0x18000);
        CreateColorCorrectionTexture_1403A7F30(item);
    }
    else
        item = nullptr;
    auto& list = self->list;
    int index = list.count;
    s64 needed = index + 1;
    if (needed - list.capacity > 0)
        Grow(list, needed);
    ++list.count;
    list.entries[index] = item;
    if (auto current = self->FindByHandle(id))
        current->active = true;

    ResetLookup_1403A9A10(self, id);
    if (auto current = self->FindByHandle(id))
    {
        current->active = false;
        using Reset = void (*)(void*, int, int, int);
        (*static_cast<Reset**>(current->texture))[17](current->texture, 0, 0, 0);
    }
    if (auto current = self->FindByHandle(id))
        if (1.0f > current->weight)
            current->weight = 1.0f;
    RefreshColorLookups_1403a8990(self);
    return id;
}
} // namespace src_m0

// --- Merged from zqfr_registerasset.cpp ---
namespace src_m1 {
// Register an asset type and reuse a dispatch queue with matching priority and worker mask.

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
} // namespace src_m1

// --- Merged from zqfr_track.cpp ---
namespace src_m2 {
// Insert an asset into the global registry and link duplicate assets in package order.

namespace
{
struct Factory { void* (*allocate)(Factory*, unsigned, unsigned); };
struct Type
{
    byte reserved[40];
    Factory* factory;
    unsigned header, size, alignment, state;
};
struct Asset { u64 key; unsigned first, count; void* object; void* data; };
struct Link { byte* header; unsigned next; int package; byte type; };
struct Package { byte reserved[0x98]; u64 order; byte tail[24]; };
struct Registry
{
    Type types[64];
    Asset assets[0x40000];
    Link links[0x20000];
    Package packages[512];
};
struct FreeList
{
    unsigned head, tail, stride, capacity;
    byte* data;
    unsigned count;
};
struct Index
{
    unsigned count, capacity;
    unsigned* entries;
    int* slots;
    unsigned head, end, current, slot; unsigned mask;
};
struct Pack { byte reserved[0x578]; unsigned handle; byte gap[12]; byte** pages; };
struct Descriptor { u64 key, reserved; unsigned page, offset; byte gap[0x34]; unsigned type; };
extern "C" Registry g_Registry_16723FB30;
extern "C" FreeList g_Free_167D40B30;
extern "C" Index g_Index_167D57B70;
extern "C" void Error_1401EAF50(int, const char*, ...);
extern "C" void Refresh_14043D350(unsigned);
extern "C" void Resolve_14043CDF0(Pack*, Descriptor*);

FORCEINLINE unsigned Reserve()
{
    auto& list = g_Free_167D40B30;
    unsigned long shift;
    unsigned bits = _BitScanReverse(&shift, list.capacity - 1) ? shift + 1 : 0;
    unsigned mask = (1u << (bits + 1)) - 1;
    unsigned head = list.head;
    if (head == list.capacity)
        return ~0u;
    unsigned next = *reinterpret_cast<unsigned*>(list.data + head * list.stride);
    unsigned id = head | (next & ~mask);
    list.head = next & mask;
    if (list.head == list.capacity)
        list.tail = list.capacity;
    ++list.count;
    return id;
}

FORCEINLINE unsigned Hash(u64 key)
{
    unsigned hash = _rotl(unsigned(key) * 0xcc9e2d51u, 15) * 0x1b873593u;
    hash = _rotl(hash, 13) * 5 + 0xe6546b64u;
    hash ^= _rotl(unsigned(key >> 32) * 0xcc9e2d51u, 15) * 0x1b873593u;
    hash = _rotl(hash, 13) * 5 + 0xe6546b64u;
    hash ^= 8;
    hash ^= hash >> 16;
    hash *= 0x85ebca6bu;
    hash ^= hash >> 13;
    hash *= 0xc2b2ae35u;
    return hash ^ (hash >> 16);
}

FORCEINLINE unsigned* Insert(void* object)
{
    auto& index = g_Index_167D57B70;
    unsigned hash = Hash(u64(object));
    unsigned* entries = index.entries;
    unsigned freeSlot = 0, mask = ~0u;
    for (;; ++hash)
    {
        _ReadBarrier();
        hash &= index.mask;
        int id = index.slots[hash];
        if (id >= 0)
        {
            unsigned* entry = entries + id;
            if (g_Registry_16723FB30.assets[*entry].object == object)
                return entry;
        }
        else
        {
            mask = (hash & mask) | freeSlot;
            _addcarry_u32(0, mask, 0, &freeSlot);
            if (id == -1)
                break;
            mask = 0;
        }
    }
    unsigned* entry = nullptr;
    if (index.count < index.capacity)
    {
        unsigned head = index.head;
        entry = index.entries + head;
        index.current = index.head;
        index.slot = mask;
        _ReadWriteBarrier();
        unsigned end = index.end;
        _addcarry_u32(0, end, 0, &end);
        if (head == end)
        {
            _addcarry_u32(0, head, 1, &index.head);
            index.end = end + 1;
        }
        else
            index.head = *entry;
    }
    return entry;
}
}

// @decomp va=0x14043d3c0 symbol=Pak_TrackAsset_14043D3C0 status=cleaned name=Pak_TrackAsset subsys=files_and_rpak
extern "C" DECOMP_NOINLINE unsigned Pak_TrackAsset_14043D3C0(Pack* pack, Descriptor* desc)
{
    auto& registry = g_Registry_16723FB30;
    u64 key = desc->key;
    unsigned slot = unsigned(key), available = 0x40000;
    unsigned id = Reserve();
    if (id == ~0u)
        Error_1401EAF50(5, "Tried to track more than %u assets across all types.\n", 0x20000);
    id &= 0x1ffff;
    Link& link = registry.links[id];
    link.header = pack->pages[desc->page] + desc->offset;
    link.next = ~0u;
    link.package = pack->handle & 511;
    link.type = (u64(desc->type * 0x1020601u) >> 24) & 63;
    for (;; ++slot)
    {
        slot &= 0x3ffff;
        u64 existing = registry.assets[slot].key;
        if (existing <= 1)
        {
            if (available == 0x40000)
                available = slot;
            if (existing == 1)
                continue;

            u64 position = u64(available) * sizeof(Asset);
            _addcarry_u64(0, position, 0, &position);

            reinterpret_cast<Asset*>(reinterpret_cast<byte*>(&registry) + position + sizeof(registry.types))->key = 2;
            Type& type = registry.types[link.type];
            void* object = type.factory->allocate(type.factory, type.size, type.alignment);
            _addcarry_u64(0, position, 0, &position);
            Asset& asset = *reinterpret_cast<Asset*>(reinterpret_cast<byte*>(&registry) + position + sizeof(registry.types));
            asset.first = id;
            asset.object = object;
            asset.count = 0;
            asset.data = nullptr;
            *Insert(object) = available;
            auto& index = g_Index_167D57B70;
            index.slots[index.slot] = index.current;
            ++index.count;
            return available;
        }
        else if (existing == key)
            break;
    }
    u64 order = registry.packages[pack->handle & 511].order;
    unsigned* prev = &registry.assets[slot].first;
    bool first = true;
    do
    {
        Link& current = registry.links[*prev];
        if (registry.packages[current.package].order <= order)
            break;
        first = false;
        prev = &current.next;
    } while (*prev != ~0u);
    link.next = *prev;
    *prev = id;
    if (first)
        Refresh_14043D350(slot);
    else
        Resolve_14043CDF0(pack, desc);
    return slot;
}
} // namespace src_m2
