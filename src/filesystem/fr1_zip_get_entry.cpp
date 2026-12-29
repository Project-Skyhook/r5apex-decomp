// Source Engine filesystem: CZip::vfunc_4 (Zip_GetEntry) implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
union Lock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};

struct Symbols
{
    byte storage[0x60];
    Lock lock;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Entry
{
    u16 symbol;
    int size;
    void* data;
    u64 storage;
    int storedSize;
    u64 offset;
    u64 extra;
};

struct Node
{
    byte links[16];
    Entry entry;
};

struct Directory
{
    void* compare;
    Node* nodes;
};

struct Zip
{
    byte reserved[0x18];
    Directory directory;
};

struct ZipOutput
{
    byte reserved[0x29];
    u8 flags;
};

extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const char g_EmptyPath_141324120[];
extern "C" void InitSymbols_14047FDC0();
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" int ZipTree_Find_392850(void*, const Entry*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void CopyZipEntry_14047EC90(ZipOutput*, const void*, s64);
extern "C" void CopyZipText_1403909C0(const void*, int, ZipOutput*);

FORCEINLINE void FreeEntry(Entry& entry)
{
    void* data = entry.data;
    if (data)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            data = entry.data;
            _ReadWriteBarrier();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, data);
    }
}
}

// @decomp va=0x140392140 symbol=Zip_GetEntry_140392140 status=cleaned name=CZip::vfunc_4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Zip_GetEntry_140392140(Zip* zip, const char* name, bool asText, ZipOutput* out)
{
    char path[512];
    std::strncpy(path, name, sizeof(path));
    path[sizeof(path) - 1] = 0;
    NormalizeCase_1411C1878(path);

    Entry key;
    key.symbol = 0xffff;
    InitSymbol_14047FE40(&key.symbol, g_EmptyPath_141324120);
    key.size = 0;
    key.data = nullptr;
    key.storage = 0;
    key.storedSize = 0;
    key.offset = 0;
    key.extra = 0;

    InitSymbols_14047FDC0();
    Symbols* symbols = g_Symbols_14D40E7D0;
    Lock& lock = symbols->lock;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(symbols, &symbol, path);
    u16 value = symbol;
    lock.word = 0;
    key.symbol = value;

    int index = ZipTree_Find_392850(&zip->directory, &key);
    if (index == -1)
    {
        FreeEntry(key);
        return false;
    }

    Entry& entry = zip->directory.nodes[index].entry;
    if (asText)
    {
        out->flags = (out->flags & ~4) | 1;
        CopyZipText_1403909C0(entry.data, entry.size, out);
    }
    else
    {
        out->flags &= ~5;
        CopyZipEntry_14047EC90(out, entry.data, entry.size);
    }
    FreeEntry(key);
    return true;
}
