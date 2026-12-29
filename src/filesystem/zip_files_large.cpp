// Source Engine filesystem: CZip archive entry insertion and existence lookup.
#include "tier0/platform.h"
#include <stdio.h>
#include <intrin.h>
#include <cstring>

namespace ZipInput {
struct Zip {
    void* ops;
    u8 directory[16];
    u8 tree[1];
};
struct Allocator {
    virtual void reserved0() = 0;
    virtual void* allocate(size_t bytes) = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ZipAddData_140390B40(void*, const char*, void*, int, bool);

static inline Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}
using namespace ZipInput;

// @decomp va=0x140391f00 symbol=Zip_AddFile_391F00 status=cleaned name=CZip::AddFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Zip_AddFile_391F00(Zip* zip, const char* name, const char* path)
{
    FILE* file = fopen(path, "rb");
    if (file)
    {
        fseek(file, 0, SEEK_END);
        int size = ftell(file);
        fseek(file, 0, SEEK_SET);
        void* data = GetAllocator()->allocate(size + 1);
        fread(data, size, 1, file);
        fclose(file);
        ZipAddData_140390B40(zip->directory, name, data, size, false);
        GetAllocator()->free(data);
    }
}

namespace ZipInput {
union Lock {
    struct {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};
struct Symbols {
    u8 storage[96];
    Lock lock;
};
struct Entry {
    u16 symbol;
    int flags;
    void* data;
    u64 storage;
    int size;
    u64 offset;
    u64 extra;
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
}

// @decomp va=0x140392000 symbol=Zip_FileExists_392000 status=cleaned name=CZip::FileExists subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int Zip_FileExists_392000(Zip* zip, const char* name)
{
    char path[512];
    std::strncpy(path, name, sizeof(path));
    path[sizeof(path) - 1] = 0;
    NormalizeCase_1411C1878(path);

    Entry entry;
    entry.symbol = 0xffff;
    InitSymbol_14047FE40(&entry.symbol, g_EmptyPath_141324120);
    entry.flags = 0;
    entry.data = nullptr;
    entry.storage = 0;
    entry.size = 0;
    entry.offset = 0;
    entry.extra = 0;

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
    entry.symbol = value;

    bool found = ZipTree_Find_392850(zip->tree, &entry) != -1;
    if (entry.data)
        GetAllocator()->free(entry.data);
    return found;
}
