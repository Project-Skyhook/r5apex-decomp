// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10DofReg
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
} // namespace W10DofReg
using namespace W10DofReg;

extern "C"
{
    extern void* g_w10df_vm;
    void w10df_vec_ensure(ParamVec* v, s32 count);
    void w10df_vec_grow(ParamVec* v, s64 delta);
    void w10df_reg_guts(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void w10df_ad_1406a64d0();
    void w10df_ad_1406a6540();
    void w10df_ad_1406a65a0();
    void w10df_ad_1406a6610();
    void w10df_ad_1406a6670();
    void w10df_ad_1406a6710();
    void w10df_ad_1406a67a0();
    void w10df_ad_1406a6840();
}

static __forceinline void w10df_add_param(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        w10df_vec_grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x14062e8c0 symbol=RegisterDoFScriptFunctions status=matched name=RegisterDoFScriptFunctions subsys=client_entities
extern "C" void RegisterDoFScriptFunctions()
{
    void* vm = g_w10df_vm;
    {
        static ScriptFuncBinding s_w10df_0;
        s_w10df_0.m_ParamVec.m_nCountAndGrow = 1;
        s_w10df_0.m_ParamVec.m_nSize = 0;
        s_w10df_0.m_pszDescription = "Overrides the near DoF parameters immediately.";
        s_w10df_0.m_pParamTypes = nullptr;
        s_w10df_0.m_pszScriptName = "DoF_SetNearDepth";
        s_w10df_0.m_nParamCount = 0;
        s_w10df_0.m_nReturnType = 0;
        s_w10df_0.m_pszFunction = "ScriptDoFSetNearDepthTarget";
        s_w10df_0.m_bIsStatic = 0;
        s_w10df_0.m_pszReturnType = nullptr;
        s_w10df_0.m_pszArgTypes = nullptr;
        s_w10df_0.m_nFlags = 0;
        w10df_vec_ensure(&s_w10df_0.m_ParamVec, 2);
        w10df_add_param(s_w10df_0.m_ParamVec, 0x1);
        w10df_add_param(s_w10df_0.m_ParamVec, 0x1);
        s_w10df_0.m_pAdapter = (void*)&w10df_ad_1406a6840;
        w10df_reg_guts(vm, &s_w10df_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10df_1;
        s_w10df_1.m_ParamVec.m_nSize = 0;
        s_w10df_1.m_pszDescription = "Overrides the near DoF parameters over a period of time.";
        s_w10df_1.m_pParamTypes = nullptr;
        s_w10df_1.m_pszScriptName = "DoF_LerpNearDepth";
        s_w10df_1.m_nParamCount = 0;
        s_w10df_1.m_nReturnType = 0;
        s_w10df_1.m_pszFunction = "ScriptDoFLerpNearDepthTarget";
        s_w10df_1.m_bIsStatic = 0;
        s_w10df_1.m_pszReturnType = nullptr;
        s_w10df_1.m_pszArgTypes = nullptr;
        s_w10df_1.m_nFlags = 0;
        s_w10df_1.m_ParamVec.m_nCountAndGrow = 1;
        w10df_vec_ensure(&s_w10df_1.m_ParamVec, 3);
        w10df_add_param(s_w10df_1.m_ParamVec, 0x1);
        w10df_add_param(s_w10df_1.m_ParamVec, 0x1);
        w10df_add_param(s_w10df_1.m_ParamVec, 0x1);
        s_w10df_1.m_pAdapter = (void*)&w10df_ad_1406a67a0;
        w10df_reg_guts(vm, &s_w10df_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10df_2;
        s_w10df_2.m_ParamVec.m_nSize = 0;
        s_w10df_2.m_pszDescription = "Overrides the far DoF parameters immediately.";
        s_w10df_2.m_pParamTypes = nullptr;
        s_w10df_2.m_pszScriptName = "DoF_SetFarDepth";
        s_w10df_2.m_nParamCount = 0;
        s_w10df_2.m_nReturnType = 0;
        s_w10df_2.m_pszFunction = "ScriptDoFSetFarDepthTarget";
        s_w10df_2.m_bIsStatic = 0;
        s_w10df_2.m_pszReturnType = nullptr;
        s_w10df_2.m_pszArgTypes = nullptr;
        s_w10df_2.m_nFlags = 0;
        s_w10df_2.m_ParamVec.m_nCountAndGrow = 1;
        w10df_vec_ensure(&s_w10df_2.m_ParamVec, 2);
        w10df_add_param(s_w10df_2.m_ParamVec, 0x1);
        w10df_add_param(s_w10df_2.m_ParamVec, 0x1);
        s_w10df_2.m_pAdapter = (void*)&w10df_ad_1406a6710;
        w10df_reg_guts(vm, &s_w10df_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10df_3;
        s_w10df_3.m_ParamVec.m_nSize = 0;
        s_w10df_3.m_pszDescription = "Overrides the far DoF parameters over a period of time.";
        s_w10df_3.m_pParamTypes = nullptr;
        s_w10df_3.m_pszScriptName = "DoF_LerpFarDepth";
        s_w10df_3.m_nParamCount = 0;
        s_w10df_3.m_nReturnType = 0;
        s_w10df_3.m_pszFunction = "ScriptDoFLerpFarDepthTarget";
        s_w10df_3.m_bIsStatic = 0;
        s_w10df_3.m_pszReturnType = nullptr;
        s_w10df_3.m_pszArgTypes = nullptr;
        s_w10df_3.m_nFlags = 0;
        s_w10df_3.m_ParamVec.m_nCountAndGrow = 1;
        w10df_vec_ensure(&s_w10df_3.m_ParamVec, 3);
        w10df_add_param(s_w10df_3.m_ParamVec, 0x1);
        w10df_add_param(s_w10df_3.m_ParamVec, 0x1);
        w10df_add_param(s_w10df_3.m_ParamVec, 0x1);
        s_w10df_3.m_pAdapter = (void*)&w10df_ad_1406a6670;
        w10df_reg_guts(vm, &s_w10df_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10df_4;
        s_w10df_4.m_ParamVec.m_nSize = 0;
        s_w10df_4.m_pszDescription = "Restores the near DoF parameters to their defaults immediately.";
        s_w10df_4.m_pParamTypes = nullptr;
        s_w10df_4.m_pszScriptName = "DoF_SetNearDepthToDefault";
        s_w10df_4.m_nParamCount = 0;
        s_w10df_4.m_nReturnType = 0;
        s_w10df_4.m_pszFunction = "ScriptDoFSetNearDepthToDefault";
        s_w10df_4.m_bIsStatic = 0;
        s_w10df_4.m_pAdapter = (void*)&w10df_ad_1406a6610;
        s_w10df_4.m_pszReturnType = nullptr;
        s_w10df_4.m_pszArgTypes = nullptr;
        s_w10df_4.m_nFlags = 0;
        w10df_reg_guts(vm, &s_w10df_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10df_5;
        s_w10df_5.m_ParamVec.m_nSize = 0;
        s_w10df_5.m_pszDescription = "Restores the near DoF parameters to their defaults over a period of time.";
        s_w10df_5.m_pParamTypes = nullptr;
        s_w10df_5.m_pszScriptName = "DoF_LerpNearDepthToDefault";
        s_w10df_5.m_nParamCount = 0;
        s_w10df_5.m_nReturnType = 0;
        s_w10df_5.m_pszFunction = "ScriptDoFLerpNearDepthToDefault";
        s_w10df_5.m_bIsStatic = 0;
        s_w10df_5.m_pszReturnType = nullptr;
        s_w10df_5.m_pszArgTypes = nullptr;
        s_w10df_5.m_nFlags = 0;
        s_w10df_5.m_ParamVec.m_nCountAndGrow = 1;
        w10df_vec_ensure(&s_w10df_5.m_ParamVec, 1);
        w10df_add_param(s_w10df_5.m_ParamVec, 0x1);
        s_w10df_5.m_pAdapter = (void*)&w10df_ad_1406a65a0;
        w10df_reg_guts(vm, &s_w10df_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10df_6;
        s_w10df_6.m_ParamVec.m_nSize = 0;
        s_w10df_6.m_pszDescription = "Restores the far DoF parameters to their defaults immediately.";
        s_w10df_6.m_pParamTypes = nullptr;
        s_w10df_6.m_pszScriptName = "DoF_SetFarDepthToDefault";
        s_w10df_6.m_nParamCount = 0;
        s_w10df_6.m_nReturnType = 0;
        s_w10df_6.m_pszFunction = "ScriptDoFSetFarDepthToDefault";
        s_w10df_6.m_bIsStatic = 0;
        s_w10df_6.m_pAdapter = (void*)&w10df_ad_1406a6540;
        s_w10df_6.m_pszReturnType = nullptr;
        s_w10df_6.m_pszArgTypes = nullptr;
        s_w10df_6.m_nFlags = 0;
        w10df_reg_guts(vm, &s_w10df_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10df_7;
        s_w10df_7.m_ParamVec.m_nSize = 0;
        s_w10df_7.m_pszDescription = "Restores the far DoF parameters to their defaults over a period of time.";
        s_w10df_7.m_pParamTypes = nullptr;
        s_w10df_7.m_pszScriptName = "DoF_LerpFarDepthToDefault";
        s_w10df_7.m_nParamCount = 0;
        s_w10df_7.m_nReturnType = 0;
        s_w10df_7.m_pszFunction = "ScriptDoFLerpFarDepthToDefault";
        s_w10df_7.m_bIsStatic = 0;
        s_w10df_7.m_pszReturnType = nullptr;
        s_w10df_7.m_pszArgTypes = nullptr;
        s_w10df_7.m_nFlags = 0;
        s_w10df_7.m_ParamVec.m_nCountAndGrow = 1;
        w10df_vec_ensure(&s_w10df_7.m_ParamVec, 1);
        w10df_add_param(s_w10df_7.m_ParamVec, 0x1);
        s_w10df_7.m_pAdapter = (void*)&w10df_ad_1406a64d0;
        w10df_reg_guts(vm, &s_w10df_7, 0, false, false);
    }
}
