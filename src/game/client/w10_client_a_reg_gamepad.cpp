// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace GamepadScriptReg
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
} // namespace GamepadScriptReg
using namespace GamepadScriptReg;

extern "C"
{
    void ScriptReg_Begin_1409908b0(void* vm);
    void ScriptVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptVec_Grow(ParamVec* v, s64 delta);
    void Script_RegisterFunc(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptReg_End_1402b75d0(void* vm);
    void Adapter_ShortenNumber();
    void Adapter_ShouldUserSeeEULAForEU();
    void Adapter_UnbindAllGamepad();
    void Adapter_IsGamepadEnabled();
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

// @decomp va=0x14077fa50 symbol=RegisterGamepadScriptFunctions status=cleaned name=RegisterGamepadScriptFunctions subsys=client_entities
extern "C" void RegisterGamepadScriptFunctions(void* vm)
{
    ScriptReg_Begin_1409908b0(vm);
    {
        static ScriptFuncBinding s_binding_0;
        s_binding_0.m_nReturnType = 6;
        s_binding_0.m_ParamVec.m_nSize = 0;
        s_binding_0.m_pszDescription = "Checks if gamepad is enabled (either through convar or playlist)";
        s_binding_0.m_pParamTypes = nullptr;
        s_binding_0.m_pszScriptName = "IsGamepadEnabled";
        s_binding_0.m_nParamCount = 0;
        s_binding_0.m_pszFunction = "Script_IsGamepadEnabled";
        s_binding_0.m_bIsStatic = 0;
        s_binding_0.m_pAdapter = (void*)&Adapter_IsGamepadEnabled;
        s_binding_0.m_pszReturnType = nullptr;
        s_binding_0.m_pszArgTypes = nullptr;
        s_binding_0.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_1;
        s_binding_1.m_ParamVec.m_nSize = 0;
        s_binding_1.m_pszDescription = "Unbinds all gamepad buttons";
        s_binding_1.m_pParamTypes = nullptr;
        s_binding_1.m_pszScriptName = "UnbindAllGamepad";
        s_binding_1.m_nParamCount = 0;
        s_binding_1.m_nReturnType = 0;
        s_binding_1.m_pszFunction = "Script_UnbindAllGamepad";
        s_binding_1.m_bIsStatic = 0;
        s_binding_1.m_pAdapter = (void*)&Adapter_UnbindAllGamepad;
        s_binding_1.m_pszReturnType = nullptr;
        s_binding_1.m_pszArgTypes = nullptr;
        s_binding_1.m_nFlags = 0;
        Script_RegisterFunc(vm, &s_binding_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_2;
        s_binding_2.m_ParamVec.m_nSize = 0;
        s_binding_2.m_pszDescription = "Checks if the current user should receive the EU version of the EULA or not";
        s_binding_2.m_pParamTypes = nullptr;
        s_binding_2.m_pszScriptName = "ShouldUserSeeEULAForEU";
        s_binding_2.m_nParamCount = 0;
        s_binding_2.m_pszFunction = "Script_ShouldUserSeeEULAForEU";
        s_binding_2.m_bIsStatic = 0;
        s_binding_2.m_pAdapter = (void*)&Adapter_ShouldUserSeeEULAForEU;
        s_binding_2.m_pszReturnType = nullptr;
        s_binding_2.m_pszArgTypes = nullptr;
        s_binding_2.m_nFlags = 0;
        s_binding_2.m_nReturnType = 6;
        Script_RegisterFunc(vm, &s_binding_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_binding_3;
        s_binding_3.m_ParamVec.m_nSize = 0;
        s_binding_3.m_pszDescription = "Shortens a number and make it pretty for display. Localizes for commas vs dot notation";
        s_binding_3.m_pParamTypes = nullptr;
        s_binding_3.m_pszScriptName = "ShortenNumber";
        s_binding_3.m_nParamCount = 0;
        s_binding_3.m_pszFunction = "Script_ShortenNumber";
        s_binding_3.m_bIsStatic = 0;
        s_binding_3.m_pszReturnType = nullptr;
        s_binding_3.m_pszArgTypes = nullptr;
        s_binding_3.m_nFlags = 0;
        s_binding_3.m_nReturnType = 34;
        s_binding_3.m_ParamVec.m_nCountAndGrow = 1;
        ScriptVec_EnsureCapacity(&s_binding_3.m_ParamVec, 1);
        Script_AddParam(s_binding_3.m_ParamVec, 0x22);
        s_binding_3.m_pAdapter = (void*)&Adapter_ShortenNumber;
        Script_RegisterFunc(vm, &s_binding_3, 0, false, false);
    }
    ScriptReg_End_1402b75d0(vm);
}
