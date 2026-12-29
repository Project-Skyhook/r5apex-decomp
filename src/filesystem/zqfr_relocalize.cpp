// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SymbolNode
{
    u16 left, right, parent, tag;
    unsigned stringIndex;
};
struct SymbolTable
{
    void* compare;
    SymbolNode* nodes;
    size_t capacity, growSize;
    u16 root, count, firstFree, lastAlloc;
    SymbolNode* elements;
    bool insensitive;
    u16 currentPool;
    void* poolBase;
    void** pools;
    size_t poolCapacity, poolGrow;
    int poolCount;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* pad[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// The local symbol table helpers preserve the calling conventions selected by LTCG.
extern "C" {
static DECOMP_NOINLINE SymbolTable* Init_14047FFF0(SymbolTable* table, int, u16 initial, bool insensitive)
{
    table->nodes = nullptr;
    table->capacity = initial;
    table->growSize = 0;
    if (table->capacity)
    {
        size_t bytes = table->capacity * sizeof(SymbolNode);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        table->nodes = static_cast<SymbolNode*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, bytes));
    }
    table->root = 0xffff;
    table->count = 0;
    table->firstFree = 0xffff;
    table->lastAlloc = 0xffff;
    table->elements = table->nodes;
    table->insensitive = insensitive;
    table->currentPool = 0;
    table->poolBase = nullptr;
    table->pools = nullptr;
    table->poolCapacity = 0;
    table->poolGrow = 8;
    table->poolCount = 0;
    return table;
}
}

extern "C" __declspec(dllexport) SymbolTable* CreateLanguageSymbols(SymbolTable* table, u16 capacity, bool insensitive)
{
    return Init_14047FFF0(table, 0, capacity, insensitive);
}

namespace
{
static FORCEINLINE Allocator* Memory()
{
    auto* memory = g_Allocator_14D40B538;
    if (!memory)
        g_Allocator_14D40B538 = memory = CreateAllocator_140462930();
    return memory;
}

struct File
{
    u16 name, path;
    byte fallback, loaded;
    File() : name(0xffff), path(0xffff) {}
    static FORCEINLINE void* operator new[](size_t size) noexcept
    {
        auto* alloc = Memory();
        return alloc->methods->Alloc(alloc, size);
    }
    static FORCEINLINE void operator delete[](void* block)
    {
        auto* alloc = Memory();
        alloc->methods->Free(alloc, block);
    }
};

struct Localize
{
    byte pad[0x48];
    byte tokens[0x50];
    int count;
    byte pad2[0x1c];
    int values;
    byte pad3[4];
    File* files;
    byte pad4[0x10];
    int fileCount;
};

struct Symbols : SymbolTable
{
    union { u64 lock; volatile long state; };
    static FORCEINLINE void* operator new(size_t size) noexcept
    {
        auto* alloc = Memory();
        return alloc->methods->Alloc(alloc, size);
    }
    Symbols()
    {
        Init_14047FFF0(this, 0, 32, false);
        lock = 0;
    }
};

static_assert(sizeof(Symbols) == 0x68, "Locked symbol table size");
static_assert(sizeof(File) == 6, "Localization file record size");

extern "C" {
extern Symbols* g_Symbols_14D40E7D0;
extern bool g_Initialized_1696CC5C9;
void WaitForRead_1404631F0(void*);
extern const char g_EmptyName_141324120[];
static DECOMP_NOINLINE const char* String_14033D690(Symbols* table, const u16* symbol)
{
    long count;
    if ((table->state & 0x10000) ||
        (count = static_cast<u16>(table->state), _InterlockedCompareExchange(&table->state, count + 1, count) != count))
        WaitForRead_1404631F0(&table->lock);
    const u16 index = *symbol;
    const char* name;
    if (index == 0xffff)
        name = g_EmptyName_141324120;
    else
    {
        u32 offset = table->nodes[index].stringIndex;
        name = static_cast<const char*>(table->pools[u16(offset)]) + 0x12 + (offset >> 16);
    }
    _InterlockedDecrement(&table->state);
    return name;
}
void ClearTokens_1403A6990(void*);
void AddFile_1403A4830(Localize*, const char*, const char*);
}

static FORCEINLINE const char* Text(u16& index, u16 symbol)
{
    index = symbol;
    if (!g_Initialized_1696CC5C9)
    {
        g_Symbols_14D40E7D0 = new Symbols;
        g_Initialized_1696CC5C9 = true;
    }
    return String_14033D690(g_Symbols_14D40E7D0, &index);
}
extern "C" __declspec(dllexport) const char* GetLocalizationSymbol(Symbols* table, const u16* index)
{
    return String_14033D690(table, index);
}
}

// @decomp va=0x1403a5380 symbol=Localize_ReloadFiles_1403A5380 status=cleaned name=Localize_ReloadFiles subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Localize_ReloadFiles_1403A5380(Localize* self)
{
    ptrdiff_t count = self->fileCount;
    auto* files = new File[count];
    for (ptrdiff_t i = 0; i < count; ++i)
    {
        u64 addr;
        _addcarry_u64(0, i * sizeof(File), reinterpret_cast<u64>(self->files), &addr);
        const File& src = *reinterpret_cast<const File*>(addr);
        files[i].name = src.name;
        files[i].path = src.path;
        files[i].fallback = src.fallback;
        files[i].loaded = src.loaded;
    }
    ClearTokens_1403A6990(self->tokens);
    self->count = 0;
    self->values = 0;
    self->fileCount = 0;
    if (count > 0)
    {
        ptrdiff_t i = 0;
        do
        {
            u16 symbol;
            auto* path = *Text(symbol, files[i].path) ? Text(symbol, files[i].path) : nullptr;
            AddFile_1403A4830(self, Text(symbol, files[i].name), path);
        } while (++i < count);
    }
    delete[] files;
}
