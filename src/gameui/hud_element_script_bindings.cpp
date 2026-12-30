// HUD element Squirrel script binding initialization.

#include "vscript/client_script_class.h"

using ClientScript::g_HudElemScriptClassDesc_142337A70;

// ---------------------------------------------------------------------------
// Script class function bindings for CClientScriptHudElement
// ---------------------------------------------------------------------------

namespace HudElemScriptBindings
{

struct MemberFuncPtr
{
    void* pFn;
    int   adj;
    int   vbo;
    int   vbi;
    __forceinline MemberFuncPtr(void* p) : pFn(p), adj(0), vbo(0), vbi(0) {}
};

using ClientScript::ScriptFuncBinding;
using FuncVec = ClientScript::ScriptFuncVec;

struct ICommandLine
{
    void** vtbl;
    int FindParm(const char* name)
    {
        return reinterpret_cast<int(*)(void*, const char*)>(vtbl[0x58 / 8])(this, name);
    }
};

} // namespace HudElemScriptBindings

using namespace HudElemScriptBindings;

extern "C"
{
    extern u8 g_bHudElemBindingsInitialized_16A2EAB90;
    extern ICommandLine g_pCommandLineInstance;
    extern u8 g_bCommandLineInitialized;
    void Script_DeduceMemberFunc_140317360(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_140698290(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_140698c40(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_140698e30(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_140698ea0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_140698f10(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1406993d0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1406995a0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1406997e0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_140699c90(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_14069bf70(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1407a6b70(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1408f3db0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b0e30(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b0f00(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b1020(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b10f0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b11c0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b12c0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b13c0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b1490(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b1630(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b1730(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b1930(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b1c50(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b1da0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void Script_DeduceMemberFunc_1409b1e10(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void HudElem_14095bf30();
    void HudElem_14097dd20();
    void HudElem_14097de60();
    void HudElem_14097e170();
    void HudElem_14097e1f0();
    void HudElem_14097e390();
    void HudElem_14097e680();
    void HudElem_14097e9b0();
    void HudElem_14097ee90();
    void HudElem_14097f9b0();
    void HudElem_14097fa60();
    void HudElem_14097fb70();
    void HudElem_14097fd60();
    void HudElem_14097fe10();
    void HudElem_14097fef0();
    void HudElem_14097ffd0();
    void HudElem_140980070();
    void HudElem_140980110();
    void HudElem_140980230();
    void HudElem_1409802f0();
    void HudElem_140980400();
    void HudElem_1409804a0();
    void HudElem_140980540();
    void HudElem_1409806a0();
    void HudElem_140980720();
    void HudElem_140980790();
    void HudElem_140980850();
    void HudElem_140980910();
    void HudElem_1409809d0();
    void HudElem_140980ba0();
    void HudElem_140980c00();
    void HudElem_140981270();
    void HudElem_140981380();
    void HudElem_140981400();
    void HudElem_140981580();
    void HudElem_1409818d0();
    void HudElem_1409819b0();
    void HudElem_140981a90();
    void HudElem_140981bb0();
    void HudElem_140981c40();
    void HudElem_140981d60();
    void HudElem_140981ec0();
    void HudElem_140982040();
    void HudElem_140982140();
    void HudElem_1409821f0();
    void HudElem_1409822a0();
    void HudElem_140982350();
    void HudElem_140982a60();
    void HudElem_140982b30();
    void HudElem_140982da0();
    void HudElem_140982ec0();
    void HudElem_140982f70();
    void HudElem_140982ff0();
    void HudElem_140983cb0();
    void HudElem_140983d40();
    void HudElem_140983fd0();
    void HudElem_140984620();
    void HudElem_1409846d0();
    void HudElem_140984790();
    void HudElem_140984920();
    void HudElem_140984d00();
    void HudElem_140984d60();
    void HudElem_140984ee0();
    void HudElem_140985030();
    void HudElem_1409854d0();
    void HudElem_140985b30();
    void HudElem_1409866b0();
    void HudElem_1409867d0();
    void HudElem_1409868f0();
    void HudElem_140986990();
    void HudElem_140986bb0();
    void HudElem_140986d10();
    void HudElem_140986e20();
    void HudElem_140986f40();
    void HudElem_1409870e0();
    void HudElem_140987790();
    void HudElem_140987c30();
    void HudElem_140987ce0();
    void HudElem_14098de40();
    void HudElem_14098dfb0();
    void ScriptAdapter_1409b1590();
    void ScriptAdapter_1409b15e0();
    void ScriptAdapter_1409b17a0();
    void ScriptAdapter_1409b17f0();
    void ScriptAdapter_1409b1840();
    void ScriptAdapter_1409b1890();
    void ScriptAdapter_1409b18e0();
    void ScriptAdapter_1409b19d0();
    void ScriptAdapter_1409b1a20();
    void ScriptAdapter_1409b1a70();
    void ScriptAdapter_1409b1ac0();
    void ScriptAdapter_1409b1b10();
    void ScriptAdapter_1409b1b60();
    void ScriptAdapter_1409b1bb0();
    void ScriptAdapter_1409b1c00();
    void ScriptAdapter_1409be970();
    void ScriptAdapter_1409bea10();
    void ScriptAdapter_1409bea80();
    void ScriptAdapter_1409bead0();
    void ScriptAdapter_1409beb30();
    void ScriptAdapter_1409bebc0();
    void ScriptAdapter_1409bec10();
    void ScriptAdapter_1409bec60();
    void ScriptAdapter_1409becc0();
    void ScriptAdapter_1409bed20();
    void ScriptAdapter_1409bed80();
    void ScriptAdapter_1409bede0();
    void ScriptAdapter_1409bee60();
    void ScriptAdapter_1409beeb0();
    void ScriptAdapter_1409bef30();
    void ScriptAdapter_1409befd0();
    void ScriptAdapter_1409bf070();
    void ScriptAdapter_1409bf0d0();
    void ScriptAdapter_1409bf140();
    void ScriptAdapter_1409bf1b0();
    void ScriptAdapter_1409bf220();
    void ScriptAdapter_1409bf2d0();
    void ScriptAdapter_1409bf340();
    void ScriptAdapter_1409bf3b0();
    void ScriptAdapter_1409bf430();
    void ScriptAdapter_1409bf500();
    void ScriptAdapter_1409bf570();
    void ScriptAdapter_1409bf5f0();
    void ScriptAdapter_1409bf6c0();
    void ScriptAdapter_1409bf790();
    void ScriptAdapter_1409bf880();
    void ScriptAdapter_1409bf8f0();
    void ScriptAdapter_1409bf950();
    void ScriptAdapter_1409bf9b0();
    void ScriptAdapter_1409bfa40();
    void ScriptAdapter_1409bfad0();
    void ScriptAdapter_1409bfb30();
    void ScriptAdapter_1409bfbc0();
    void ScriptAdapter_1409bfc20();
    void ScriptAdapter_1409bfca0();
    void ScriptAdapter_1409bfd50();
    void ScriptAdapter_1409bfdb0();
    void ScriptAdapter_1409bfe10();
    void ScriptAdapter_1409bfe70();
    void ScriptAdapter_1409bfed0();
    void ScriptAdapter_1409bff30();
    void ScriptAdapter_1409bff90();
    void ScriptAdapter_1409bffe0();
    void ScriptAdapter_1409c0030();
    void ScriptAdapter_1409c00e0();
    void ScriptAdapter_1409c0190();
    void ScriptAdapter_1409c0200();
    void ScriptAdapter_1409c0270();
    void ScriptAdapter_1409c0300();
    void ScriptAdapter_1409c0350();
    void ScriptAdapter_1409c03b0();
    void ScriptAdapter_1409c0410();
    void ScriptAdapter_1409c04d0();
    void ScriptAdapter_1409c0590();
    void ScriptAdapter_1409c0640();
    void ScriptAdapter_1409c06b0();
    void ScriptAdapter_1409c0760();
    void ScriptAdapter_1409c0810();
    void ScriptAdapter_1409c0880();
    void ScriptAdapter_1409c08f0();
    void ScriptAdapter_1409c0940();
    void ScriptAdapter_1409c09b0();
    void ScriptAdapter_1409c0a20();
    void ScriptAdapter_1409c0a90();
    void ScriptAdapter_1409c0b50();
    void ScriptAdapter_1409c0bd0();
    void ScriptAdapter_1409c0c40();
    void ScriptAdapter_1409c0cb0();
    void ScriptAdapter_1409c0d20();
    void ScriptAdapter_1409c0d90();
    void ScriptAdapter_1409c0e00();
    void ScriptAdapter_1409c0e80();
    void ScriptAdapter_1409c0f30();
    void ScriptAdapter_1409c0fd0();
    void ScriptAdapter_1409c1060();
    void ScriptAdapter_1409c10d0();
    void ScriptAdapter_1409c1140();
    void ScriptAdapter_1409c11f0();
    void ScriptAdapter_1409c12c0();
    void ScriptAdapter_1409c1330();
    void ScriptAdapter_1409c13a0();
    void ScriptAdapter_1409c1410();
    void ScriptAdapter_1409c1480();
    void ScriptAdapter_1409c1530();
    void ScriptAdapter_1409c15b0();
    void ScriptAdapter_1409c1630();
    void ScriptAdapter_1409c16b0();
    void ScriptAdapter_1409c1730();
    void ScriptAdapter_1409c17b0();
    void ScriptAdapter_1409c1830();
    void ScriptAdapter_1409c18b0();
    void ScriptAdapter_1409c1910();
    void ScriptAdapter_1409c1970();
    void ScriptAdapter_1409c19d0();
    void ScriptAdapter_1409c1a20();
    void ScriptAdapter_1409c1ac0();
    void ScriptAdapter_1409c1b80();
    void ScriptAdapter_1409c1c40();
    void ScriptAdapter_1409c1d00();
    void ScriptAdapter_1409c1dc0();
    void ScriptAdapter_1409c1e50();
    void ScriptAdapter_1409c1ec0();
    void ScriptAdapter_1409c1f70();
    void ScriptAdapter_1409c2020();
    void ScriptAdapter_1409c20d0();
    void ScriptAdapter_1409c21a0();
    void ScriptAdapter_1409c2270();
    void ScriptAdapter_1409c2320();
    void ScriptAdapter_1409c23d0();
    void ScriptAdapter_1409c24a0();
    void ScriptAdapter_1409c2570();
    void ScriptAdapter_1409c2620();
    void ScriptAdapter_1409c26d0();
    void ScriptAdapter_1409c2780();
    void ScriptAdapter_1409c2830();
    void ScriptAdapter_1409c28e0();
    void ScriptAdapter_1409c2990();
    void ScriptAdapter_1409c2a00();
    void ScriptAdapter_1409c2a50();
    void ScriptAdapter_1409c2aa0();
    void ScriptAdapter_1409c2b00();
    void ScriptAdapter_1409c2b50();
    void ScriptAdapter_1409c2ba0();
    void ScriptAdapter_1409c2c50();
    void ScriptAdapter_1409c2cf0();
    void ScriptAdapter_1409c2d70();
    void ScriptAdapter_1409c2e20();
    void ScriptAdapter_1409c2eb0();
    void ScriptAdapter_1409c2f40();
    void ScriptAdapter_1409c2fd0();
    void ScriptAdapter_1409c3080();
    void ScriptAdapter_1409c30f0();
    void ScriptAdapter_1409c3150();
    void ScriptAdapter_1409c31a0();
    void ScriptAdapter_1409c3200();
    void ScriptAdapter_1409c3250();
    void ScriptAdapter_1409c32a0();
}

static __forceinline void BindHudElemMemberFunc(
    FuncVec* vec, const char* name, const char* scriptName, const char* desc,
    const char* retType, const char* argTypes,
    void (*helper)(ScriptFuncBinding*, bool, MemberFuncPtr),
    void (*memfn)(), void (*adapter)())
{
    ScriptFuncBinding* b = &vec->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(vec)];
    b->m_pszDescription = desc;
    b->m_pParamTypes = nullptr;
    b->m_nParamCount = 0;
    b->m_bIsStatic = 0;
    b->m_pszReturnType = retType;
    b->m_pszScriptName = name;
    b->m_pszFunction = scriptName;
    b->m_pszArgTypes = argTypes;
    b->m_nFlags = 0;
    helper(b, false, MemberFuncPtr(reinterpret_cast<void*>(memfn)));
    b->m_pAdapter = reinterpret_cast<void*>(adapter);
}

// @decomp va=0x140988000 symbol=HudElem_InitScriptBindings status=cleaned name=CClientScriptHudElement_InitScriptBindings subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_InitScriptBindings()
{
    if (g_bHudElemBindingsInitialized_16A2EAB90)
        return;
    g_HudElemScriptClassDesc_142337A70.m_pszDescription = "Hud Element Control";
    g_HudElemScriptClassDesc_142337A70.m_pszScriptName = "CClientHudElement";
    g_HudElemScriptClassDesc_142337A70.m_pszClassName = "CClientScriptHudElement";
    g_bHudElemBindingsInitialized_16A2EAB90 = 1;
    g_HudElemScriptClassDesc_142337A70.m_pBaseClass = nullptr;
    g_HudElemScriptClassDesc_142337A70.m_pNext = nullptr;
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Destroy a hud element.";
        b->m_pszScriptName = "Destroy";
        b->m_pszFunction = "Destroy";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c32a0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Reveal a hud element.";
        b->m_pszScriptName = "Show";
        b->m_pszFunction = "Show";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c3250);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Hide a hud element.";
        b->m_pszScriptName = "Hide";
        b->m_pszFunction = "Hide";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c3200);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetVisible", "SetVisible", "Set visibility of a hud element.", nullptr, nullptr, Script_DeduceMemberFunc_140698ea0, HudElem_14097dd20, ScriptAdapter_1409c31a0);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Refresh the visibility a hud element.";
        b->m_pszScriptName = "UpdateVisibility";
        b->m_pszFunction = "UpdateVisibility";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c3150);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Returns whether the given hud element is currently visible.";
        b->m_pszScriptName = "IsVisible";
        b->m_pszFunction = "IsVisible";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c30f0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetVisGroupID", "SetVisGroupID", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_14097de60, ScriptAdapter_1409c3080);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetVisGroupID";
        b->m_pszFunction = "GetVisGroupID";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2fd0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetHudName";
        b->m_pszFunction = "Script_GetHudName";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2f40);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 34;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetScriptID";
        b->m_pszFunction = "Script_GetScriptID";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2eb0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 34;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Set the auto text settings for this HUD element";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_pszScriptName = "SetAutoText";
        b->m_pszFunction = "Script_SetAutoText";
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_1409b0e30(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_14097e170)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2e20);
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetAutoTextWithAlternates", "Script_SetAutoTextWithAlternates", "Set the auto text settings for this HUD element", nullptr, nullptr, Script_DeduceMemberFunc_1409b0f00, HudElem_14097e1f0, ScriptAdapter_1409c2d70);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetAutoTextVector", "Script_SetAutoTextVector", "Set the auto text settings for this HUD element", nullptr, nullptr, Script_DeduceMemberFunc_1409b1020, HudElem_14097e390, ScriptAdapter_1409c2cf0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetAutoTextEntity", "Script_SetAutoTextEntity", "Set the auto text settings for this HUD element", nullptr, nullptr, Script_DeduceMemberFunc_1409b10f0, HudElem_14097e680, ScriptAdapter_1409c2c50);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetAutoTextCountTo", "Script_SetAutoTextCountTo", "Set the auto text settings for this HUD element. ( localization token, HATT type, start value, end value, transition time )", nullptr, nullptr, Script_DeduceMemberFunc_1409b11c0, HudElem_14097e9b0, ScriptAdapter_1409c2ba0);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Enable the auto text updating";
        b->m_pszScriptName = "EnableAutoText";
        b->m_pszFunction = "Script_EnableAutoText";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2b50);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Disable the auto text updating";
        b->m_pszScriptName = "DisableAutoText";
        b->m_pszFunction = "Script_DisableAutoText";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2b00);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Returns true if an auto text has been set for it and it is enabled";
        b->m_pszScriptName = "IsAutoText";
        b->m_pszFunction = "Script_IsAutoText";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2aa0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Enable replacing key bindings with the actual key";
        b->m_pszScriptName = "EnableKeyBindingIcons";
        b->m_pszFunction = "Script_EnableKeyBindingIcons";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2a50);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Disable replacing key bindings with the actual key";
        b->m_pszScriptName = "DisableKeyBindingIcons";
        b->m_pszFunction = "Script_DisableKeyBindingIcons";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2a00);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetKeyBindingIconScale", "Script_SetKeyBindingIconScale", "Scale key binding icon sizes by this amount", nullptr, nullptr, Script_DeduceMemberFunc_1406993d0, HudElem_14097ee90, ScriptAdapter_1409c2990);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetWidth";
        b->m_pszFunction = "GetWidth";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c28e0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetHeight";
        b->m_pszFunction = "GetHeight";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2830);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetX";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_pszFunction = "GetX";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2780);
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetY";
        b->m_pszFunction = "GetY";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c26d0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetAbsX";
        b->m_pszFunction = "GetAbsX";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2620);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetAbsY";
        b->m_pszFunction = "GetAbsY";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2570);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetAbsPos";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_pszFunction = "GetAbsPos";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c24a0);
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetParentRelativePos";
        b->m_pszFunction = "GetParentRelativePos";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c23d0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseWidth";
        b->m_pszFunction = "GetBaseWidth";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2320);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseHeight";
        b->m_pszFunction = "GetBaseHeight";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2270);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBasePos";
        b->m_pszFunction = "GetBasePos";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c21a0);
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseSize";
        b->m_pszFunction = "GetBaseSize";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c20d0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseX";
        b->m_pszFunction = "GetBaseX";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c2020);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseY";
        b->m_pszFunction = "GetBaseY";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c1f70);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetCursorPriority";
        b->m_pszFunction = "GetCursorPriority";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c1ec0);
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetClampToScreen", "SetClampToScreen", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_1409806a0, ScriptAdapter_1409c1e50);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetClampBounds", "SetClampBounds", "", nullptr, nullptr, Script_DeduceMemberFunc_1406995a0, HudElem_140980ba0, ScriptAdapter_1409c1dc0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetWorldSpaceScale", "SetWorldSpaceScale", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b12c0, HudElem_140980720, ScriptAdapter_1409c1d00);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetADSFade", "SetADSFade", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b12c0, HudElem_140980790, ScriptAdapter_1409c1c40);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetDistanceFade", "SetDistanceFade", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b12c0, HudElem_140980910, ScriptAdapter_1409c1b80);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetFOVFade", "SetFOVFade", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b12c0, HudElem_140980850, ScriptAdapter_1409c1ac0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetPulsate", "SetPulsate", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b13c0, HudElem_1409809d0, ScriptAdapter_1409c1a20);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "ClearPulsate";
        b->m_pszFunction = "ClearPulsate";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c19d0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetOffscreenArrow", "SetOffscreenArrow", "", nullptr, nullptr, Script_DeduceMemberFunc_140698ea0, HudElem_140980c00, ScriptAdapter_1409c1970);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsOnScreen";
        b->m_pszFunction = "IsOnScreen";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c1910);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsLabel";
        b->m_pszFunction = "IsLabel";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c18b0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "SetNavUp";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_pszFunction = "SetNavUp";
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_1407a6b70(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140982140)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c1830);
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetNavDown", "SetNavDown", "", nullptr, nullptr, Script_DeduceMemberFunc_1407a6b70, HudElem_1409821f0, ScriptAdapter_1409c17b0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetNavLeft", "SetNavLeft", "", nullptr, nullptr, Script_DeduceMemberFunc_1407a6b70, HudElem_1409822a0, ScriptAdapter_1409c1730);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetNavRight", "SetNavRight", "", nullptr, nullptr, Script_DeduceMemberFunc_1407a6b70, HudElem_140982350, ScriptAdapter_1409c16b0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBaseSize", "SetBaseSize", "", nullptr, nullptr, Script_DeduceMemberFunc_140698f10, HudElem_140981400, ScriptAdapter_1409c1630);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetTextTypeWriter", "SetTextTypeWriter", "", nullptr, nullptr, Script_DeduceMemberFunc_140698c40, HudElem_1409866b0, ScriptAdapter_1409c15b0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBasePos", "SetBasePos", "", nullptr, nullptr, Script_DeduceMemberFunc_140698f10, HudElem_140981380, ScriptAdapter_1409c1530);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBaseColor", "SetBaseColor", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b1490, HudElem_140981ec0, ScriptAdapter_1409c1480);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetX", "SetX", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_1409818d0, ScriptAdapter_1409c1410);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetY", "SetY", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_1409819b0, ScriptAdapter_1409c13a0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "OffsetX", "OffsetX", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140981a90, ScriptAdapter_1409c1330);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "OffsetY", "OffsetY", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140981c40, ScriptAdapter_1409c12c0);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseColor";
        b->m_pszFunction = "GetBaseColor";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c11f0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseAlpha";
        b->m_pszFunction = "GetBaseAlpha";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c1140);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetCursorPriority", "SetCursorPriority", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140981d60, ScriptAdapter_1409c10d0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarProgress", "SetBarProgress", "", nullptr, nullptr, Script_DeduceMemberFunc_1406993d0, HudElem_14097f9b0, ScriptAdapter_1409c1060);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarProgressAndRate", "SetBarProgressAndRate", "", nullptr, nullptr, Script_DeduceMemberFunc_1406995a0, HudElem_14097fa60, ScriptAdapter_1409c0fd0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarProgressOverTime", "SetBarProgressOverTime", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b13c0, HudElem_14097fb70, ScriptAdapter_1409c0f30);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBarProgress";
        b->m_pszFunction = "GetBarProgress";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c0e80);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 1;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarSegmentInfo", "SetBarSegmentInfo", "", nullptr, nullptr, Script_DeduceMemberFunc_140698f10, HudElem_14097fd60, ScriptAdapter_1409c0e00);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarInset", "SetBarInset", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_14097fe10, ScriptAdapter_1409c0d90);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarMargin", "SetBarMargin", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_14097fef0, ScriptAdapter_1409c0d20);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_pszScriptName = "SetBarProgressDirection";
        b->m_pszFunction = "SetBarProgressDirection";
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_140698290(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_14097ffd0)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c0cb0);
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarSegmentFill", "SetBarSegmentFill", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140980070, ScriptAdapter_1409c0c40);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarProgressSource", "SetBarProgressSource", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140980110, ScriptAdapter_1409c0bd0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarProgressSourceEntity", "SetBarProgressSourceEntity", "", nullptr, nullptr, Script_DeduceMemberFunc_1406997e0, HudElem_140980230, ScriptAdapter_1409c0b50);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarProgressRemap", "SetBarProgressRemap", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b12c0, HudElem_1409802f0, ScriptAdapter_1409c0a90);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarChangeStyle", "SetBarChangeStyle", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140980400, ScriptAdapter_1409c0a20);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarChangeDir", "SetBarChangeDir", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140980540, ScriptAdapter_1409c09b0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBarChangeDuration", "SetBarChangeDuration", "", nullptr, nullptr, Script_DeduceMemberFunc_1406993d0, HudElem_1409804a0, ScriptAdapter_1409c0940);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_pszScriptName = "ReturnToBaseColor";
        b->m_pszFunction = "ReturnToBaseColor";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c08f0);
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Sets the color of an element with components (red, green, blue, alpha) given as 0-255 values.";
        b->m_pParamTypes = ".....";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "";
        b->m_pszScriptName = "SetColor";
        b->m_pszFunction = "Script_SetColor";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1590);
        b->m_nParamCount = 3;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Sets the background color of an element with components (red, green, blue, alpha) given as 0-255 values.";
        b->m_pParamTypes = ".....";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "";
        b->m_pszScriptName = "SetColorBG";
        b->m_pszFunction = "Script_SetColorBG";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b15e0);
        b->m_nParamCount = 3;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetAlpha", "Script_SetAlpha", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140982a60, ScriptAdapter_1409c0880);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetPanelAlpha", "Script_SetPanelAlpha", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140982b30, ScriptAdapter_1409c0810);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetPanelAlpha";
        b->m_pszFunction = "Script_GetPanelAlpha";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c0760);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetAlpha";
        b->m_pszFunction = "GetAlpha";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c06b0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetBaseAlpha", "SetBaseAlpha", "", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140982040, ScriptAdapter_1409c0640);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Get the estimated drawn width of this label.";
        b->m_pszScriptName = "GetTextWidth";
        b->m_pszFunction = "GetTextWidth";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c0590);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetEntity", "Script_SetEntity", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b1630, HudElem_140983cb0, ScriptAdapter_1409c04d0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetEntityOverhead", "Script_SetEntityOverhead", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b1630, HudElem_140983d40, ScriptAdapter_1409c0410);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetHideOnEntityOverheadCloak", "SetHideOnEntityOverheadCloak", "", nullptr, nullptr, Script_DeduceMemberFunc_140698ea0, HudElem_14095bf30, ScriptAdapter_1409c03b0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetOrigin", "SetOrigin", "", nullptr, nullptr, Script_DeduceMemberFunc_140699c90, HudElem_140983fd0, ScriptAdapter_1409c0350);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "ClearWorldOrigin";
        b->m_pszFunction = "ClearWorldOrigin";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c0300);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetScale", "SetScale", "", nullptr, nullptr, Script_DeduceMemberFunc_1406995a0, HudElem_140984d60, ScriptAdapter_1409c0270);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetScaleX", "SetScaleX", "", nullptr, nullptr, Script_DeduceMemberFunc_1406993d0, HudElem_140984ee0, ScriptAdapter_1409c0200);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetScaleY", "SetScaleY", "", nullptr, nullptr, Script_DeduceMemberFunc_1406993d0, HudElem_140985030, ScriptAdapter_1409c0190);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetScaleX";
        b->m_pszFunction = "GetScaleX";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c00e0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 1;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetScaleY";
        b->m_pszFunction = "GetScaleY";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409c0030);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 1;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "ReturnToBasePos";
        b->m_pszFunction = "ReturnToBasePos";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bffe0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "ReturnToBaseSize";
        b->m_pszFunction = "ReturnToBaseSize";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bff90);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsSelected";
        b->m_pszFunction = "IsSelected";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bff30);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsLocked";
        b->m_pszFunction = "IsLocked";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bfed0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pParamTypes = nullptr;
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsNew";
        b->m_pszFunction = "IsNew";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bfe70);
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetSelected", "SetSelected", "", nullptr, nullptr, Script_DeduceMemberFunc_140698ea0, HudElem_140984620, ScriptAdapter_1409bfe10);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetLocked", "SetLocked", "", nullptr, nullptr, Script_DeduceMemberFunc_140698ea0, HudElem_140984790, ScriptAdapter_1409bfdb0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetNew", "SetNew", "", nullptr, nullptr, Script_DeduceMemberFunc_140698ea0, HudElem_1409846d0, ScriptAdapter_1409bfd50);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetListSize";
        b->m_pszFunction = "GetListSize";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bfca0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "GetListItem", "GetListItem", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b1730, HudElem_140984920, ScriptAdapter_1409bfc20);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetListSelectedItem";
        b->m_pszFunction = "GetListSelectedItem";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bfbc0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 35;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetListPanelSelectedItem";
        b->m_pszFunction = "GetListPanelSelectedItem";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bfb30);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 34;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetPinSibling", "SetPinSibling", "Sets the pin sibling by name", nullptr, nullptr, Script_DeduceMemberFunc_140698e30, HudElem_140984d00, ScriptAdapter_1409bfad0);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nnni";
        b->m_pszReturnType = "";
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
        b->m_pszArgTypes = "x, y, duration, [interpolator]";
        b->m_pszScriptName = "MoveOverTime";
        b->m_pszFunction = "Script_MoveOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b17a0);
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".iiiini";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "r, g, b, a, duration, [interpolator]";
        b->m_pszScriptName = "ColorOverTime";
        b->m_pszFunction = "Script_ColorOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b17f0);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nnni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "wScale, hScale, duration, [interpolator]";
        b->m_pszScriptName = "ScaleOverTime";
        b->m_pszFunction = "Script_ScaleOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1840);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nnni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "x, y, duration, [interpolator]";
        b->m_pszScriptName = "OffsetOverTime";
        b->m_pszFunction = "Script_OffsetOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1890);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".ini";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "a, duration, [interpolator]";
        b->m_pszScriptName = "FadeOverTime";
        b->m_pszFunction = "Script_FadeOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b18e0);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "ReturnToBasePosOverTime", "ReturnToBasePosOverTime", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b1930, HudElem_1409854d0, ScriptAdapter_1409bfa40);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "ReturnToBaseScaleOverTime", "ReturnToBaseScaleOverTime", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b1930, HudElem_140985b30, ScriptAdapter_1409bf9b0);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "x, duration, [interpolator]";
        b->m_pszScriptName = "SetXOverTime";
        b->m_pszFunction = "Script_SetXOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b19d0);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "y, duration, [interpolator]";
        b->m_pszScriptName = "SetYOverTime";
        b->m_pszFunction = "Script_SetYOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1a20);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "x, duration, [interpolator]";
        b->m_pszScriptName = "OffsetXOverTime";
        b->m_pszFunction = "Script_OffsetXOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1a70);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "y, duration, [interpolator]";
        b->m_pszScriptName = "OffsetYOverTime";
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszFunction = "Script_OffsetYOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1ac0);
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".ni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "duration, [interpolator]";
        b->m_pszScriptName = "HideOverTime";
        b->m_pszFunction = "Script_HideOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1b10);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".iiiinni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "r, g, b, a, duration, delay, [interpolator]";
        b->m_pszScriptName = "ColorOverTimeDelayed";
        b->m_pszFunction = "Script_ColorOverTimeDelayed";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1b60);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".inni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "a, duration, delay, [interpolator]";
        b->m_pszScriptName = "FadeOverTimeDelayed";
        b->m_pszFunction = "Script_FadeOverTimeDelayed";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1bb0);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "RunAnimationScript", "Script_RunAnimationScript", "", nullptr, nullptr, Script_DeduceMemberFunc_140698e30, HudElem_1409868f0, ScriptAdapter_1409bf950);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_ManualFunctions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Set the text of a label element. Optional parameters for localized-string '%s1'-type format vars.";
        b->m_pParamTypes = ".s";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "index, string, [param1, param2, param3...]";
        b->m_pszScriptName = "SetText";
        b->m_pszFunction = "Script_SetText";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409b1c00);
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 1;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Set the image of an imagePanel element.";
        b->m_pszReturnType = "void";
        b->m_pszArgTypes = "asset imageName";
        b->m_pszScriptName = "SetImage";
        b->m_pszFunction = "SetImage";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_140698e30(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140981270)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bf8f0);
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Sets an image in the label on the left side, or right side if the second parameter is true.";
        b->m_pszReturnType = "void";
        b->m_pszArgTypes = "asset imageName, bool rightSide";
        b->m_pszScriptName = "SetLabelImage";
        b->m_pszFunction = "SetLabelImage";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_1408f3db0(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140986990)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bf880);
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "RunAnimationCommand", "RunAnimationCommand", "", nullptr, nullptr, Script_DeduceMemberFunc_1409b1c50, HudElem_1409867d0, ScriptAdapter_1409bf790);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Gets the color of an element as an array with four elements (red, green, blue, alpha).";
        b->m_pszScriptName = "GetColor";
        b->m_pszFunction = "GetColor";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bf6c0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Get the position of the given hud element, as an array with two elements.";
        b->m_pszScriptName = "GetPos";
        b->m_pszFunction = "GetPos";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bf5f0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetPos", "SetPos", "Set the position of the given hud element.", nullptr, nullptr, Script_DeduceMemberFunc_140698f10, HudElem_140981580, ScriptAdapter_1409bf570);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetZ", "SetZ", "Set the Z position of the given hud element.", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140981bb0, ScriptAdapter_1409bf500);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Get the size of the given hud element, as an array with two elements.";
        b->m_pszScriptName = "GetSize";
        b->m_pszFunction = "GetSize";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bf430);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetSize", "SetSize", "Set the size of the given hud element.", nullptr, nullptr, Script_DeduceMemberFunc_140698f10, HudElem_140982da0, ScriptAdapter_1409bf3b0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetWidth", "SetWidth", "Set the width of the given hud element.", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140982ec0, ScriptAdapter_1409bf340);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetHeight", "SetHeight", "Set the height of the given hud element.", nullptr, nullptr, Script_DeduceMemberFunc_140698290, HudElem_140982f70, ScriptAdapter_1409bf2d0);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Get the rotation of the given hud element.";
        b->m_pszScriptName = "GetRotation";
        b->m_pszFunction = "GetRotation";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bf220);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 1;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetRotation", "SetRotation", "Set the rotation of the given hud element.", nullptr, nullptr, Script_DeduceMemberFunc_1406993d0, HudElem_140982ff0, ScriptAdapter_1409bf1b0);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "HudElement", "HudElement", "Gets a child HUD element (for use with CNestedPanel)", nullptr, nullptr, Script_DeduceMemberFunc_1409b1da0, HudElem_14098de40, ScriptAdapter_1409bf140);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "GetChild", "HudElement", "Gets a child HUD element (for use with CNestedPanel)", nullptr, nullptr, Script_DeduceMemberFunc_1409b1da0, HudElem_14098de40, ScriptAdapter_1409bf140);
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "HasChild", "HasChild", "Checks if a child HUD element for a given name exists", nullptr, nullptr, Script_DeduceMemberFunc_140317360, HudElem_14098dfb0, ScriptAdapter_1409bf0d0);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Gets the parent HUD element";
        b->m_pszScriptName = "GetParent";
        b->m_pszFunction = "Script_GetParent";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bf070);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 35;
    }
    ICommandLine* cl = &g_pCommandLineInstance;
    if (!g_bCommandLineInitialized)
        cl = nullptr;
    if (cl->FindParm("-hud_event_handler_typed"))
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        int idx = ScriptFuncVec_AddToTail(v);
        ScriptFuncBinding* b = &v->m_pMemory[idx];
        b->m_pszDescription = "Adds a closure to handle an event such as UIE_CLICK";
        b->m_pszScriptName = "AddEventHandler";
        b->m_pszFunction = "AddEventHandler";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = "void";
        b->m_pszArgTypes = "int eventType, void functionref( var hudelem ) handler";
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_1409b1e10(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140986d10)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409befd0);
        BindHudElemMemberFunc(v, "RemoveEventHandler", "RemoveEventHandler", "Removes a closure that was set to handle an event", "void", "int eventType, void functionref( var hudelem ) handler", Script_DeduceMemberFunc_1409b1e10, HudElem_140986e20, ScriptAdapter_1409bef30);
        {
            ScriptFuncBinding* bs = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
            bs->m_pszDescription = "Sets the callback for commands this element receives";
            bs->m_pszArgTypes = "void functionref( var hudelem, const char* binding ) handler";
            bs->m_pszScriptName = "SetCommandHandler";
            bs->m_pszFunction = "SetCommandHandler";
            bs->m_pParamTypes = nullptr;
            bs->m_nParamCount = 0;
            bs->m_bIsStatic = 0;
            bs->m_pszReturnType = "void";
            bs->m_nFlags = 0;
            Script_DeduceMemberFunc_1407a6b70(bs, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140986bb0)));
            bs->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409beeb0);
        }
        ScriptFuncBinding* b2 = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b2->m_pszReturnType = "void";
        b2->m_pszArgTypes = "void";
        b2->m_pszDescription = "Clears the callback for commands this element receives";
        b2->m_pszScriptName = "ClearCommandHandler";
        b2->m_pszFunction = "ClearCommandHandler";
        b2->m_pParamTypes = nullptr;
        *reinterpret_cast<u64*>(&b2->m_nParamCount) = 0;
        b2->m_bIsStatic = 0;
        b2->m_nFlags = 0;
        b2->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bee60);
    }
    else
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        int idx = ScriptFuncVec_AddToTail(v);
        ScriptFuncBinding* b = &v->m_pMemory[idx];
        b->m_pszDescription = "Adds a closure to handle an event such as UIE_CLICK";
        b->m_pszScriptName = "AddEventHandler";
        b->m_pszFunction = "AddEventHandler";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_1409b1e10(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140986d10)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409befd0);
        BindHudElemMemberFunc(v, "RemoveEventHandler", "RemoveEventHandler", "Removes a closure that was set to handle an event", nullptr, nullptr, Script_DeduceMemberFunc_1409b1e10, HudElem_140986e20, ScriptAdapter_1409bef30);
        BindHudElemMemberFunc(v, "SetCommandHandler", "SetCommandHandler", "Sets the callback for commands this element receives", nullptr, nullptr, Script_DeduceMemberFunc_1407a6b70, HudElem_140986bb0, ScriptAdapter_1409beeb0);
        ScriptFuncBinding* b2 = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b2->m_pszReturnType = nullptr;
        b2->m_pszArgTypes = nullptr;
        b2->m_pszDescription = "Clears the callback for commands this element receives";
        b2->m_pszScriptName = "ClearCommandHandler";
        b2->m_pszFunction = "ClearCommandHandler";
        b2->m_pParamTypes = nullptr;
        *reinterpret_cast<u64*>(&b2->m_nParamCount) = 0;
        b2->m_bIsStatic = 0;
        b2->m_nFlags = 0;
        b2->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bee60);
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Adds a closure to handle keypress events.";
        b->m_pszArgTypes = "bool functionref( var hudelem, int keyId, bool isDown ) handlerFunc";
        b->m_pszScriptName = "AddKeyPressHandler";
        b->m_pszFunction = "AddKeyPressHandler";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = "void";
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_1407a6b70(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140986f40)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bede0);
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Returns whether the element is enabled (can be interacted with)";
        b->m_pszScriptName = "IsEnabled";
        b->m_pszFunction = "IsEnabled";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bed80);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    BindHudElemMemberFunc(&g_HudElemScriptClassDesc_142337A70.m_Functions, "SetEnabled", "SetEnabled", "Sets whether the element is enabled (can be interacted with)", nullptr, nullptr, Script_DeduceMemberFunc_140698ea0, HudElem_1409870e0, ScriptAdapter_1409bed20);
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Returns whether the element has focus";
        b->m_pszScriptName = "IsFocused";
        b->m_pszFunction = "IsFocused";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409becc0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Gives the element focus";
        b->m_pszScriptName = "SetFocused";
        b->m_pszFunction = "SetFocused";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bec60);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Enable spherical warp distortion.";
        b->m_pszScriptName = "WarpEnable";
        b->m_pszFunction = "WarpEnable";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bec10);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Disable spherical warp distortion.";
        b->m_pszScriptName = "WarpDisable";
        b->m_pszFunction = "WarpDisable";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bebc0);
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszScriptName = "GetUTF8Text";
        b->m_pszFunction = "Script_GetUTF8Text";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409beb30);
        b->m_pszDescription = "";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 34;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszScriptName = "SetUTF8Text";
        b->m_pszFunction = "Script_SetUTF8Text";
        b->m_pszDescription = "";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_140698e30(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140987790)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bead0);
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszScriptName = "SelectAll";
        b->m_pszFunction = "Script_SelectAll";
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bea80);
        b->m_pszDescription = "";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Populates a GridButtonListPanel with a given number of RuiButtons.";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszArgTypes = "int numButtons";
        b->m_pszScriptName = "InitGridButtons";
        b->m_pszFunction = "InitGridButtons";
        b->m_pszReturnType = "void";
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_140698290(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140987c30)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409bea10);
    }
    {
        FuncVec* v = &g_HudElemScriptClassDesc_142337A70.m_Functions;
        ScriptFuncBinding* b = &v->m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(v)];
        b->m_pszDescription = "Populates a GridButtonListPanel with a specified number of RuiButtons, rows, and columns.";
        b->m_pszArgTypes = "int numButtons, int rows, int cols";
        b->m_pszScriptName = "InitGridButtonsDetailed";
        b->m_pszFunction = "InitGridButtonsDetailed";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = "void";
        b->m_nFlags = 0;
        Script_DeduceMemberFunc_14069bf70(b, false, MemberFuncPtr(reinterpret_cast<void*>(HudElem_140987ce0)));
        b->m_pAdapter = reinterpret_cast<void*>(ScriptAdapter_1409be970);
    }
}
