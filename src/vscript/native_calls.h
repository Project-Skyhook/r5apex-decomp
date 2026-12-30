#pragma once

#include "tier0/platform.h"

struct CSquirrelVMEx;
struct SQVMMiles;

extern "C" bool CSquirrelVM_PopPendingError(CSquirrelVMEx*, SQVMMiles*);

namespace ScriptNumeric
{
struct VM;
extern "C" bool SQ_GetReceiver_1410586E0(VM*, void**);
extern "C" void SQ_PushBool_141061CD0(VM*, int);
}

extern "C" void SQ_PushString(ScriptNumeric::VM*, const char*, int);

namespace ScriptNative
{
// Native bindings use different views of the same VM and error handler.
FORCEINLINE bool GetReceiver(void* vm, void** out)
{
    return ScriptNumeric::SQ_GetReceiver_1410586E0(static_cast<ScriptNumeric::VM*>(vm), out);
}

FORCEINLINE bool PopPendingError(void* handler, void* vm)
{
    return CSquirrelVM_PopPendingError(static_cast<CSquirrelVMEx*>(handler),
                                       static_cast<SQVMMiles*>(vm));
}

FORCEINLINE void PushString(void* vm, const char* text, int length)
{
    SQ_PushString(static_cast<ScriptNumeric::VM*>(vm), text, length);
}

FORCEINLINE void PushBool(void* vm, int value)
{
    ScriptNumeric::SQ_PushBool_141061CD0(static_cast<ScriptNumeric::VM*>(vm), value);
}
}
