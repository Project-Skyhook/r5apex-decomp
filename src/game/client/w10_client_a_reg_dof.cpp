// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace DoFScriptReg
{
struct ParamVec
{
    u32* m_pMemory;        // +0x00
    s64  m_nCapacity;      // +0x08
    s64  m_nCountAndGrow;  // +0x10
    s32  m_nSize;          // +0x18
    s32  m_nPad1c;         // +0x1c
    ~ParamVec();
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
    ~ScriptFuncBinding();
};
} // namespace DoFScriptReg
using namespace DoFScriptReg;

extern "C"
{
    extern void* g_pScriptVM;
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void Adapter_DoF_LerpFarDepthToDefault();
    void Adapter_DoF_SetFarDepthToDefault();
    void Adapter_DoF_LerpNearDepthToDefault();
    void Adapter_DoF_SetNearDepthToDefault();
    void Adapter_DoF_LerpFarDepth();
    void Adapter_DoF_SetFarDepth();
    void Adapter_DoF_LerpNearDepth();
    void Adapter_DoF_SetNearDepth();
}

static __forceinline void Script_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x14062e8c0 symbol=RegisterDoFScriptFunctions status=cleaned name=RegisterDoFScriptFunctions subsys=client_entities
extern "C" void RegisterDoFScriptFunctions()
{
    void* vm = g_pScriptVM;
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_ParamVec.m_nCountAndGrow = 1;
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszDescription = "Overrides the near DoF parameters immediately.";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_pszScriptName = "DoF_SetNearDepth";
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_nReturnType = 0;
        s_binding_0.m_pszFunction = "ScriptDoFSetNearDepthTarget";
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pszReturnType = nullptr;
        s_binding_0.m_pszArgTypes = nullptr;
        s_binding_0.m_nFlags = 0;
        ScriptVec_EnsureCapacity(&s_binding_0.m_ParamVec, 2);
        Script_AddParam(s_binding_0.m_ParamVec, 0x1);
        Script_AddParam(s_binding_0.m_ParamVec, 0x1);
        s_binding_0.m_pAdapter = (void*)&Adapter_DoF_SetNearDepth;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszDescription = "Overrides the near DoF parameters over a period of time.";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pszScriptName = "DoF_LerpNearDepth";
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_nReturnType = 0;
        s_binding_1.m_pszFunction = "ScriptDoFLerpNearDepthTarget";
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pszReturnType = nullptr;
        s_binding_1.m_pszArgTypes = nullptr;
        s_binding_1.m_nFlags = 0;
        s_binding_1.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_1.m_ParamVec, 3);
        Script_AddParam(s_binding_1.m_ParamVec, 0x1);
        Script_AddParam(s_binding_1.m_ParamVec, 0x1);
        Script_AddParam(s_binding_1.m_ParamVec, 0x1);
        s_binding_1.m_pAdapter = (void*)&Adapter_DoF_LerpNearDepth;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_2;
        s_binding_2.m_ParamVec.m_nSize = 0;
        s_binding_2.m_pszDescription = "Overrides the far DoF parameters immediately.";
        s_binding_2.m_pParamTypes = nullptr;
        s_binding_2.m_pszScriptName = "DoF_SetFarDepth";
        s_binding_2.m_nParamCount = 0;
        s_binding_2.m_nReturnType = 0;
        s_binding_2.m_pszFunction = "ScriptDoFSetFarDepthTarget";
        s_binding_2.m_bIsStatic = 0;
        s_binding_2.m_pszReturnType = nullptr;
        s_binding_2.m_pszArgTypes = nullptr;
        s_binding_2.m_nFlags = 0;
        s_binding_2.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_2.m_ParamVec, 2);
        Script_AddParam(s_binding_2.m_ParamVec, 0x1);
        Script_AddParam(s_binding_2.m_ParamVec, 0x1);
        s_binding_2.m_pAdapter = (void*)&Adapter_DoF_SetFarDepth;
        Script_RegisterFunc(vm, &s_binding_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_3;
        s_binding_3.m_ParamVec.m_nSize = 0;
        s_binding_3.m_pszDescription = "Overrides the far DoF parameters over a period of time.";
        s_binding_3.m_pParamTypes = nullptr;
        s_binding_3.m_pszScriptName = "DoF_LerpFarDepth";
        s_binding_3.m_nParamCount = 0;
        s_binding_3.m_nReturnType = 0;
        s_binding_3.m_pszFunction = "ScriptDoFLerpFarDepthTarget";
        s_binding_3.m_bIsStatic = 0;
        s_binding_3.m_pszReturnType = nullptr;
        s_binding_3.m_pszArgTypes = nullptr;
        s_binding_3.m_nFlags = 0;
        s_binding_3.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_3.m_ParamVec, 3);
        Script_AddParam(s_binding_3.m_ParamVec, 0x1);
        Script_AddParam(s_binding_3.m_ParamVec, 0x1);
        Script_AddParam(s_binding_3.m_ParamVec, 0x1);
        s_binding_3.m_pAdapter = (void*)&Adapter_DoF_LerpFarDepth;
        Script_RegisterFunc(vm, &s_binding_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_4;
        s_binding_4.m_ParamVec.m_nSize = 0;
        s_binding_4.m_pszDescription = "Restores the near DoF parameters to their defaults immediately.";
        s_binding_4.m_pParamTypes = nullptr;
        s_binding_4.m_pszScriptName = "DoF_SetNearDepthToDefault";
        s_binding_4.m_nParamCount = 0;
        s_binding_4.m_nReturnType = 0;
        s_binding_4.m_pszFunction = "ScriptDoFSetNearDepthToDefault";
        s_binding_4.m_bIsStatic = 0;
        s_binding_4.m_pAdapter = (void*)&Adapter_DoF_SetNearDepthToDefault;
        s_binding_4.m_pszReturnType = nullptr;
        s_binding_4.m_pszArgTypes = nullptr;
        s_binding_4.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_5;
        s_binding_5.m_ParamVec.m_nSize = 0;
        s_binding_5.m_pszDescription = "Restores the near DoF parameters to their defaults over a period of time.";
        s_binding_5.m_pParamTypes = nullptr;
        s_binding_5.m_pszScriptName = "DoF_LerpNearDepthToDefault";
        s_binding_5.m_nParamCount = 0;
        s_binding_5.m_nReturnType = 0;
        s_binding_5.m_pszFunction = "ScriptDoFLerpNearDepthToDefault";
        s_binding_5.m_bIsStatic = 0;
        s_binding_5.m_pszReturnType = nullptr;
        s_binding_5.m_pszArgTypes = nullptr;
        s_binding_5.m_nFlags = 0;
        s_binding_5.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_5.m_ParamVec, 1);
        Script_AddParam(s_binding_5.m_ParamVec, 0x1);
        s_binding_5.m_pAdapter = (void*)&Adapter_DoF_LerpNearDepthToDefault;
        Script_RegisterFunc(vm, &s_binding_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_6;
        s_binding_6.m_ParamVec.m_nSize = 0;
        s_binding_6.m_pszDescription = "Restores the far DoF parameters to their defaults immediately.";
        s_binding_6.m_pParamTypes = nullptr;
        s_binding_6.m_pszScriptName = "DoF_SetFarDepthToDefault";
        s_binding_6.m_nParamCount = 0;
        s_binding_6.m_nReturnType = 0;
        s_binding_6.m_pszFunction = "ScriptDoFSetFarDepthToDefault";
        s_binding_6.m_bIsStatic = 0;
        s_binding_6.m_pAdapter = (void*)&Adapter_DoF_SetFarDepthToDefault;
        s_binding_6.m_pszReturnType = nullptr;
        s_binding_6.m_pszArgTypes = nullptr;
        s_binding_6.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_7;
        s_binding_7.m_ParamVec.m_nSize = 0;
        s_binding_7.m_pszDescription = "Restores the far DoF parameters to their defaults over a period of time.";
        s_binding_7.m_pParamTypes = nullptr;
        s_binding_7.m_pszScriptName = "DoF_LerpFarDepthToDefault";
        s_binding_7.m_nParamCount = 0;
        s_binding_7.m_nReturnType = 0;
        s_binding_7.m_pszFunction = "ScriptDoFLerpFarDepthToDefault";
        s_binding_7.m_bIsStatic = 0;
        s_binding_7.m_pszReturnType = nullptr;
        s_binding_7.m_pszArgTypes = nullptr;
        s_binding_7.m_nFlags = 0;
        s_binding_7.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_7.m_ParamVec, 1);
        Script_AddParam(s_binding_7.m_ParamVec, 0x1);
        s_binding_7.m_pAdapter = (void*)&Adapter_DoF_LerpFarDepthToDefault;
        Script_RegisterFunc(vm, &s_binding_7, 0, false, false);
    }
}
