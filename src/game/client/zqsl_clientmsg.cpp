#include <intrin.h>
#include <string.h>
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}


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
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// The local symbol table helpers preserve the calling conventions selected by LTCG.
extern "C" {
SymbolTable* SymbolTable_Init_14047FFF0(SymbolTable*, int, u16, bool);
static DECOMP_NOINLINE SymbolTable* Init_14047FFF0(SymbolTable* table, int, u16 initial, bool insensitive)
{
    return SymbolTable_Init_14047FFF0(table, 0, initial, insensitive);
}
}

extern "C" __declspec(dllexport) SymbolTable* CreateClientSymbols(SymbolTable* table, u16 capacity, bool insensitive)
{
    return Init_14047FFF0(table, 0, capacity, insensitive);
}

namespace
{
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}


struct Handler
{
    const char* name;
    void (*invoke)(void*);
    Handler* next;
};
struct Registry
{
    Handler** data;
    s64 capacity, grow;
    int count;
    SymbolTable table;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nAllocationCount = prior - prior % nGrowSize + nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 4;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Handler**& storage = data;
        if (storage)
            data = static_cast<Handler**>(Memory()->Reallocate(storage, capacity * sizeof(Handler*)));
        else
        {
            size_t bytes = nNew * sizeof(Handler*);
            data = static_cast<Handler**>(Memory()->Allocate(bytes));
        }
    }
};

extern "C"
{
    extern Registry g_Registry_1428665C0;
    extern Handler* g_Handlers_14D415138;
    extern bool g_Ready_1696DDA52;
    u16* Find_140480190(SymbolTable*, u16*, const char*);
    u16* Add_140480280(SymbolTable*, u16*, const char*);
    void Cleanup_141220D00();
    int AtExit_14117FCD8(void (*)());
}
struct Init
{
    Init()
    {
        Init_14047FFF0(&g_Registry_1428665C0.table, 0, 32, true);
        AtExit_14117FCD8(Cleanup_141220D00);
    }
};
}

// @decomp va=0x1406d18b0 symbol=DispatchMessage_1406D18B0 status=cleaned name=DispatchClientMessage subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchMessage_1406D18B0(const char* name, void* payload)
{
    static Init init;
    Registry& registry = g_Registry_1428665C0;
    if (!g_Ready_1696DDA52)
    {
        for (Handler* h = g_Handlers_14D415138; h; h = h->next)
        {
            u16 found;
            if (*Find_140480190(&registry.table, &found, h->name) != 0xffff)
                continue;
            u16 result;
            Add_140480280(&registry.table, &result, h->name);
            int index = result;
            if (registry.count <= index)
            {
                int target = index + 1;
                if (registry.count < target)
                {
                    int old = registry.count;
                    int add = target - _mm_cvtsi128_si32(_mm_cvtsi32_si128(old));
                    if (add)
                    {
                        unsigned sum;
                        _addcarry_u32(0, add, old, &sum);
                        int total = int(sum);
                        s64 increase = total - registry.capacity;
                        if (increase > 0)
                            registry.EnsureCapacity(registry.capacity + increase);
                        registry.count += add;
                        unsigned tail;
                        _subborrow_u32(0, registry.count, old, &tail);
                        s64 move = int(tail) - add;
                        if (move > 0 && add > 0)
                            memmove(registry.data + total, registry.data + old, move * sizeof(Handler*));
                    }
                }
            }
            registry.data[index] = h;
        }
        g_Ready_1696DDA52 = true;
    }
    u16 index;
    {
        u16 result;
        index = *Find_140480190(&registry.table, &result, name);
    }
    if (index != 0xffff)
        registry.data[index]->invoke(payload);
}
