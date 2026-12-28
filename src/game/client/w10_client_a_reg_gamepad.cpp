// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10GamepadReg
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
} // namespace W10GamepadReg
using namespace W10GamepadReg;

extern "C"
{
    void w10gp_pre_1409908b0(void* vm);
    void w10gp_vec_ensure(ParamVec* v, s32 count);
    void w10gp_vec_grow(ParamVec* v, s64 delta);
    void w10gp_reg_guts(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void w10gp_post_1402b75d0(void* vm);
    void w10gp_ad_1407aeca0();
    void w10gp_ad_1407aed00();
    void w10gp_ad_1407aed50();
    void w10gp_ad_1407aed90();
}

static __forceinline void w10gp_add_param(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        w10gp_vec_grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x14077fa50 symbol=RegisterGamepadScriptFunctions status=matched name=RegisterGamepadScriptFunctions subsys=client_entities
extern "C" void RegisterGamepadScriptFunctions(void* vm)
{
    w10gp_pre_1409908b0(vm);
    {
        static ScriptFuncBinding s_w10gp_0;
        s_w10gp_0.m_nReturnType = 6;
        s_w10gp_0.m_ParamVec.m_nSize = 0;
        s_w10gp_0.m_pszDescription = "Checks if gamepad is enabled (either through convar or playlist)";
        s_w10gp_0.m_pParamTypes = nullptr;
        s_w10gp_0.m_pszScriptName = "IsGamepadEnabled";
        s_w10gp_0.m_nParamCount = 0;
        s_w10gp_0.m_pszFunction = "Script_IsGamepadEnabled";
        s_w10gp_0.m_bIsStatic = 0;
        s_w10gp_0.m_pAdapter = (void*)&w10gp_ad_1407aed90;
        s_w10gp_0.m_pszReturnType = nullptr;
        s_w10gp_0.m_pszArgTypes = nullptr;
        s_w10gp_0.m_nFlags = 0;
        w10gp_reg_guts(vm, &s_w10gp_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10gp_1;
        s_w10gp_1.m_ParamVec.m_nSize = 0;
        s_w10gp_1.m_pszDescription = "Unbinds all gamepad buttons";
        s_w10gp_1.m_pParamTypes = nullptr;
        s_w10gp_1.m_pszScriptName = "UnbindAllGamepad";
        s_w10gp_1.m_nParamCount = 0;
        s_w10gp_1.m_nReturnType = 0;
        s_w10gp_1.m_pszFunction = "Script_UnbindAllGamepad";
        s_w10gp_1.m_bIsStatic = 0;
        s_w10gp_1.m_pAdapter = (void*)&w10gp_ad_1407aed50;
        s_w10gp_1.m_pszReturnType = nullptr;
        s_w10gp_1.m_pszArgTypes = nullptr;
        s_w10gp_1.m_nFlags = 0;
        w10gp_reg_guts(vm, &s_w10gp_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10gp_2;
        s_w10gp_2.m_ParamVec.m_nSize = 0;
        s_w10gp_2.m_pszDescription = "Checks if the current user should receive the EU version of the EULA or not";
        s_w10gp_2.m_pParamTypes = nullptr;
        s_w10gp_2.m_pszScriptName = "ShouldUserSeeEULAForEU";
        s_w10gp_2.m_nParamCount = 0;
        s_w10gp_2.m_pszFunction = "Script_ShouldUserSeeEULAForEU";
        s_w10gp_2.m_bIsStatic = 0;
        s_w10gp_2.m_pAdapter = (void*)&w10gp_ad_1407aed00;
        s_w10gp_2.m_pszReturnType = nullptr;
        s_w10gp_2.m_pszArgTypes = nullptr;
        s_w10gp_2.m_nFlags = 0;
        s_w10gp_2.m_nReturnType = 6;
        w10gp_reg_guts(vm, &s_w10gp_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_w10gp_3;
        s_w10gp_3.m_ParamVec.m_nSize = 0;
        s_w10gp_3.m_pszDescription = "Shortens a number and make it pretty for display. Localizes for commas vs dot notation";
        s_w10gp_3.m_pParamTypes = nullptr;
        s_w10gp_3.m_pszScriptName = "ShortenNumber";
        s_w10gp_3.m_nParamCount = 0;
        s_w10gp_3.m_pszFunction = "Script_ShortenNumber";
        s_w10gp_3.m_bIsStatic = 0;
        s_w10gp_3.m_pszReturnType = nullptr;
        s_w10gp_3.m_pszArgTypes = nullptr;
        s_w10gp_3.m_nFlags = 0;
        s_w10gp_3.m_nReturnType = 34;
        s_w10gp_3.m_ParamVec.m_nCountAndGrow = 1;
        w10gp_vec_ensure(&s_w10gp_3.m_ParamVec, 1);
        w10gp_add_param(s_w10gp_3.m_ParamVec, 0x22);
        s_w10gp_3.m_pAdapter = (void*)&w10gp_ad_1407aeca0;
        w10gp_reg_guts(vm, &s_w10gp_3, 0, false, false);
    }
    w10gp_post_1402b75d0(vm);
}
