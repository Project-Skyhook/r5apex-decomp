#pragma once

#include "tier0/platform.h"

struct CSquirrelVMEx;
struct SQVMMiles;

extern "C" bool CSquirrelVM_PopPendingError(CSquirrelVMEx*, SQVMMiles*);

namespace ScriptNumeric
{
struct VM;
extern "C" void SQ_PushBool_141061CD0(VM*, int);
}

namespace ScriptNative
{
// Native bindings use different views of the same VM and error handler.
FORCEINLINE bool PopPendingError(void* handler, void* vm)
{
    return CSquirrelVM_PopPendingError(static_cast<CSquirrelVMEx*>(handler),
                                       static_cast<SQVMMiles*>(vm));
}

FORCEINLINE void PushBool(void* vm, int value)
{
    ScriptNumeric::SQ_PushBool_141061CD0(static_cast<ScriptNumeric::VM*>(vm), value);
}
}
