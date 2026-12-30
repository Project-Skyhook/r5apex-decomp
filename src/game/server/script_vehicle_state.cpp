#include <intrin.h>
#include "vscript/script_numeric.h"
#include "vscript/native_calls.h"
#include "game/server/entity_handle_resolve.h"

using namespace ScriptNumeric;

// @decomp va=0x140e71110 size=148 symbol=SQ_HasVehicleFlag6844_140E71110 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_HasVehicleFlag6844_140E71110(VM* v)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(v, &ent))
        return -1;
    u8* e = reinterpret_cast<u8*>(ent);
    void* target = ServerHandles::ResolveHandle(*reinterpret_cast<u32*>(e + 0x67d4));
    bool res = target ? *reinterpret_cast<bool*>(e + 0x6844) : false;
    ScriptNative::PushBool(v, res);
    if (!v->shared->hasError)
        return 1;
    ScriptNative::PopPendingError(v->shared->errorHandler, v);
    return -1;
}
