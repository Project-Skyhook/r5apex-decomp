#pragma once

#include "tier1/utlvector.h"
#include <stddef.h>

extern "C" void Obj1E9_ClearField18(void* vector);

namespace ScriptRegistration
{
struct ParamVec : CUtlVector<u32>
{
    // The allocator releases its storage when the vector goes out of scope.
    FORCEINLINE ~ParamVec()
    {
        m_Memory.Purge();
    }

    FORCEINLINE void Clear()
    {
        Obj1E9_ClearField18(this);
    }
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;   // +0x00
    const char* m_pszFunction;     // +0x08
    const char* m_pszDescription;  // +0x10
    const char* m_pszReturnType;   // +0x18
    const char* m_pszArgTypes;     // +0x20
    u8          m_b28;             // +0x28
    u8          m_bIsStatic;       // +0x29
    u8          pad_2a[2];
    s32         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    s32         m_nParamCount;     // +0x38
    s32         m_nReturnType;     // +0x3c
    ParamVec    m_ParamVec;        // +0x40
    void*       m_pAdapter;        // +0x60
    ScriptFuncBinding();
    FORCEINLINE ~ScriptFuncBinding()
    {
        m_ParamVec.Purge();
    }
};

static_assert(sizeof(ParamVec) == 0x20, "Script parameter vector layout");
static_assert(offsetof(ScriptFuncBinding, m_ParamVec) == 0x40, "Script parameters");
static_assert(offsetof(ScriptFuncBinding, m_pAdapter) == 0x60, "Script adapter");
static_assert(sizeof(ScriptFuncBinding) == 0x68, "Script binding layout");
}

extern "C" s64 CSquirrelVM_RegisterFunction(void* vm, void* binding, bool isStatic);
extern "C" void CSquirrelVM_RegisterConstant(void* vm, const char* name, s32 value);
extern "C" s64 Register_141058EA0(void* vm, ScriptRegistration::ScriptFuncBinding* binding,
                                    void* classDesc, bool isStatic, bool flag);
