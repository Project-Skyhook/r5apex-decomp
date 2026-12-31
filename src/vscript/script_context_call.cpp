#include "tier0/platform.h"

namespace ScriptExecution
{
struct VM;

struct ScriptContext
{
    void* methods;
    VM* vm;
    byte reserved[8];
    u32 stateTag;
    byte storage[0x18];
    s32 activeCount;
    s32 mode;
};

extern "C" s32 g_MainThreadId_14171BC84;
extern "C" s32 g_CurrentThreadId_1641E443C;
extern "C" s32 g_ActiveContextCount_14D4EE8B8;
extern "C" s32 g_DeferredContextCount_14D4EE8BC;
extern "C" ScriptContext* g_ContextStacks_14D4EE8C0[];

extern "C" s32 sq_call_141065280(VM*, s32, int, int);
extern "C" bool PopPendingError_141055B50(ScriptContext*, VM*);

// @decomp va=0x1410576d0 symbol=?PushActiveContext_1410576D0@ScriptExecution@@YAXPEAUScriptContext@1@@Z status=cleaned name=PushActiveContext_1410576D0 subsys=audio_and_miles
static DECOMP_NOINLINE void PushActiveContext_1410576D0(ScriptContext* context)
{
    s32 slot;
    s64 base;
    s32* counter;
    if (context->mode == 0 && g_MainThreadId_14171BC84 != -1 && g_MainThreadId_14171BC84 != g_CurrentThreadId_1641E443C)
    {
        base = 0x200;
        slot = g_DeferredContextCount_14D4EE8BC;
        counter = &g_DeferredContextCount_14D4EE8BC;
    }
    else
    {
        base = 0;
        slot = g_ActiveContextCount_14D4EE8B8;
        counter = &g_ActiveContextCount_14D4EE8B8;
    }
    ++context->activeCount;
    g_ContextStacks_14D4EE8C0[slot + base] = context;
    *counter = slot + 1;
}
}

using namespace ScriptExecution;

// @decomp va=0x141055f90 symbol=CSquirrelVM_Call_141055F90 status=cleaned name=CSquirrelVM::Call subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 CSquirrelVM_Call_141055F90(ScriptContext* self, s32 params, bool retval)
{
    if (self->stateTag != 0x01000001u)
        return -1;

    PushActiveContext_1410576D0(self);
    const s32 result = sq_call_141065280(self->vm, params, retval, 1);
    s32* counter;
    s32 depth;
    if (self->mode == 0 && g_MainThreadId_14171BC84 != -1 && g_MainThreadId_14171BC84 != g_CurrentThreadId_1641E443C)
    {
        depth = g_DeferredContextCount_14D4EE8BC;
        counter = &g_DeferredContextCount_14D4EE8BC;
    }
    else
    {
        depth = g_ActiveContextCount_14D4EE8B8;
        counter = &g_ActiveContextCount_14D4EE8B8;
    }
    --self->activeCount;
    *counter = depth - 1;
    if (result >= 0 && PopPendingError_141055B50(self, self->vm))
        return -1;
    return result;
}
