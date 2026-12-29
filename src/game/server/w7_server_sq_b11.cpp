// @decomp-flags /fp:precise
// Server-side Squirrel slot-index boolean query bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" const char g_ErrSlotAOutOfRange[];
extern "C" const char g_ErrSlotBOutOfRange[];
extern "C" const char g_ErrSlotCNegative[];

extern "C" bool Entity_CheckSlotA(void* ent, s32 slot);
extern "C" bool Entity_CheckSlotB(void* ent, s32 slot);
extern "C" bool Entity_CheckSlotC(void* ent, s32 slot);
extern "C" void ScriptLogWarning(const char* fmt, ...);

static FORCEINLINE s32 FinishOne(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Validates slot in [0, 2] and returns Entity_CheckSlotA(ent, slot) (or false with warning).
// @decomp va=0x140d20c00 symbol=SQ_Server_CheckSlotA status=cleaned name=SQ_Server_CheckSlotA subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_CheckSlotA(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (static_cast<u32>(slot) >= 3)
    {
        ScriptLogWarning(g_ErrSlotAOutOfRange);
        res = false;
    }
    else
    {
        res = Entity_CheckSlotA(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne(vm);
}

// Validates slot in [0, 2] and returns Entity_CheckSlotB(ent, slot) (or false with warning).
// @decomp va=0x140d20d40 symbol=SQ_Server_CheckSlotB status=cleaned name=SQ_Server_CheckSlotB subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_CheckSlotB(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (static_cast<u32>(slot) >= 3)
    {
        ScriptLogWarning(g_ErrSlotBOutOfRange);
        res = false;
    }
    else
    {
        res = Entity_CheckSlotB(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne(vm);
}

// Validates slot >= 0 and returns Entity_CheckSlotC(ent, slot) (or false with warning).
// @decomp va=0x140d1dea0 symbol=SQ_Server_CheckSlotC status=cleaned name=SQ_Server_CheckSlotC subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_CheckSlotC(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 slot = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    bool res;
    if (slot < 0)
    {
        ScriptLogWarning(g_ErrSlotCNegative);
        res = false;
    }
    else
    {
        res = Entity_CheckSlotC(raw, slot);
    }
    SQ_PushBool_141061CD0(vm, res);
    return FinishOne(vm);
}
