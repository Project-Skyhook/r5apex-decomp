#pragma once
#include "tier0/platform.h"

namespace SquirrelApiImpl
{
struct CSquirrelVM;
extern "C" void CSquirrelVM_RegisterConstant(CSquirrelVM*, const char*, s32);
}

namespace ScriptNative
{
FORCEINLINE void RegisterConstant(void* vm, const char* name, s32 value)
{
    SquirrelApiImpl::CSquirrelVM_RegisterConstant(static_cast<SquirrelApiImpl::CSquirrelVM*>(vm), name, value);
}
}
