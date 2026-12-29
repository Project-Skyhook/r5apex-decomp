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
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
}

struct EntryList
{
    void* entries;
    size_t capacity;
    size_t growth;
    int count;
};

extern "C" void OuterVectorRaw_ClearElements(EntryList*);
extern "C" void OuterVec_AddMultiple_1401D1BE0(EntryList*, int, int);

extern "C" byte g_TouchMethods_1414EAA40;
extern "C" byte g_TableMethods_1414EFA28;
extern "C" byte g_LinkMethods_1414F0428;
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
        OuterVectorRaw_ClearElements(list);
        OuterVec_AddMultiple_1401D1BE0(&blocks, blocks.count, 64);
        initialized = true;
        indexMask = 63;
    }
};
extern "C" Table<TouchLink>* g_Touch_14238DC90;
extern "C" Table<EntityLink>* g_Table_14238DC88;
extern "C" Table<ObjectLink>* g_Link_14238DC98;

template<class T>
static FORCEINLINE void Install(Table<T>*& slot, void* methods)
{
    Table<T>* table = new Table<T>(methods);
    slot = slot ? slot : table;
}
}

// @decomp va=0x140bcbf90 symbol=InitLinkTables_140BCBF90 status=cleaned name=InitLinkTables subsys=particles
extern "C" DECOMP_NOINLINE void InitLinkTables_140BCBF90()
{
    Install(g_Touch_14238DC90, &g_TouchMethods_1414EAA40);
    Install(g_Table_14238DC88, &g_TableMethods_1414EFA28);
    Install(g_Link_14238DC98, &g_LinkMethods_1414F0428);
}
