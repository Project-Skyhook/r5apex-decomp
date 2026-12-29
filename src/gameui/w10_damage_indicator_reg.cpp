// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Damage and grenade indicator script function registrations
// ---------------------------------------------------------------------------

namespace DamageIndicatorScriptReg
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

} // namespace DamageIndicatorScriptReg

using namespace DamageIndicatorScriptReg;

extern "C"
{
    extern void* g_pClientScriptVM;
    void ScriptParamVec_EnsureCapacity(ParamVec* v, s32 count);
    void ScriptParamVec_Grow(ParamVec* v, s64 delta);
    void ScriptVM_RegisterBinding(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void ScriptAdapter_1409c3e40();
    void ScriptAdapter_1409c3d90();
    void ScriptAdapter_1409c3c70();
}

static __forceinline void ScriptParamVec_AddParam(ParamVec& v, u32 val)
{
    int index = v.m_nSize;
    s64 required = s64(index + 1) - v.m_nCapacity;
    int current = index;
    if (required > 0)
    {
        ScriptParamVec_Grow(&v, required);
        current = v.m_nSize;
    }
    v.m_nSize = current + 1;
    v.m_pMemory[index] = val;
}

// @decomp va=0x140976810 symbol=RegisterDamageIndicatorScriptFunctions status=cleaned name=RegisterDamageIndicatorScriptFunctions subsys=hud_and_rui
extern "C" void RegisterDamageIndicatorScriptFunctions()
{
    void* vm = g_pClientScriptVM;
    {
        static ScriptFuncBinding s_dmg_0;
        s_dmg_0.m_ParamVec.m_nCountAndGrow = 1;
        s_dmg_0.m_ParamVec.m_nSize = 0;
        s_dmg_0.m_pszDescription = "Creates a damage indicator with the specified vector and scale.";
        s_dmg_0.m_pParamTypes = nullptr;
        s_dmg_0.m_pszScriptName = "AddDamageIndicator";
        s_dmg_0.m_nParamCount = 0;
        s_dmg_0.m_pszFunction = "Script_AddDamageIndicator";
        s_dmg_0.m_nReturnType = 0;
        s_dmg_0.m_bIsStatic = 0;
        s_dmg_0.m_pszReturnType = nullptr;
        s_dmg_0.m_pszArgTypes = nullptr;
        s_dmg_0.m_nFlags = 0;
        ScriptParamVec_EnsureCapacity(&s_dmg_0.m_ParamVec, 2);
        ScriptParamVec_AddParam(s_dmg_0.m_ParamVec, 3);
        ScriptParamVec_AddParam(s_dmg_0.m_ParamVec, 1);
        s_dmg_0.m_pAdapter = (void*)&ScriptAdapter_1409c3e40;
        ScriptVM_RegisterBinding(vm, &s_dmg_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_dmg_1;
        s_dmg_1.m_ParamVec.m_nSize = 0;
        s_dmg_1.m_pszDescription = "Creates a grenade indicator with the specified entity and radius";
        s_dmg_1.m_pParamTypes = nullptr;
        s_dmg_1.m_pszScriptName = "AddGrenadeIndicator";
        s_dmg_1.m_nParamCount = 0;
        s_dmg_1.m_pszFunction = "Script_AddGrenadeIndicator";
        s_dmg_1.m_nReturnType = 0;
        s_dmg_1.m_bIsStatic = 0;
        s_dmg_1.m_pszReturnType = nullptr;
        s_dmg_1.m_pszArgTypes = nullptr;
        s_dmg_1.m_nFlags = 0;
        s_dmg_1.m_ParamVec.m_nCountAndGrow = 1;
        ScriptParamVec_EnsureCapacity(&s_dmg_1.m_ParamVec, 4);
        ScriptParamVec_AddParam(s_dmg_1.m_ParamVec, 0xd);
        ScriptParamVec_AddParam(s_dmg_1.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_dmg_1.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_dmg_1.m_ParamVec, 6);
        s_dmg_1.m_pAdapter = (void*)&ScriptAdapter_1409c3d90;
        ScriptVM_RegisterBinding(vm, &s_dmg_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_dmg_2;
        s_dmg_2.m_ParamVec.m_nSize = 0;
        s_dmg_2.m_pszDescription = "Removes the grenade indicator for the given entity";
        s_dmg_2.m_pParamTypes = nullptr;
        s_dmg_2.m_pszScriptName = "RemoveGrenadeIndicator";
        s_dmg_2.m_nParamCount = 0;
        s_dmg_2.m_pszFunction = "Script_RemoveGrenadeIndicator";
        s_dmg_2.m_nReturnType = 0;
        s_dmg_2.m_bIsStatic = 0;
        s_dmg_2.m_pszReturnType = nullptr;
        s_dmg_2.m_pszArgTypes = nullptr;
        s_dmg_2.m_nFlags = 0;
        s_dmg_2.m_ParamVec.m_nCountAndGrow = 1;
        ScriptParamVec_EnsureCapacity(&s_dmg_2.m_ParamVec, 1);
        ScriptParamVec_AddParam(s_dmg_2.m_ParamVec, 0xd);
        s_dmg_2.m_pAdapter = (void*)&ScriptAdapter_1409c3c70;
        ScriptVM_RegisterBinding(vm, &s_dmg_2, 0, false, false);
    }
}
