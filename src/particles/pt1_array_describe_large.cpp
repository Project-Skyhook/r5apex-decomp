// Source Engine particles: SQArray::Describe implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct SQArray
{
    byte reserved[0x38];
    SharedState* state;
    int context;
    Value* values;
    u32 count;
};
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" int DescribeValue_140B2BEE0(SharedState*, const Value*, char*, int, int, int);
}

// @decomp va=0x140b1d550 symbol=SQArray_Describe_140B1D550 status=cleaned name=SQArray::Describe subsys=particles
extern "C" DECOMP_NOINLINE int SQArray_Describe_140B1D550(SQArray* array, char* output,
    int size, int maxDepth, int depth)
{
    char* start = output;
    char* end = output + size;
    output += Format_14047CBE0(output, size, "[");
    const int nextDepth = depth + 1;
    if (nextDepth >= maxDepth && array->count)
        output += Format_14047CBE0(output, end - output, " ... /*%i*/]", array->count);
    else
    {
        for (int i = 0; i < int(array->count) && i < 3; ++i)
        {
            if (i > 0)
                output += Format_14047CBE0(output, end - output, ", ");
            output += DescribeValue_140B2BEE0(array->state, &array->values[u32(i)], output, int(end - output), maxDepth, nextDepth);
        }
        if (array->count > 3)
            output += Format_14047CBE0(output, end - output, " ... /*%i more*/]", array->count - 3);
        else
            output += Format_14047CBE0(output, end - output, "]");
    }
    return int(output - start);
}
