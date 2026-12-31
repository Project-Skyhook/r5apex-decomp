// @decomp-flags /favor:AMD64
#include "tier0/pointer_bits.h"
#include "vscript/script_variant.h"

using namespace ScriptCallback;
extern "C" void* g_ScriptVM_14D4151F0;

// @decomp va=0x1407a7eb0 symbol=ScriptCallPair_1407A7EB0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptCallPair_1407A7EB0(void*, void* callback, void*, void*, int, void* first, void* second)
{
    Variant args[2];
    args[0].flags = 0;
    args[0].kind = 34;
    args[0].object = PointerOps::ThroughCarry(first);
    args[1].flags = 0;
    args[1].kind = 34;
    args[1].object = PointerOps::ThroughCarry(second);
    ScriptCall_141055BF0(g_ScriptVM_14D4151F0, callback, args, 2, nullptr, nullptr);
}
