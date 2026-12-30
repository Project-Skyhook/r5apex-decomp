#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;

extern "C" void Hud_Animate_14097E7E0(const Value*, const char*, float, float, float);

static FORCEINLINE float AsFloat(const Value& v)
{
    return (v.type == 0x05000004u) ? v.number : static_cast<float>(v.integer);
}

// @decomp va=0x1409bda20 size=192 symbol=HudScript_Animate_1409BDA20 status=cleaned name=HudScript_Animate subsys=hud_and_rui
extern "C" DECOMP_NOINLINE s32 HudScript_Animate_1409BDA20(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    float f3 = AsFloat(args[5]);
    float f2 = AsFloat(args[4]);
    float f1 = AsFloat(args[3]);
    const Value* pInput = first.type == 0x01000001u ? nullptr : &first;
    u64 pBits;
    _addcarry_u64(0, reinterpret_cast<u64>(pInput), 0, &pBits);
    const Value* p = reinterpret_cast<const Value*>(pBits);
    const char* name = args[2].stringObject + 0x40;
    Hud_Animate_14097E7E0(p, name, f1, f2, f3);
    return Finish(vm, 0);
}
