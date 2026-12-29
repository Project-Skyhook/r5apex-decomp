// @decomp-ltcg
#include "tier1/utl_buffer_purge.h"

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
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static DECOMP_NOINLINE SymbolTable* SymbolTable_Init_14047FFF0(SymbolTable* table, int, u16 initial, bool insensitive)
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

using SmallTree = ContainerPurge::Tree<u16>;
extern "C" void ResetPanelMap_14052CF00(SmallTree*);
struct Font
{
    struct Methods
    {
        void* slots[6];
        void (*Destroy)(Font*, int);
    }* methods;
};
struct FontEntry
{
    u16 left, right, parent, color;
    void* name;
    Font* font;
};
extern "C" FontEntry* Links_14052F460(SmallTree*, u16);
static FORCEINLINE u16 First(SmallTree* tree, u16 i)
{
    while (Links_14052F460(tree, i)->left != 0xffff)
        i = Links_14052F460(tree, i)->left;
    return i;
}

static FORCEINLINE u16 Next(SmallTree* tree, u16 i)
{
    if (Links_14052F460(tree, i)->right != 0xffff)
        return First(tree, Links_14052F460(tree, i)->right);
    u16 parent = Links_14052F460(tree, i)->parent;
    while (Links_14052F460(tree, Links_14052F460(tree, i)->parent)->right == i)
    {
        i = parent;
        if (i == 0xffff)
            break;
        parent = Links_14052F460(tree, i)->parent;
    }
    return parent;
}

struct Symbols
{
    SymbolTable table;
    void* lock;
    static FORCEINLINE void* operator new(size_t bytes)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, bytes);
    }
    FORCEINLINE Symbols()
    {
        SymbolTable_Init_14047FFF0(&table, 0, 32, false);
        lock = nullptr;
    }
};
struct Surface
{
    struct Table
    {
        void* pad[104];
        int (*Count)(Surface*);
        void* (*Item)(Surface*, int);
        void* gap[3];
        void (*Remove)(Surface*, void*);
    }* methods;
    byte pad[16];
    SmallTree panels;
    byte gap[0xe8];
    u16* fonts;
    size_t capacity, grow;
    int count;
};
extern "C" byte fontManager_1641E62C0[];
extern "C" void Shutdown_140532A30(void*);
extern "C" bool initialized_1696CC5C9;
extern "C" bool active_16721506E;
extern "C" Symbols* symbols_14D40E7D0;
extern "C" const char* String_14033D690(Symbols*, const u16*);
extern "C" __declspec(dllimport) int RemoveFontResourceA(const char*);
extern "C" __declspec(dllimport) void* GetModuleHandleA(const char*);
extern "C" __declspec(dllimport) int UnregisterClassA(const char*, void*);
}

// @decomp va=0x1405140E0 symbol=Surface_Shutdown_1405140E0 status=cleaned name=vgui::Surface::Shutdown subsys=vgui_and_input
extern "C" void Surface_Shutdown_1405140E0(Surface* self)
{
    auto tree = &self->panels;
    for (int i = First(tree, tree->root); i != 0xffff; i = Next(tree, u16(i)))
    {
        auto font = static_cast<FontEntry*>(self->panels.memory.data)[u16(i)].font;
        if (font)
            font->methods->Destroy(font, 1);
    }
    ResetPanelMap_14052CF00(tree);
    Shutdown_140532A30(fontManager_1641E62C0);
    for (int i = 0; i < self->count; ++i)
    {
        auto symbol = self->fonts[i];
        if (!initialized_1696CC5C9)
        {
            symbols_14D40E7D0 = new Symbols;
            initialized_1696CC5C9 = true;
        }
        RemoveFontResourceA(String_14033D690(symbols_14D40E7D0, &symbol));
    }
    int& count = self->count;
    count = 0;
    active_16721506E = false;
    while (self->methods->Count(self))
        self->methods->Remove(self, self->methods->Item(self, 0));
    UnregisterClassA("Surface", GetModuleHandleA(nullptr));
}

extern "C" __declspec(dllexport) void WinSurface_InitFontSymbols(SymbolTable* table, u16 size, bool insensitive)
{
    SymbolTable_Init_14047FFF0(table, 0, size, insensitive);
}
