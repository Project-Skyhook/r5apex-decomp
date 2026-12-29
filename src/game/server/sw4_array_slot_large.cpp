// Server allocate array slot.
// @decomp-ltcg
#include "tier0/platform.h"

namespace ServerArrays
{
struct Array
{
    void* data;
    s64 capacity;
    s64 grow;
    int size;
};
struct Table
{
    Array** data;
    s64 capacity;
    s64 grow;
    int size;
};
extern Table table_165C56A00;
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    return allocator_14D40B538;
}

static DECOMP_NOINLINE void Grow_140E7D1F0(Table*, int count)
{
    Table& table = table_165C56A00;
    s64 required = table.size + count;
    if (required > table.capacity && table.grow >= 0)
    {
        s64 capacity = table.capacity;
        if (table.grow)
            capacity = ((required - 1) / table.grow + 1) * table.grow;
        else
        {
            if (!capacity)
                capacity = 4;
            while (capacity < required)
                capacity *= 2;
        }
        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        table.capacity = capacity;
        if (table.data)
            table.data = static_cast<Array**>(Memory()->Reallocate(table.data, table.capacity * sizeof(Array*)));
        else
            table.data = static_cast<Array**>(Memory()->Allocate(table.capacity * sizeof(Array*)));
    }
    table.size += count;
}

__declspec(dllexport) void GrowArrayTable(int count)
{
    Grow_140E7D1F0(&table_165C56A00, count);
}

static FORCEINLINE int Append(Array* array)
{
    int index = table_165C56A00.size;
    Grow_140E7D1F0(&table_165C56A00, 1);
    table_165C56A00.data[index] = array;
    return index;
}

static FORCEINLINE Array* CreateArray()
{
    auto array = static_cast<Array*>(Memory()->Allocate(sizeof(Array)));
    if (array)
    {
        array->data = nullptr;
        array->capacity = 0;
        array->grow = 0;
        array->size = 0;
        return array;
    }
    return nullptr;
}
}
using namespace ServerArrays;

// @decomp va=0x140e47410 symbol=AllocateArraySlot_140E47410 status=cleaned name=AllocateArraySlot subsys=server_and_world
extern "C" DECOMP_NOINLINE int AllocateArraySlot_140E47410()
{
    if (!table_165C56A00.size)
        Append(CreateArray());
    for (int i = 1; i < table_165C56A00.size; ++i)
    {
        if (table_165C56A00.data[i])
            continue;
        else
        {
            table_165C56A00.data[i] = CreateArray();
            return i;
        }
    }
    return Append(CreateArray());
}
