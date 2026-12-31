#include "tier0/pointer_bits.h"
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct NamedEntity
{
    byte reserved[0xb38];
    const char* name;
};
}

extern "C" void SQ_PushString(VM*, const char*, int);

static FORCEINLINE int Finish(VM* vm, int result)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return result;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x140f38350 size=144 symbol=SQ_GetEntityName_140F38350 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_GetEntityName_140F38350(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;

    VM* pushVm = PointerOps::ThroughCarry(vm);
    int length = _mm_cvtsi128_si32(_mm_cvtsi32_si128(-1));
    const char* name = PointerOps::ThroughSimd(static_cast<NamedEntity*>(receiver)->name);
    SQ_PushString(pushVm, name ? name : "", length);
    return Finish(vm, 1);
}
