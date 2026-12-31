// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ManagedEntities
{
struct Handle { unsigned value; };
struct Entity { byte base[8]; Handle handle; };
struct EntityRef { Entity* value; };
struct Array
{
    Handle* data;
    s64 capacity, growth;
    int count;
    FORCEINLINE void Remove(int index)
    {
        if (count > 0)
        {
            if (index != count - 1)
                data[index] = data[count - 1];
            --count;
        }
    }
};
extern "C" Array** arrays_165C56A00;
extern "C" int count_165C56A18;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" int Find_140C7C040(Array*, const unsigned*);
extern "C" void Grow_1401E9C50(Array*, s64);

static FORCEINLINE void Add(Array* array, Handle handle)
{
    int index = array->count;
    s64 extra = s64(index + 1) - array->capacity;
    if (extra > 0)
        Grow_1401E9C50(array, extra);
    ++array->count;
    array->data[index] = handle;
}

}
using namespace ManagedEntities;

// @decomp va=0x140e47630 symbol=AddToScriptManagedEntArray_140E47630 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddToScriptManagedEntArray_140E47630(int id, EntityRef source)
{
    Entity* entity = source.value;
    if (id <= 0 || id >= count_165C56A18)
    {
        Error_1408DDB70("AddToScriptManagedEntArray: array %d is out of range", id);
        return;
    }
    Array* array = arrays_165C56A00[id];
    if (!array)
    {
        Error_1408DDB70("AddToScriptManagedEntArray: array %d does not exist", id);
        return;
    }
    if (!entity)
    {
        Error_1408DDB70("AddToScriptManagedEntArray: invalid entity");
        return;
    }
    const Handle handle = entity->handle;
    Add(array, handle);
}

// @decomp va=0x140e476f0 symbol=RemoveFromScriptManagedEntArray_140E476F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveFromScriptManagedEntArray_140E476F0(int id, EntityRef source)
{
    Entity* entity = source.value;
    if (id <= 0 || id >= count_165C56A18)
    {
        Error_1408DDB70("RemoveFromScriptManagedEntArray: array %d is out of range", id);
        return;
    }
    Array* array = arrays_165C56A00[id];
    if (!array)
    {
        Error_1408DDB70("RemoveFromScriptManagedEntArray: array %d does not exist", id);
        return;
    }
    if (!entity)
    {
        Error_1408DDB70("RemoveFromScriptManagedEntArray: invalid entity");
        return;
    }
    {
        unsigned handle = entity->handle.value;
        int index = Find_140C7C040(array, &handle);
        if (index != -1)
            array->Remove(index);
    }
}
