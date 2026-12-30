#include "tier0/platform.h"
#include "vscript/script_reference.h"

namespace
{
using namespace ScriptNumeric;

}

// @decomp va=0x1405a8fb0 symbol=Physics_PushObjectOrNull status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void Physics_PushObjectOrNull(VM* vm, const Value* receiver)
{
    if (!receiver)
    {
        PushReference(vm, g_Null_142348B20);
        return;
    }
    PushReferenceCopy(vm, *receiver);
}
