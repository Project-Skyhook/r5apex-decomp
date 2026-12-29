// Source Engine particles: SQArray_Remove implementation.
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

}

// @decomp va=0x140b1d920 symbol=SQArray_Remove_140B1D920 status=cleaned name=SQArray_Remove subsys=particles
extern "C" DECOMP_NOINLINE bool SQArray_Remove_140B1D920(SQArray* array, int index)
{
    Array& a = array->values;
    if (index < 0 || index >= int(a.size))
        return false;

    u32 i = index;
    Value& item = a.data[i];
    if ((item.type & 0x8000000u) && --item.object->refs == 0)
        item.object->Release();
    if (i < a.size - 1)
        std::memmove(a.data + i, a.data + (i + 1), sizeof(Value) * (a.size - i - 1));
    --a.size;
    return true;
}
