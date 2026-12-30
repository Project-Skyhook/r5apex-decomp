#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct EntitySlot
{
    void* entity;
    u32 serial;
    byte pad[0x24];
};

extern "C" EntitySlot g_EntList_14241F1A8[];
extern "C" void* Server_GetActiveHandleEnt_140FD89F0(void*);

static FORCEINLINE void* ResolveHandle(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        EntitySlot& slot = g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}
}

// @decomp va=0x140e71000 size=172 symbol=SQ_IsHandle67D4State2_140E71000 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_IsHandle67D4State2_140E71000(VM* v)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(v, &ent))
        return -1;
    u8* e = reinterpret_cast<u8*>(ent);
    void* target = ResolveHandle(*reinterpret_cast<u32*>(e + 0x67d4));
    bool res = target && Server_GetActiveHandleEnt_140FD89F0(target) ? *reinterpret_cast<s32*>(e + 0x67e4) == 2 : false;
    SQ_PushBool_141061CD0(v, res);
    if (!v->shared->hasError)
        return 1;
    SQ_HandleError_141055B50(v->shared->errorHandler, v);
    return -1;
}
