// Source Engine tier1: CUtlSymbolTable initialization with configurable capacity and case sensitivity.
#include "tier0/platform.h"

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
    bool volatile insensitive;
    u16 currentPool;
    void* poolBase;
    void** volatile pools;
    size_t poolCapacity, poolGrow;
    int volatile poolCount;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x14047fff0 symbol=SymbolTable_Init_14047FFF0 status=cleaned name=SymbolTable_Init subsys=engine_core
extern "C" DECOMP_NOINLINE SymbolTable* SymbolTable_Init_14047FFF0(SymbolTable* table, int, u16 initial, bool insensitive)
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
