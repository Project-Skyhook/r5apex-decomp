// Source Engine codecs/miles: SQInstance::Describe implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct Class
{
    byte pad[0x60];
    int count;
    byte reserved[0x4c];
    Value name;
};

struct Instance
{
    byte pad[0x38];
    SharedState* state;
    void* delegate;
    Class* cls;
    byte reserved[0x18];
    Value values[1];
};

extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" int DescribeValue_140B2BEE0(SharedState*, Value*, char*, int, int, int);
}

// @decomp va=0x141067a90 symbol=Miles_DescribeInstance_141067A90 status=cleaned name=SQInstance::Describe subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_DescribeInstance_141067A90(Instance* inst, char* output, int size, int flags, int depth)
{
    char* start = output;
    char* end = output + size;
    if (!inst->cls)
        output += Format_14047CBE0(output, end - output, "/*instance of unknown class*/ []");
    else
    {
        if (inst->cls->name.type == 0x1000001)
            output += Format_14047CBE0(output, end - output, "/*instance of unnamed class*/ [");
        else
            output += Format_14047CBE0(output, end - output, "/*instance*/ %s [", inst->cls->name.stringObject + 64);
        for (int i = 0; i < inst->cls->count; ++i)
        {
            if (i > 0)
                output += Format_14047CBE0(output, end - output, ", ");
            output += DescribeValue_140B2BEE0(inst->state, &inst->values[i], output, int(end - output), flags, depth + 1);
        }
        output += Format_14047CBE0(output, end - output, "]");
    }
    return int(output - start);
}
