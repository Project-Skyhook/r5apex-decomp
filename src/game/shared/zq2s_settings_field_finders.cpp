// Register settings field finders and check that their assets are loaded.
#include "tier0/platform.h"
#include <intrin.h>

namespace SettingsFieldFinder
{
struct Finder { const char* name; };
struct FinderList
{
    Finder** entries;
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
extern "C" FinderList g_Finders_165E4A5F0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(FinderList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<Finder**>(Memory()->Realloc(list.entries, list.capacity * sizeof(Finder*)));
    else
    {
        size_t bytes = list.capacity * sizeof(Finder*);
        list.entries = static_cast<Finder**>(Memory()->Alloc(bytes));
    }
}

static FORCEINLINE void Append(FinderList& list, Finder* finder)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = finder;
}

struct Slot
{
    u64 key;
    u64 reserved;
    void* asset;
    u64 pad;
};
struct Registry
{
    byte pad[0x1000];
    Slot entries[0x40000];
};
struct Record
{
    void* owner;
    Finder* finder;
    byte pad[0x18];
};
extern "C" Registry g_Registry_16723FB30;
extern "C" Record g_Records_14D4ED1F0[64];
extern "C" byte g_Lock_165E4A5C8[];
extern "C" void (*Lock_1412969C0)(void*);
extern "C" void (*Unlock_1412969B0)(void*);
extern "C" u64 HashAligned_14046CD60(const char*);
extern "C" u64 HashUnaligned_14046CD70(const char*);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE void* FindAsset(const char* name)
{
    auto hash = (size_t(name) & 3) ? HashUnaligned_14046CD70 : HashAligned_14046CD60;
    u64 key = hash(name);
    if (!key)
        return nullptr;
    u32 index = u32(key) & 0x3ffff;
    // Keep a separate cursor for linear probing after the initial lookup.
    u32 pos;
    _addcarry_u32(0, index, 0, &pos);
    u64 current = g_Registry_16723FB30.entries[index].key;
    index = pos;
    while (current != key)
    {
        if (!current)
            return nullptr;
        _addcarry_u32(0, index, 1, &index);
        index &= 0x3ffff;
        current = g_Registry_16723FB30.entries[index].key;
    }
    return g_Registry_16723FB30.entries[index].asset;
}

// @decomp va=0x140fb2f10 symbol=RegisterFinders_140FB2F10 status=cleaned name=RegisterFinders subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RegisterFinders_140FB2F10()
{
    Lock_1412969C0(g_Lock_165E4A5C8);
    Record* next = g_Records_14D4ED1F0;
    for (size_t n = 0; n < 64; ++n, ++next)
    {
        Record& record = *next;
        if (!record.owner)
            continue;
        Append(g_Finders_165E4A5F0, record.finder);
        if (!FindAsset(record.finder->name))
            Error_140464C60("Failed to load \"%s\" (requested by a SettingsFieldFinder)", record.finder->name);
    }
    Unlock_1412969B0(g_Lock_165E4A5C8);
}
}
