// Server script bindings for RandomInt and integer range sampling.
#include "vscript/script_instance.h"

namespace ServerRandom
{
using namespace ScriptBinding;
struct Message { u8 header[9]; char text[0x10f]; };

struct Stream
{
    struct Methods
    {
        void* reserved[3];
        int (*RandomInt)(Stream*, int, int);
    }* methods;
};

extern Stream g_random; // 0x14241d000
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" void ThrowError_1410651E0(VM*, const char*);
extern "C" void PushInteger_141061C70(VM*, int);

static FORCEINLINE int ReadInteger(const Value& arg)
{
    int value;
    if (arg.type & 0x04000000)
        value = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return value;
}
}

using namespace ServerRandom;

// @decomp va=0x140c80d70 symbol=SQ_RandomInt_140C80D70 status=cleaned name=SQ_RandomInt subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_RandomInt_140C80D70(VM* vm)
{
    int low = 0;
    int high = ReadInteger(vm->args[1]);
    int result;
    if (high < 1)
    {
        Message error;
        ThrowError_1410651E0(vm, Format_140222110(&error, "RandomInt: max value (%i) must be greater than 0", high)->text);
        result = -1;
    }
    else
    {
        PushInteger_141061C70(vm, g_random.methods->RandomInt(&g_random, low, high - 1));
        result = 1;
    }
    return Finish(vm, result);
}

// @decomp va=0x140c80e20 symbol=SQ_RandomIntRange_140C80E20 status=cleaned name=SQ_RandomIntRange subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_RandomIntRange_140C80E20(VM* vm)
{
    int low = ReadInteger(vm->args[1]);
    int high = ReadInteger(vm->args[2]);
    int result;
    if (high <= low)
    {
        Message error;
        ThrowError_1410651E0(vm, Format_140222110(&error, "RandomIntRange: min value (%i) must be less than max value (%i)", low, high)->text);
        result = -1;
    }
    else
    {
        PushInteger_141061C70(vm, g_random.methods->RandomInt(&g_random, low, high - 1));
        result = 1;
    }
    return Finish(vm, result);
}

// @decomp va=0x140c80f00 symbol=SQ_RandomIntRangeInclusive_140C80F00 status=cleaned name=SQ_RandomIntRangeInclusive subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_RandomIntRangeInclusive_140C80F00(VM* vm)
{
    int low = ReadInteger(vm->args[1]);
    int high = ReadInteger(vm->args[2]);
    int result;
    if (high < low)
    {
        Message error;
        ThrowError_1410651E0(vm, Format_140222110(&error, "RandomIntRangeInclusive: min value (%i) must be less than or equal to max value (%i)", low, high)->text);
        result = -1;
    }
    else
    {
        PushInteger_141061C70(vm, g_random.methods->RandomInt(&g_random, low, high));
        result = 1;
    }
    return Finish(vm, result);
}
