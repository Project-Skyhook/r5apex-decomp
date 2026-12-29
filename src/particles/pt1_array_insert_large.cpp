// Source Engine particles: SQArray_Insert implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Array
{
    int context;
    Value* data;
    u32 size, capacity;
};
struct SQArray
{
    byte reserved[0x40];
    Array values;
};

extern "C" void Resize_140B241F0(Array*, int, const Value&);

static FORCEINLINE void Assign(Value& dest, const Value& src)
{
    if (src.type & 0x8000000)
        ++src.object->refs;
    if (dest.type & 0x8000000u)
    {
        RefCounted* old = dest.object;
        dest = src;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = src;
}

static FORCEINLINE void Insert(Array& a, u32 index, const Value& value)
{
    Value empty;
    empty.tag = 0x1000001;
    std::memset(&empty.object, 0, sizeof(empty.object));
    Resize_140B241F0(&a, a.size + 1, empty);
    for (u32 i = a.size - 1; i > index; --i)
        Assign(a.data[i], a.data[i - 1]);
    Assign(a.data[index], value);
}
}

// @decomp va=0x140b1d760 symbol=SQArray_Insert_140B1D760 status=cleaned name=SQArray_Insert subsys=particles
extern "C" DECOMP_NOINLINE bool SQArray_Insert_140B1D760(SQArray* array, int index, const Value& src)
{
    if (index < 0 || index > int(array->values.size))
        return false;
    Value copy = src;
    if (copy.type & 0x8000000)
        ++copy.object->refs;
    Insert(array->values, index, copy);
    if ((copy.type & 0x8000000) && --copy.object->refs == 0)
        copy.object->Release();
    return true;
}
