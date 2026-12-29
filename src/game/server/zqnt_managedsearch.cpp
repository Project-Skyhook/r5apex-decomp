#include "vscript/script_instance.h"

namespace ManagedArraySearch
{
using namespace ScriptBinding;
struct Handle;
struct Array { Handle* data; s64 capacity, growth; int count; };
struct Table { Array** data; s64 capacity, growth; int count; };
extern Table table_165C56A00;
struct Vector { float x, y, z; };
struct Entry { u8* entity; unsigned serial; u8 pad[36]; };
extern Entry slots_14241F1A8[];
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void Push_141065150(VM*, Value);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const Vector* Origin_140B38600(u8*);

static FORCEINLINE void Integer(const Value& arg, int& result)
{
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000004 ? static_cast<int>(arg.number) : arg.integer;
}

struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    u8* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = slots_14241F1A8[index()];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};
}
using namespace ManagedArraySearch;

// @decomp va=0x140e478e0 symbol=GetScriptManagedEntArrayWithinCenter_140E478E0 status=cleaned name=GetScriptManagedEntArrayWithinCenter subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetScriptManagedEntArrayWithinCenter_140E478E0(VM* vm)
{
    int team = -1, id = -1;
    Integer(vm->args[1], id);
    if (id <= 0 || id >= table_165C56A00.count)
    {
        Error_1408DDB70("GetScriptManagedEntArrayWithinCenter: Invalid array %d\n", id);
        return 0;
    }
    if (!table_165C56A00.data[id])
    {
        Error_1408DDB70("GetScriptManagedEntArrayWithinCenter: array %d does not exist", id);
        return 0;
    }

    Integer(vm->args[2], team);
    auto& point = vm->args[3];
    const Vector* center = point.type == 0x40000 ? reinterpret_cast<const Vector*>(reinterpret_cast<const byte*>(&point) + 4) : nullptr;
    auto& distance = vm->args[4];
    // The script caller must provide a numeric radius. There is no fallback value.
    float radius;
    if (distance.type & 0x04000000)
        radius = distance.type == 0x05000002 ? float(distance.integer) : distance.number;
    float squared = radius * radius;
    NewArray_141062040(vm, 0);
    Array* array = table_165C56A00.data[id];
    bool cleanup = false;
    int count = array->count;
    for (int i = 0; i < count; ++i)
    {
        u8* entity = array->data[i].get();
        if (!entity || entity[0x230] & 1)
        {
            cleanup = true;
            continue;
        }
        if (s64(team) != -1 && team == *reinterpret_cast<int*>(entity + 0x594))
            continue;
        if (radius > 0)
        {
            auto origin = Origin_140B38600(entity);
            float x = origin->x - center->x;
            float y = origin->y - center->y;
            float z = origin->z - center->z;
            if (x*x + y*y + z*z > squared)
                continue;
        }
        Push_141065150(vm, *GetInstance_140B5EB70(entity));
        Append_1410621F0(vm, -2);
    }
    if (!cleanup)
        return 1;

    for (int i = count - 1; i >= 0; --i)
    {
        u8* entity = array->data[i].get();
        if ((!entity || entity[0x230] & 1) && array->count > 0)
        {
            if (i != array->count - 1)
                array->data[i] = array->data[array->count - 1];
            --array->count;
        }
    }
    return 1;
}
