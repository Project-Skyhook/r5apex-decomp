// Server script random time setter helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptEntityTests
{
struct Value
{
    u32 type, extra;
    union { int integer; float number; void* object; };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
};

extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE int Finish(VM* vm, int result)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return result;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}
struct RandomMethods;
struct Random
{
    RandomMethods* methods;
};
struct RandomMethods
{
    void* reserved[2];
    float (*Range)(Random*, float, float);
};
struct Globals
{
    u8 reserved[16];
    float time;
};
extern "C" Random g_random_14241D000;
extern "C" Globals* g_globals_14D4EC368;
}
using namespace ScriptEntityTests;

// @decomp va=0x140c8d340 symbol=SQ_SetRandomTime_140C8D340 status=cleaned name=SQ_SetRandomTime subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetRandomTime_140C8D340(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    float delay = args[1].type == 0x5000004 ? args[1].number : static_cast<float>(args[1].integer);
    float scale = g_random_14241D000.methods->Range(&g_random_14241D000, 0.5f, 1.0f);
    *reinterpret_cast<float*>(receiver + 0x123c) = g_globals_14D4EC368->time + scale * delay;
    return Finish(vm, 0);
}
