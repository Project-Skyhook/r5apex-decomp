// Source Engine engine: Chroma_PlayWave implementation.
#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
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

// @decomp va=0x1402b6e70 symbol=Chroma_PlayWave status=cleaned name=Chroma_PlayWave subsys=engine_core
extern "C" DECOMP_NOINLINE int Chroma_PlayWave(State* vm)
{
    const auto* args = vm->args;
    int loop;
    _addcarry_u32(0, Integer(args[1]), 0, reinterpret_cast<unsigned*>(&loop));
    if (loop < 0 || loop > 13)
    {
        ScriptError_1408DDB70("Invalid chroma anim index %i. Must be one of CHROMALOOP_* constants", loop);
        return -1;
    }
    int wave;
    _addcarry_u32(0, Integer(args[2]), 0, reinterpret_cast<unsigned*>(&wave));
    if (wave < 0 || wave > 8)
    {
        ScriptError_1408DDB70("Invalid chroma alpha anim index %i. Must be one of CHROMAWAVE_* constants", wave);
        return -1;
    }
    float duration = Number(args[4]);
    float speed = duration == 0 ? 1.0f : g_Waves_1670A23F0[wave].length / duration;
    float scale = int(vm->top - vm->base) >= 6 ? Number(args[5]) : 1.0f;
    PushColors(vm);
    unsigned colors[256];
    if (!ReadColors_1402B66A0(vm, colors))
        return -1;
    QueueChromaEvent_1402B65B0(&g_Loops_16709DDE0[loop], &g_Waves_1670A23F0[wave], colors, scale, speed);
    return 0;
}
