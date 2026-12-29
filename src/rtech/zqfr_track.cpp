// Insert an asset into the global registry and link duplicate assets in package order.
#include "tier0/platform.h"
#include <intrin.h>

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
