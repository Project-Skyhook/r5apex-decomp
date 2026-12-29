// Installs method tables on the global touch, table, and link hash structures.
#include "tier0/platform.h"

namespace
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
}

struct EntryList
{
    void* entries;
    size_t capacity;
    size_t growth;
    int count;
};

extern "C" void OuterVectorRaw_ClearElements_1401D1990(EntryList*);
extern "C" void OuterVec_AddMultiple_1401D1BE0(EntryList*, int, int);

extern "C" byte g_TouchMethods_141456078;
extern "C" byte g_TableMethods_141459678;
extern "C" byte g_LinkMethods_141458A60;
struct TouchLink;
struct EntityLink;
struct ObjectLink;
template<class T>
static bool EqualKeys(const T* const& left, const T* const& right)
{
    return left == right;
}
template<class T>
static size_t HashKey(const T* const& key)
{
    return reinterpret_cast<size_t>(key) >> 10;
}

template<class T>
struct Table
{
    void* methods;
    EntryList blocks;
    bool (*volatile equal)(const T* const&, const T* const&);
    size_t (*volatile hash)(const T* const&);
    bool initialized;
    int indexMask;

    static FORCEINLINE void* operator new(size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }

    FORCEINLINE Table(void* vtable)
    {
        methods = vtable;
        EntryList* list = &blocks;
        list->entries = nullptr;
        list->capacity = 0;
        list->growth = 0;
        list->count = 0;
        equal = EqualKeys<T>;
        hash = HashKey<T>;
        OuterVectorRaw_ClearElements_1401D1990(list);
        OuterVec_AddMultiple_1401D1BE0(&blocks, blocks.count, 64);
        initialized = true;
        indexMask = 63;
    }
};
extern "C" Table<TouchLink>* g_Touch_142322CF0;
extern "C" Table<EntityLink>* g_Table_142322CE8;
extern "C" Table<ObjectLink>* g_Link_142322CF8;

template<class T>
static FORCEINLINE void Install(Table<T>*& slot, void* methods)
{
    Table<T>* table = new Table<T>(methods);
    slot = slot ? slot : table;
}
}

// @decomp va=0x14084c270 symbol=InitLinkTables_14084C270 status=cleaned name=InitLinkTables subsys=client_entities
extern "C" DECOMP_NOINLINE void InitLinkTables_14084C270()
{
    Install(g_Touch_142322CF0, &g_TouchMethods_141456078);
    Install(g_Table_142322CE8, &g_TableMethods_141459678);
    Install(g_Link_142322CF8, &g_LinkMethods_141458A60);
}
