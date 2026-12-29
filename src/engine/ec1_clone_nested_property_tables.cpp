// @decomp-ltcg
// Source Engine engine: CloneNestedPropertyTables implementation.
#include <intrin.h>
#include <new>
#include "tier0/platform.h"

namespace
{
struct Property;
struct PropertyTable;
struct TableLayout
{
    int index;
    int reserved;
    Property** properties;
    int count;
    byte reserved1[0x4a4];
};

struct TableData
{
    TableLayout layout;
    int flags;
    u64 query;
    u64 context;
    bool flag0;
    bool flag1;
};

struct PropertyTable
{
    TableData data;
    const PropertyTable* origin;

    explicit FORCEINLINE PropertyTable(const PropertyTable* source)
    {
        data.layout.properties = nullptr;
        data.layout.index = -1;
        data.layout.count = 0;
        data.query = 0;
        data.context = 0;
        data.flag0 = false;
        data.flag1 = false;
        data.flags = 0;
        origin = source;
    }
};

struct Property
{
    int type;
    byte reserved0[0x1c];
    PropertyTable* child;
    byte reserved1[0x30];
    int index;
    unsigned state;
    u64 reserved2;

    FORCEINLINE Property();
};
static_assert(sizeof(Property) == 0x68, "Property size");
static_assert(sizeof(TableLayout) == 0x4b8, "Property table layout");
static_assert(sizeof(PropertyTable) == 0x4e0, "Property table size");

struct Allocator;
struct AllocatorMethods
{
    void* unused;
    void* (*Allocate)(Allocator*, size_t);
};
struct Allocator
{
    AllocatorMethods* methods;
};
extern "C" unsigned g_PropertyBytes_14D412770;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Copy_14119E100(void*, const void*, size_t);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator->methods->Allocate(allocator, size);
}

FORCEINLINE Property::Property()
{
    Clear_14119FFD0(this, 0, sizeof(Property));
    state = 1;
    index = -1;
}

struct PropertyArrayAllocation {};

}

FORCEINLINE void* operator new(size_t bytes, PropertyArrayAllocation) noexcept
{
    return Allocate(bytes);
}

FORCEINLINE void* operator new[](size_t bytes, PropertyArrayAllocation)
{
    return Allocate(bytes);
}

namespace
{
static FORCEINLINE PropertyTable* CloneTable(const PropertyTable* source)
{
    auto* clone = new (PropertyArrayAllocation{}) PropertyTable(source);
    if (clone)
    {
        clone->data = source->data;
        const int count = clone->data.layout.count;
        const int bytes = count * sizeof(Property*);
        g_PropertyBytes_14D412770 += sizeof(PropertyTable) + bytes;
        clone->data.layout.properties = new (PropertyArrayAllocation{}) Property*[count];
        Copy_14119E100(clone->data.layout.properties, source->data.layout.properties, bytes);
        clone->data.layout.index = -1;
    }
    return clone;
}
}

// @decomp va=0x14021a850 symbol=CloneNestedPropertyTables_14021A850 status=cleaned name=CloneNestedPropertyTables subsys=engine_core
extern "C" DECOMP_NOINLINE int CloneNestedPropertyTables_14021A850(PropertyTable* table, int index)
{
    table->data.layout.index = index;
    for (int i = 0; i < table->data.layout.count; ++i)
    {
        const Property* oldProperty = table->data.layout.properties[i];
        if (oldProperty->type != 10)
            continue;

        PropertyTable* child = CloneTable(oldProperty->child);
        g_PropertyBytes_14D412770 += sizeof(Property);
        auto* clone = new (PropertyArrayAllocation{}) Property;
        *clone = *oldProperty;
        table->data.layout.properties[i] = clone;
        clone->child = child;
        index = CloneNestedPropertyTables_14021A850(child, index + 1);
    }
    return index;
}







