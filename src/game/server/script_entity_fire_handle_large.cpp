// Server script DoEntFireByInstanceHandle implementation.
#include "tier0/platform.h"

extern "C" int CompareAction_1411C3A50(const char*, const char*);
extern "C" void FireInput_140C46660(void*, const char*, const char*, float, void*, void*, bool);
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140c46bb0 symbol=DoEntFireByInstanceHandle_140C46BB0 status=cleaned name=DoEntFireByInstanceHandle subsys=server_and_world
extern "C" DECOMP_NOINLINE void DoEntFireByInstanceHandle_140C46BB0(void* entity, const char* action,
    const char* parameter, float delay, void* activator, void* caller)
{
    if (!action || !*action)
        ScriptError_1408DDB70("DoEntFireByInstanceHandle was sent a null or empty action!");
    else if (!CompareAction_1411C3A50(action, "CallScriptFunction"))
        ScriptError_1408DDB70("CallScriptFunction output is no longer supported; call it directly or use delaythread");
    else
        FireInput_140C46660(entity, action, parameter, delay, activator, caller, false);
}
