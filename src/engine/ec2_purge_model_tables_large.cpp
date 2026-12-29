// Source Engine engine: PurgeModelTables implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots0[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Storage
{
    void* data;
    size_t capacity;
    ptrdiff_t grow;
};
struct Tree
{
    void* compare;
    Storage nodes;
};
struct List
{
    Storage memory;
    size_t count;
};
struct Vector
{
    Storage memory;
    int count;
};
struct SymbolTable;
extern "C" List g_List_160686860;
extern "C" Tree g_Tree_160686828;
extern "C" Tree g_Tree_1606867F0;
extern "C" Tree g_Tree_160686760;
extern "C" SymbolTable g_Symbols_160686790;
extern "C" SymbolTable g_Symbols_160686700;
extern "C" SymbolTable g_Symbols_160686618;
extern "C" Vector g_Vector_1606865E8;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ClearTree_14026A680(Tree*);
extern "C" void ClearLookup_14026A4F0(Tree*);
extern "C" void ClearSymbols_1404800A0(SymbolTable*);

static FORCEINLINE void Purge(Storage& memory)
{
    if (memory.grow < 0)
        return;
    if (memory.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory.data);
        memory.data = nullptr;
    }
    memory.capacity = 0;
}
}

// @decomp va=0x1402451a0 symbol=PurgeModelTables_1402451A0 status=cleaned name=PurgeModelTables subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeModelTables_1402451A0()
{
    g_List_160686860.count = 0;
    Purge(g_List_160686860.memory);
    ClearTree_14026A680(&g_Tree_160686828);
    Purge(g_Tree_160686828.nodes);
    ClearTree_14026A680(&g_Tree_1606867F0);
    Purge(g_Tree_1606867F0.nodes);
    ClearSymbols_1404800A0(&g_Symbols_160686790);
    ClearLookup_14026A4F0(&g_Tree_160686760);
    Purge(g_Tree_160686760.nodes);
    ClearSymbols_1404800A0(&g_Symbols_160686700);
    ClearSymbols_1404800A0(&g_Symbols_160686618);
    g_Vector_1606865E8.count = 0;
    Purge(g_Vector_1606865E8.memory);
    Purge(g_Vector_1606865E8.memory);
}
