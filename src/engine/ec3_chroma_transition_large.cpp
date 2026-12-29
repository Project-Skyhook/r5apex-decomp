// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine engine: Chroma_PlayTransition implementation.
#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::Value;

struct State
{
    byte pad[0x54];
    int base;
    Value* args;
    byte gap[0x18];
    unsigned top;
    byte reserved[12];
    Value* stack;
};
struct Track
{
    int count;
    float length;
    byte data[16];
};
extern "C" Track g_Loops_16709DDE0[];
extern "C" Track g_Transitions_16709DF20[];
extern "C" Track g_Waves_1670A23F0[];
extern "C" bool ReadColors_1402B66A0(State*, void*);
extern "C" void QueueChromaEvent_1402B65B0(void*, void*, const void* __restrict, float, float);
extern "C" void QueueChromaEvent_1402B64C0(void*, void*, const void* __restrict, float, float);
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE int Integer(const Value& v)
{
    return v.type == 0x5000002 ? v.integer : int(v.number);
}
static FORCEINLINE float Number(const Value& v)
{
    return v.type == 0x5000004 ? v.number : float(v.integer);
}
static FORCEINLINE void PushColors(State* vm)
{
    Value& src = vm->args[3];
    Value& dst = vm->stack[vm->top++];
    if (src.type & 0x08000000)
        ++src.object->refs;
    ScriptNumeric::ReplaceSlot(dst, src);
}
}

// @decomp va=0x1402b6c50 symbol=Chroma_PlayTransition status=cleaned name=Chroma_PlayTransition subsys=engine_core
extern "C" DECOMP_NOINLINE int Chroma_PlayTransition(State* vm)
{
    int loop = Integer(vm->args[1]);
    if (loop < 0 || loop > 13)
    {
        ScriptError_1408DDB70("Invalid chroma anim index %i. Must be one of CHROMALOOP_* constants", loop);
        return -1;
    }
    int transition = Integer(vm->args[2]);
    if (transition < 0 || transition > 10)
    {
        ScriptError_1408DDB70("Invalid chroma transition anim index %i. Must be one of CHROMATRANS_* constants", transition);
        return -1;
    }
    float duration = Number(vm->args[4]);
    float speed = duration == 0 ? 1.0f : g_Transitions_16709DF20[transition].length / duration;
    float scale = int(vm->top - vm->base) >= 6 ? Number(vm->args[5]) : 1.0f;
    PushColors(vm);
    unsigned colors[256];
    if (!ReadColors_1402B66A0(vm, colors))
        return -1;
    QueueChromaEvent_1402B64C0(&g_Loops_16709DDE0[loop], duration == 0 ? nullptr : &g_Transitions_16709DF20[transition], colors, scale, speed);
    return 0;
}
