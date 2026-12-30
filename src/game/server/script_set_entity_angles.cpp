#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"
#include <intrin.h>

#include "vscript/script_instance.h"
#include "vscript/native_calls.h"

using namespace ScriptBinding;
extern "C" void SetEntAngles_140DB85C0(void*, const Vector*);

// @decomp va=0x140e7a4f0 size=122 symbol=SQ_SetEntAngles_140E7A4F0 status=cleaned name=SQ_SetEntAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetEntAngles_140E7A4F0(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    const float* p = reinterpret_cast<const float*>(reinterpret_cast<const byte*>(vm->args) + 0x14);
    Vector v;
    float x = p[0];
    float y = p[1];
    v.x = x;
    float z = PointerOps::ThroughCarry(p)[2];
    v.z = z;
    v.y = y;
    SetEntAngles_140DB85C0(ent, &v);
    auto* s = vm->shared;
    if (s->hasError == 0)
        return 0;
    ScriptNative::PopPendingError(s->errorHandler, vm);
    return -1;
}
