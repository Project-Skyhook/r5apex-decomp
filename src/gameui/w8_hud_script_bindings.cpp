#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Script class function bindings for CClientScriptHudElement
// ---------------------------------------------------------------------------

namespace W8HudBindings
{

struct MemberFuncPtr
{
    void* pFn;
    int   adj;
    int   vbo;
    int   vbi;
    __forceinline MemberFuncPtr(void* p) : pFn(p), adj(0), vbo(0), vbi(0) {}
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
    int         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    int         m_nParamCount;     // +0x38
    int         m_nReturnType;     // +0x3c
    u8          pad_40[0x20];
    void*       m_pAdapter;        // +0x60
};

struct FuncVec
{
    ScriptFuncBinding* m_pMemory;
    int AddToTail();
};

struct ScriptClassDesc
{
    const char* m_pszClassName;     // +0x00
    const char* m_pszScriptName;    // +0x08
    const char* m_pszDescription;   // +0x10
    void*       m_pBaseDesc;        // +0x18
    FuncVec     m_FuncBindings;     // +0x20
    FuncVec     m_StaticBindings;   // +0x40
    u8          pad_60[0x10];
    void*       m_pExtra;           // +0x70
};

struct ICommandLine
{
    void** vtbl;
    int FindParm(const char* name)
    {
        return reinterpret_cast<int(*)(void*, const char*)>(vtbl[0x58 / 8])(this, name);
    }
};

} // namespace W8HudBindings

using namespace W8HudBindings;

extern "C"
{
    extern u8 g_bHudBindingsInit_w8sb;
    extern ScriptClassDesc g_HudElemDesc_w8sb;
    extern ICommandLine g_CmdLine_w8sb;
    extern u8 g_bCmdLineValid_w8sb;
    extern FuncVec g_HudElemFuncs2_w8sb;
    int w8sb_vec_add(FuncVec* v);
    void w8sb_deduce_140317360(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_140698290(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_140698c40(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_140698e30(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_140698ea0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_140698f10(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1406993d0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1406995a0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1406997e0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_140699c90(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_14069bf70(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1407a6b70(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1408f3db0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b0e30(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b0f00(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b1020(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b10f0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b11c0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b12c0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b13c0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b1490(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b1630(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b1730(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b1930(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b1c50(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b1da0(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_deduce_1409b1e10(ScriptFuncBinding* b, bool isStatic, MemberFuncPtr fn);
    void w8sb_fn_14095bf30();
    void w8sb_fn_14097dd20();
    void w8sb_fn_14097de60();
    void w8sb_fn_14097e170();
    void w8sb_fn_14097e1f0();
    void w8sb_fn_14097e390();
    void w8sb_fn_14097e680();
    void w8sb_fn_14097e9b0();
    void w8sb_fn_14097ee90();
    void w8sb_fn_14097f9b0();
    void w8sb_fn_14097fa60();
    void w8sb_fn_14097fb70();
    void w8sb_fn_14097fd60();
    void w8sb_fn_14097fe10();
    void w8sb_fn_14097fef0();
    void w8sb_fn_14097ffd0();
    void w8sb_fn_140980070();
    void w8sb_fn_140980110();
    void w8sb_fn_140980230();
    void w8sb_fn_1409802f0();
    void w8sb_fn_140980400();
    void w8sb_fn_1409804a0();
    void w8sb_fn_140980540();
    void w8sb_fn_1409806a0();
    void w8sb_fn_140980720();
    void w8sb_fn_140980790();
    void w8sb_fn_140980850();
    void w8sb_fn_140980910();
    void w8sb_fn_1409809d0();
    void w8sb_fn_140980ba0();
    void w8sb_fn_140980c00();
    void w8sb_fn_140981270();
    void w8sb_fn_140981380();
    void w8sb_fn_140981400();
    void w8sb_fn_140981580();
    void w8sb_fn_1409818d0();
    void w8sb_fn_1409819b0();
    void w8sb_fn_140981a90();
    void w8sb_fn_140981bb0();
    void w8sb_fn_140981c40();
    void w8sb_fn_140981d60();
    void w8sb_fn_140981ec0();
    void w8sb_fn_140982040();
    void w8sb_fn_140982140();
    void w8sb_fn_1409821f0();
    void w8sb_fn_1409822a0();
    void w8sb_fn_140982350();
    void w8sb_fn_140982a60();
    void w8sb_fn_140982b30();
    void w8sb_fn_140982da0();
    void w8sb_fn_140982ec0();
    void w8sb_fn_140982f70();
    void w8sb_fn_140982ff0();
    void w8sb_fn_140983cb0();
    void w8sb_fn_140983d40();
    void w8sb_fn_140983fd0();
    void w8sb_fn_140984620();
    void w8sb_fn_1409846d0();
    void w8sb_fn_140984790();
    void w8sb_fn_140984920();
    void w8sb_fn_140984d00();
    void w8sb_fn_140984d60();
    void w8sb_fn_140984ee0();
    void w8sb_fn_140985030();
    void w8sb_fn_1409854d0();
    void w8sb_fn_140985b30();
    void w8sb_fn_1409866b0();
    void w8sb_fn_1409867d0();
    void w8sb_fn_1409868f0();
    void w8sb_fn_140986990();
    void w8sb_fn_140986bb0();
    void w8sb_fn_140986d10();
    void w8sb_fn_140986e20();
    void w8sb_fn_140986f40();
    void w8sb_fn_1409870e0();
    void w8sb_fn_140987790();
    void w8sb_fn_140987c30();
    void w8sb_fn_140987ce0();
    void w8sb_fn_14098de40();
    void w8sb_fn_14098dfb0();
    void w8sb_ad_1409b1590();
    void w8sb_ad_1409b15e0();
    void w8sb_ad_1409b17a0();
    void w8sb_ad_1409b17f0();
    void w8sb_ad_1409b1840();
    void w8sb_ad_1409b1890();
    void w8sb_ad_1409b18e0();
    void w8sb_ad_1409b19d0();
    void w8sb_ad_1409b1a20();
    void w8sb_ad_1409b1a70();
    void w8sb_ad_1409b1ac0();
    void w8sb_ad_1409b1b10();
    void w8sb_ad_1409b1b60();
    void w8sb_ad_1409b1bb0();
    void w8sb_ad_1409b1c00();
    void w8sb_ad_1409be970();
    void w8sb_ad_1409bea10();
    void w8sb_ad_1409bea80();
    void w8sb_ad_1409bead0();
    void w8sb_ad_1409beb30();
    void w8sb_ad_1409bebc0();
    void w8sb_ad_1409bec10();
    void w8sb_ad_1409bec60();
    void w8sb_ad_1409becc0();
    void w8sb_ad_1409bed20();
    void w8sb_ad_1409bed80();
    void w8sb_ad_1409bede0();
    void w8sb_ad_1409bee60();
    void w8sb_ad_1409beeb0();
    void w8sb_ad_1409bef30();
    void w8sb_ad_1409befd0();
    void w8sb_ad_1409bf070();
    void w8sb_ad_1409bf0d0();
    void w8sb_ad_1409bf140();
    void w8sb_ad_1409bf1b0();
    void w8sb_ad_1409bf220();
    void w8sb_ad_1409bf2d0();
    void w8sb_ad_1409bf340();
    void w8sb_ad_1409bf3b0();
    void w8sb_ad_1409bf430();
    void w8sb_ad_1409bf500();
    void w8sb_ad_1409bf570();
    void w8sb_ad_1409bf5f0();
    void w8sb_ad_1409bf6c0();
    void w8sb_ad_1409bf790();
    void w8sb_ad_1409bf880();
    void w8sb_ad_1409bf8f0();
    void w8sb_ad_1409bf950();
    void w8sb_ad_1409bf9b0();
    void w8sb_ad_1409bfa40();
    void w8sb_ad_1409bfad0();
    void w8sb_ad_1409bfb30();
    void w8sb_ad_1409bfbc0();
    void w8sb_ad_1409bfc20();
    void w8sb_ad_1409bfca0();
    void w8sb_ad_1409bfd50();
    void w8sb_ad_1409bfdb0();
    void w8sb_ad_1409bfe10();
    void w8sb_ad_1409bfe70();
    void w8sb_ad_1409bfed0();
    void w8sb_ad_1409bff30();
    void w8sb_ad_1409bff90();
    void w8sb_ad_1409bffe0();
    void w8sb_ad_1409c0030();
    void w8sb_ad_1409c00e0();
    void w8sb_ad_1409c0190();
    void w8sb_ad_1409c0200();
    void w8sb_ad_1409c0270();
    void w8sb_ad_1409c0300();
    void w8sb_ad_1409c0350();
    void w8sb_ad_1409c03b0();
    void w8sb_ad_1409c0410();
    void w8sb_ad_1409c04d0();
    void w8sb_ad_1409c0590();
    void w8sb_ad_1409c0640();
    void w8sb_ad_1409c06b0();
    void w8sb_ad_1409c0760();
    void w8sb_ad_1409c0810();
    void w8sb_ad_1409c0880();
    void w8sb_ad_1409c08f0();
    void w8sb_ad_1409c0940();
    void w8sb_ad_1409c09b0();
    void w8sb_ad_1409c0a20();
    void w8sb_ad_1409c0a90();
    void w8sb_ad_1409c0b50();
    void w8sb_ad_1409c0bd0();
    void w8sb_ad_1409c0c40();
    void w8sb_ad_1409c0cb0();
    void w8sb_ad_1409c0d20();
    void w8sb_ad_1409c0d90();
    void w8sb_ad_1409c0e00();
    void w8sb_ad_1409c0e80();
    void w8sb_ad_1409c0f30();
    void w8sb_ad_1409c0fd0();
    void w8sb_ad_1409c1060();
    void w8sb_ad_1409c10d0();
    void w8sb_ad_1409c1140();
    void w8sb_ad_1409c11f0();
    void w8sb_ad_1409c12c0();
    void w8sb_ad_1409c1330();
    void w8sb_ad_1409c13a0();
    void w8sb_ad_1409c1410();
    void w8sb_ad_1409c1480();
    void w8sb_ad_1409c1530();
    void w8sb_ad_1409c15b0();
    void w8sb_ad_1409c1630();
    void w8sb_ad_1409c16b0();
    void w8sb_ad_1409c1730();
    void w8sb_ad_1409c17b0();
    void w8sb_ad_1409c1830();
    void w8sb_ad_1409c18b0();
    void w8sb_ad_1409c1910();
    void w8sb_ad_1409c1970();
    void w8sb_ad_1409c19d0();
    void w8sb_ad_1409c1a20();
    void w8sb_ad_1409c1ac0();
    void w8sb_ad_1409c1b80();
    void w8sb_ad_1409c1c40();
    void w8sb_ad_1409c1d00();
    void w8sb_ad_1409c1dc0();
    void w8sb_ad_1409c1e50();
    void w8sb_ad_1409c1ec0();
    void w8sb_ad_1409c1f70();
    void w8sb_ad_1409c2020();
    void w8sb_ad_1409c20d0();
    void w8sb_ad_1409c21a0();
    void w8sb_ad_1409c2270();
    void w8sb_ad_1409c2320();
    void w8sb_ad_1409c23d0();
    void w8sb_ad_1409c24a0();
    void w8sb_ad_1409c2570();
    void w8sb_ad_1409c2620();
    void w8sb_ad_1409c26d0();
    void w8sb_ad_1409c2780();
    void w8sb_ad_1409c2830();
    void w8sb_ad_1409c28e0();
    void w8sb_ad_1409c2990();
    void w8sb_ad_1409c2a00();
    void w8sb_ad_1409c2a50();
    void w8sb_ad_1409c2aa0();
    void w8sb_ad_1409c2b00();
    void w8sb_ad_1409c2b50();
    void w8sb_ad_1409c2ba0();
    void w8sb_ad_1409c2c50();
    void w8sb_ad_1409c2cf0();
    void w8sb_ad_1409c2d70();
    void w8sb_ad_1409c2e20();
    void w8sb_ad_1409c2eb0();
    void w8sb_ad_1409c2f40();
    void w8sb_ad_1409c2fd0();
    void w8sb_ad_1409c3080();
    void w8sb_ad_1409c30f0();
    void w8sb_ad_1409c3150();
    void w8sb_ad_1409c31a0();
    void w8sb_ad_1409c3200();
    void w8sb_ad_1409c3250();
    void w8sb_ad_1409c32a0();
}

static __forceinline void w8sb_bind_member(
    FuncVec* vec, const char* name, const char* scriptName, const char* desc,
    const char* retType, const char* argTypes,
    void (*helper)(ScriptFuncBinding*, bool, MemberFuncPtr),
    void (*memfn)(), void (*adapter)())
{
    ScriptFuncBinding* b = &vec->m_pMemory[w8sb_vec_add(vec)];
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

// @decomp va=0x140988000 symbol=W8_InitHudElemScriptBindings status=matched name=sub_140988000 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_InitHudElemScriptBindings()
{
    if (g_bHudBindingsInit_w8sb)
        return;
    g_HudElemDesc_w8sb.m_pszDescription = "Hud Element Control";
    g_HudElemDesc_w8sb.m_pszClassName = "CClientHudElement";
    g_HudElemDesc_w8sb.m_pszScriptName = "CClientScriptHudElement";
    g_bHudBindingsInit_w8sb = 1;
    g_HudElemDesc_w8sb.m_pBaseDesc = nullptr;
    g_HudElemDesc_w8sb.m_pExtra = nullptr;
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Destroy a hud element.";
        b->m_pszScriptName = "Destroy";
        b->m_pszFunction = "Destroy";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c32a0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Reveal a hud element.";
        b->m_pszScriptName = "Show";
        b->m_pszFunction = "Show";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c3250);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Hide a hud element.";
        b->m_pszScriptName = "Hide";
        b->m_pszFunction = "Hide";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c3200);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetVisible", "SetVisible", "Set visibility of a hud element.", nullptr, nullptr, w8sb_deduce_140698ea0, w8sb_fn_14097dd20, w8sb_ad_1409c31a0);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Refresh the visibility a hud element.";
        b->m_pszScriptName = "UpdateVisibility";
        b->m_pszFunction = "UpdateVisibility";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c3150);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Returns whether the given hud element is currently visible.";
        b->m_pszScriptName = "IsVisible";
        b->m_pszFunction = "IsVisible";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c30f0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetVisGroupID", "SetVisGroupID", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_14097de60, w8sb_ad_1409c3080);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetVisGroupID";
        b->m_pszFunction = "GetVisGroupID";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2fd0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetHudName";
        b->m_pszFunction = "Script_GetHudName";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2f40);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 34;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetScriptID";
        b->m_pszFunction = "Script_GetScriptID";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2eb0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 34;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Set the auto text settings for this HUD element";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_pszScriptName = "SetAutoText";
        b->m_pszFunction = "Script_SetAutoText";
        b->m_nFlags = 0;
        w8sb_deduce_1409b0e30(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_14097e170)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2e20);
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetAutoTextWithAlternates", "Script_SetAutoTextWithAlternates", "Set the auto text settings for this HUD element", nullptr, nullptr, w8sb_deduce_1409b0f00, w8sb_fn_14097e1f0, w8sb_ad_1409c2d70);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetAutoTextVector", "Script_SetAutoTextVector", "Set the auto text settings for this HUD element", nullptr, nullptr, w8sb_deduce_1409b1020, w8sb_fn_14097e390, w8sb_ad_1409c2cf0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetAutoTextEntity", "Script_SetAutoTextEntity", "Set the auto text settings for this HUD element", nullptr, nullptr, w8sb_deduce_1409b10f0, w8sb_fn_14097e680, w8sb_ad_1409c2c50);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetAutoTextCountTo", "Script_SetAutoTextCountTo", "Set the auto text settings for this HUD element. ( localization token, HATT type, start value, end value, transition time )", nullptr, nullptr, w8sb_deduce_1409b11c0, w8sb_fn_14097e9b0, w8sb_ad_1409c2ba0);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Enable the auto text updating";
        b->m_pszScriptName = "EnableAutoText";
        b->m_pszFunction = "Script_EnableAutoText";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2b50);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Disable the auto text updating";
        b->m_pszScriptName = "DisableAutoText";
        b->m_pszFunction = "Script_DisableAutoText";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2b00);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Returns true if an auto text has been set for it and it is enabled";
        b->m_pszScriptName = "IsAutoText";
        b->m_pszFunction = "Script_IsAutoText";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2aa0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Enable replacing key bindings with the actual key";
        b->m_pszScriptName = "EnableKeyBindingIcons";
        b->m_pszFunction = "Script_EnableKeyBindingIcons";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2a50);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Disable replacing key bindings with the actual key";
        b->m_pszScriptName = "DisableKeyBindingIcons";
        b->m_pszFunction = "Script_DisableKeyBindingIcons";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2a00);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetKeyBindingIconScale", "Script_SetKeyBindingIconScale", "Scale key binding icon sizes by this amount", nullptr, nullptr, w8sb_deduce_1406993d0, w8sb_fn_14097ee90, w8sb_ad_1409c2990);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetWidth";
        b->m_pszFunction = "GetWidth";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c28e0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetHeight";
        b->m_pszFunction = "GetHeight";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2830);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetX";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_pszFunction = "GetX";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2780);
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetY";
        b->m_pszFunction = "GetY";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c26d0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetAbsX";
        b->m_pszFunction = "GetAbsX";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2620);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetAbsY";
        b->m_pszFunction = "GetAbsY";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2570);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetAbsPos";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_pszFunction = "GetAbsPos";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c24a0);
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetParentRelativePos";
        b->m_pszFunction = "GetParentRelativePos";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c23d0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseWidth";
        b->m_pszFunction = "GetBaseWidth";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2320);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseHeight";
        b->m_pszFunction = "GetBaseHeight";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2270);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBasePos";
        b->m_pszFunction = "GetBasePos";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c21a0);
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseSize";
        b->m_pszFunction = "GetBaseSize";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c20d0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseX";
        b->m_pszFunction = "GetBaseX";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c2020);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseY";
        b->m_pszFunction = "GetBaseY";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c1f70);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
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
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c1ec0);
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetClampToScreen", "SetClampToScreen", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_1409806a0, w8sb_ad_1409c1e50);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetClampBounds", "SetClampBounds", "", nullptr, nullptr, w8sb_deduce_1406995a0, w8sb_fn_140980ba0, w8sb_ad_1409c1dc0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetWorldSpaceScale", "SetWorldSpaceScale", "", nullptr, nullptr, w8sb_deduce_1409b12c0, w8sb_fn_140980720, w8sb_ad_1409c1d00);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetADSFade", "SetADSFade", "", nullptr, nullptr, w8sb_deduce_1409b12c0, w8sb_fn_140980790, w8sb_ad_1409c1c40);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetDistanceFade", "SetDistanceFade", "", nullptr, nullptr, w8sb_deduce_1409b12c0, w8sb_fn_140980910, w8sb_ad_1409c1b80);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetFOVFade", "SetFOVFade", "", nullptr, nullptr, w8sb_deduce_1409b12c0, w8sb_fn_140980850, w8sb_ad_1409c1ac0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetPulsate", "SetPulsate", "", nullptr, nullptr, w8sb_deduce_1409b13c0, w8sb_fn_1409809d0, w8sb_ad_1409c1a20);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "ClearPulsate";
        b->m_pszFunction = "ClearPulsate";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c19d0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetOffscreenArrow", "SetOffscreenArrow", "", nullptr, nullptr, w8sb_deduce_140698ea0, w8sb_fn_140980c00, w8sb_ad_1409c1970);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsOnScreen";
        b->m_pszFunction = "IsOnScreen";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c1910);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsLabel";
        b->m_pszFunction = "IsLabel";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c18b0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "SetNavUp";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_pszFunction = "SetNavUp";
        b->m_nFlags = 0;
        w8sb_deduce_1407a6b70(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140982140)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c1830);
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetNavDown", "SetNavDown", "", nullptr, nullptr, w8sb_deduce_1407a6b70, w8sb_fn_1409821f0, w8sb_ad_1409c17b0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetNavLeft", "SetNavLeft", "", nullptr, nullptr, w8sb_deduce_1407a6b70, w8sb_fn_1409822a0, w8sb_ad_1409c1730);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetNavRight", "SetNavRight", "", nullptr, nullptr, w8sb_deduce_1407a6b70, w8sb_fn_140982350, w8sb_ad_1409c16b0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBaseSize", "SetBaseSize", "", nullptr, nullptr, w8sb_deduce_140698f10, w8sb_fn_140981400, w8sb_ad_1409c1630);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetTextTypeWriter", "SetTextTypeWriter", "", nullptr, nullptr, w8sb_deduce_140698c40, w8sb_fn_1409866b0, w8sb_ad_1409c15b0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBasePos", "SetBasePos", "", nullptr, nullptr, w8sb_deduce_140698f10, w8sb_fn_140981380, w8sb_ad_1409c1530);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBaseColor", "SetBaseColor", "", nullptr, nullptr, w8sb_deduce_1409b1490, w8sb_fn_140981ec0, w8sb_ad_1409c1480);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetX", "SetX", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_1409818d0, w8sb_ad_1409c1410);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetY", "SetY", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_1409819b0, w8sb_ad_1409c13a0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "OffsetX", "OffsetX", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140981a90, w8sb_ad_1409c1330);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "OffsetY", "OffsetY", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140981c40, w8sb_ad_1409c12c0);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseColor";
        b->m_pszFunction = "GetBaseColor";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c11f0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBaseAlpha";
        b->m_pszFunction = "GetBaseAlpha";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c1140);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetCursorPriority", "SetCursorPriority", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140981d60, w8sb_ad_1409c10d0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarProgress", "SetBarProgress", "", nullptr, nullptr, w8sb_deduce_1406993d0, w8sb_fn_14097f9b0, w8sb_ad_1409c1060);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarProgressAndRate", "SetBarProgressAndRate", "", nullptr, nullptr, w8sb_deduce_1406995a0, w8sb_fn_14097fa60, w8sb_ad_1409c0fd0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarProgressOverTime", "SetBarProgressOverTime", "", nullptr, nullptr, w8sb_deduce_1409b13c0, w8sb_fn_14097fb70, w8sb_ad_1409c0f30);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetBarProgress";
        b->m_pszFunction = "GetBarProgress";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c0e80);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 1;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarSegmentInfo", "SetBarSegmentInfo", "", nullptr, nullptr, w8sb_deduce_140698f10, w8sb_fn_14097fd60, w8sb_ad_1409c0e00);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarInset", "SetBarInset", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_14097fe10, w8sb_ad_1409c0d90);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarMargin", "SetBarMargin", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_14097fef0, w8sb_ad_1409c0d20);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_pszScriptName = "SetBarProgressDirection";
        b->m_pszFunction = "SetBarProgressDirection";
        b->m_nFlags = 0;
        w8sb_deduce_140698290(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_14097ffd0)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c0cb0);
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarSegmentFill", "SetBarSegmentFill", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140980070, w8sb_ad_1409c0c40);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarProgressSource", "SetBarProgressSource", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140980110, w8sb_ad_1409c0bd0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarProgressSourceEntity", "SetBarProgressSourceEntity", "", nullptr, nullptr, w8sb_deduce_1406997e0, w8sb_fn_140980230, w8sb_ad_1409c0b50);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarProgressRemap", "SetBarProgressRemap", "", nullptr, nullptr, w8sb_deduce_1409b12c0, w8sb_fn_1409802f0, w8sb_ad_1409c0a90);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarChangeStyle", "SetBarChangeStyle", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140980400, w8sb_ad_1409c0a20);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarChangeDir", "SetBarChangeDir", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140980540, w8sb_ad_1409c09b0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBarChangeDuration", "SetBarChangeDuration", "", nullptr, nullptr, w8sb_deduce_1406993d0, w8sb_fn_1409804a0, w8sb_ad_1409c0940);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_pszScriptName = "ReturnToBaseColor";
        b->m_pszFunction = "ReturnToBaseColor";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c08f0);
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Sets the color of an element with components (red, green, blue, alpha) given as 0-255 values.";
        b->m_pParamTypes = ".....";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "";
        b->m_pszScriptName = "SetColor";
        b->m_pszFunction = "Script_SetColor";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1590);
        b->m_nParamCount = 3;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Sets the background color of an element with components (red, green, blue, alpha) given as 0-255 values.";
        b->m_pParamTypes = ".....";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "";
        b->m_pszScriptName = "SetColorBG";
        b->m_pszFunction = "Script_SetColorBG";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b15e0);
        b->m_nParamCount = 3;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetAlpha", "Script_SetAlpha", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140982a60, w8sb_ad_1409c0880);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetPanelAlpha", "Script_SetPanelAlpha", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140982b30, w8sb_ad_1409c0810);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetPanelAlpha";
        b->m_pszFunction = "Script_GetPanelAlpha";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c0760);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetAlpha";
        b->m_pszFunction = "GetAlpha";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c06b0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetBaseAlpha", "SetBaseAlpha", "", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140982040, w8sb_ad_1409c0640);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Get the estimated drawn width of this label.";
        b->m_pszScriptName = "GetTextWidth";
        b->m_pszFunction = "GetTextWidth";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c0590);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetEntity", "Script_SetEntity", "", nullptr, nullptr, w8sb_deduce_1409b1630, w8sb_fn_140983cb0, w8sb_ad_1409c04d0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetEntityOverhead", "Script_SetEntityOverhead", "", nullptr, nullptr, w8sb_deduce_1409b1630, w8sb_fn_140983d40, w8sb_ad_1409c0410);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetHideOnEntityOverheadCloak", "SetHideOnEntityOverheadCloak", "", nullptr, nullptr, w8sb_deduce_140698ea0, w8sb_fn_14095bf30, w8sb_ad_1409c03b0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetOrigin", "SetOrigin", "", nullptr, nullptr, w8sb_deduce_140699c90, w8sb_fn_140983fd0, w8sb_ad_1409c0350);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "ClearWorldOrigin";
        b->m_pszFunction = "ClearWorldOrigin";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c0300);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetScale", "SetScale", "", nullptr, nullptr, w8sb_deduce_1406995a0, w8sb_fn_140984d60, w8sb_ad_1409c0270);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetScaleX", "SetScaleX", "", nullptr, nullptr, w8sb_deduce_1406993d0, w8sb_fn_140984ee0, w8sb_ad_1409c0200);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetScaleY", "SetScaleY", "", nullptr, nullptr, w8sb_deduce_1406993d0, w8sb_fn_140985030, w8sb_ad_1409c0190);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetScaleX";
        b->m_pszFunction = "GetScaleX";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c00e0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 1;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetScaleY";
        b->m_pszFunction = "GetScaleY";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409c0030);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 1;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "ReturnToBasePos";
        b->m_pszFunction = "ReturnToBasePos";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bffe0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "ReturnToBaseSize";
        b->m_pszFunction = "ReturnToBaseSize";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bff90);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsSelected";
        b->m_pszFunction = "IsSelected";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bff30);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsLocked";
        b->m_pszFunction = "IsLocked";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bfed0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pParamTypes = nullptr;
        b->m_pszDescription = "";
        b->m_pszScriptName = "IsNew";
        b->m_pszFunction = "IsNew";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bfe70);
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetSelected", "SetSelected", "", nullptr, nullptr, w8sb_deduce_140698ea0, w8sb_fn_140984620, w8sb_ad_1409bfe10);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetLocked", "SetLocked", "", nullptr, nullptr, w8sb_deduce_140698ea0, w8sb_fn_140984790, w8sb_ad_1409bfdb0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetNew", "SetNew", "", nullptr, nullptr, w8sb_deduce_140698ea0, w8sb_fn_1409846d0, w8sb_ad_1409bfd50);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetListSize";
        b->m_pszFunction = "GetListSize";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bfca0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 5;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "GetListItem", "GetListItem", "", nullptr, nullptr, w8sb_deduce_1409b1730, w8sb_fn_140984920, w8sb_ad_1409bfc20);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetListSelectedItem";
        b->m_pszFunction = "GetListSelectedItem";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bfbc0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 35;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pszScriptName = "GetListPanelSelectedItem";
        b->m_pszFunction = "GetListPanelSelectedItem";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bfb30);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 34;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetPinSibling", "SetPinSibling", "Sets the pin sibling by name", nullptr, nullptr, w8sb_deduce_140698e30, w8sb_fn_140984d00, w8sb_ad_1409bfad0);
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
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
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b17a0);
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".iiiini";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "r, g, b, a, duration, [interpolator]";
        b->m_pszScriptName = "ColorOverTime";
        b->m_pszFunction = "Script_ColorOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b17f0);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nnni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "wScale, hScale, duration, [interpolator]";
        b->m_pszScriptName = "ScaleOverTime";
        b->m_pszFunction = "Script_ScaleOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1840);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nnni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "x, y, duration, [interpolator]";
        b->m_pszScriptName = "OffsetOverTime";
        b->m_pszFunction = "Script_OffsetOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1890);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".ini";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "a, duration, [interpolator]";
        b->m_pszScriptName = "FadeOverTime";
        b->m_pszFunction = "Script_FadeOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b18e0);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "ReturnToBasePosOverTime", "ReturnToBasePosOverTime", "", nullptr, nullptr, w8sb_deduce_1409b1930, w8sb_fn_1409854d0, w8sb_ad_1409bfa40);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "ReturnToBaseScaleOverTime", "ReturnToBaseScaleOverTime", "", nullptr, nullptr, w8sb_deduce_1409b1930, w8sb_fn_140985b30, w8sb_ad_1409bf9b0);
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "x, duration, [interpolator]";
        b->m_pszScriptName = "SetXOverTime";
        b->m_pszFunction = "Script_SetXOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b19d0);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "y, duration, [interpolator]";
        b->m_pszScriptName = "SetYOverTime";
        b->m_pszFunction = "Script_SetYOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1a20);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "x, duration, [interpolator]";
        b->m_pszScriptName = "OffsetXOverTime";
        b->m_pszFunction = "Script_OffsetXOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1a70);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".nni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "y, duration, [interpolator]";
        b->m_pszScriptName = "OffsetYOverTime";
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszFunction = "Script_OffsetYOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1ac0);
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".ni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "duration, [interpolator]";
        b->m_pszScriptName = "HideOverTime";
        b->m_pszFunction = "Script_HideOverTime";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1b10);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".iiiinni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "r, g, b, a, duration, delay, [interpolator]";
        b->m_pszScriptName = "ColorOverTimeDelayed";
        b->m_pszFunction = "Script_ColorOverTimeDelayed";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1b60);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "";
        b->m_pParamTypes = ".inni";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "a, duration, delay, [interpolator]";
        b->m_pszScriptName = "FadeOverTimeDelayed";
        b->m_pszFunction = "Script_FadeOverTimeDelayed";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1bb0);
        b->m_nParamCount = 1;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "RunAnimationScript", "Script_RunAnimationScript", "", nullptr, nullptr, w8sb_deduce_140698e30, w8sb_fn_1409868f0, w8sb_ad_1409bf950);
    {
        FuncVec* v = &g_HudElemFuncs2_w8sb;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Set the text of a label element. Optional parameters for localized-string '%s1'-type format vars.";
        b->m_pParamTypes = ".s";
        b->m_pszReturnType = "";
        b->m_pszArgTypes = "index, string, [param1, param2, param3...]";
        b->m_pszScriptName = "SetText";
        b->m_pszFunction = "Script_SetText";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409b1c00);
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 1;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Set the image of an imagePanel element.";
        b->m_pszReturnType = "void";
        b->m_pszArgTypes = "asset imageName";
        b->m_pszScriptName = "SetImage";
        b->m_pszFunction = "SetImage";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
        w8sb_deduce_140698e30(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140981270)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bf8f0);
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Sets an image in the label on the left side, or right side if the second parameter is true.";
        b->m_pszReturnType = "void";
        b->m_pszArgTypes = "asset imageName, bool rightSide";
        b->m_pszScriptName = "SetLabelImage";
        b->m_pszFunction = "SetLabelImage";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_nFlags = 0;
        w8sb_deduce_1408f3db0(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140986990)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bf880);
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "RunAnimationCommand", "RunAnimationCommand", "", nullptr, nullptr, w8sb_deduce_1409b1c50, w8sb_fn_1409867d0, w8sb_ad_1409bf790);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Gets the color of an element as an array with four elements (red, green, blue, alpha).";
        b->m_pszScriptName = "GetColor";
        b->m_pszFunction = "GetColor";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bf6c0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Get the position of the given hud element, as an array with two elements.";
        b->m_pszScriptName = "GetPos";
        b->m_pszFunction = "GetPos";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bf5f0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetPos", "SetPos", "Set the position of the given hud element.", nullptr, nullptr, w8sb_deduce_140698f10, w8sb_fn_140981580, w8sb_ad_1409bf570);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetZ", "SetZ", "Set the Z position of the given hud element.", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140981bb0, w8sb_ad_1409bf500);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Get the size of the given hud element, as an array with two elements.";
        b->m_pszScriptName = "GetSize";
        b->m_pszFunction = "GetSize";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bf430);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 36;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetSize", "SetSize", "Set the size of the given hud element.", nullptr, nullptr, w8sb_deduce_140698f10, w8sb_fn_140982da0, w8sb_ad_1409bf3b0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetWidth", "SetWidth", "Set the width of the given hud element.", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140982ec0, w8sb_ad_1409bf340);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetHeight", "SetHeight", "Set the height of the given hud element.", nullptr, nullptr, w8sb_deduce_140698290, w8sb_fn_140982f70, w8sb_ad_1409bf2d0);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Get the rotation of the given hud element.";
        b->m_pszScriptName = "GetRotation";
        b->m_pszFunction = "GetRotation";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bf220);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 1;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetRotation", "SetRotation", "Set the rotation of the given hud element.", nullptr, nullptr, w8sb_deduce_1406993d0, w8sb_fn_140982ff0, w8sb_ad_1409bf1b0);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "HudElement", "HudElement", "Gets a child HUD element (for use with CNestedPanel)", nullptr, nullptr, w8sb_deduce_1409b1da0, w8sb_fn_14098de40, w8sb_ad_1409bf140);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "GetChild", "HudElement", "Gets a child HUD element (for use with CNestedPanel)", nullptr, nullptr, w8sb_deduce_1409b1da0, w8sb_fn_14098de40, w8sb_ad_1409bf140);
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "HasChild", "HasChild", "Checks if a child HUD element for a given name exists", nullptr, nullptr, w8sb_deduce_140317360, w8sb_fn_14098dfb0, w8sb_ad_1409bf0d0);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Gets the parent HUD element";
        b->m_pszScriptName = "GetParent";
        b->m_pszFunction = "Script_GetParent";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bf070);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 35;
    }
    ICommandLine* cl = &g_CmdLine_w8sb;
    if (!g_bCmdLineValid_w8sb)
        cl = nullptr;
    if (cl->FindParm("-hud_event_handler_typed"))
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        int idx = w8sb_vec_add(v);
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
        w8sb_deduce_1409b1e10(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140986d10)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409befd0);
        w8sb_bind_member(v, "RemoveEventHandler", "RemoveEventHandler", "Removes a closure that was set to handle an event", "void", "int eventType, void functionref( var hudelem ) handler", w8sb_deduce_1409b1e10, w8sb_fn_140986e20, w8sb_ad_1409bef30);
        {
            ScriptFuncBinding* bs = &v->m_pMemory[w8sb_vec_add(v)];
            bs->m_pszDescription = "Sets the callback for commands this element receives";
            bs->m_pszArgTypes = "void functionref( var hudelem, const char* binding ) handler";
            bs->m_pszScriptName = "SetCommandHandler";
            bs->m_pszFunction = "SetCommandHandler";
            bs->m_pParamTypes = nullptr;
            bs->m_nParamCount = 0;
            bs->m_bIsStatic = 0;
            bs->m_pszReturnType = "void";
            bs->m_nFlags = 0;
            w8sb_deduce_1407a6b70(bs, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140986bb0)));
            bs->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409beeb0);
        }
        ScriptFuncBinding* b2 = &v->m_pMemory[w8sb_vec_add(v)];
        b2->m_pszReturnType = "void";
        b2->m_pszArgTypes = "void";
        b2->m_pszDescription = "Clears the callback for commands this element receives";
        b2->m_pszScriptName = "ClearCommandHandler";
        b2->m_pszFunction = "ClearCommandHandler";
        b2->m_pParamTypes = nullptr;
        *reinterpret_cast<u64*>(&b2->m_nParamCount) = 0;
        b2->m_bIsStatic = 0;
        b2->m_nFlags = 0;
        b2->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bee60);
    }
    else
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        int idx = w8sb_vec_add(v);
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
        w8sb_deduce_1409b1e10(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140986d10)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409befd0);
        w8sb_bind_member(v, "RemoveEventHandler", "RemoveEventHandler", "Removes a closure that was set to handle an event", nullptr, nullptr, w8sb_deduce_1409b1e10, w8sb_fn_140986e20, w8sb_ad_1409bef30);
        w8sb_bind_member(v, "SetCommandHandler", "SetCommandHandler", "Sets the callback for commands this element receives", nullptr, nullptr, w8sb_deduce_1407a6b70, w8sb_fn_140986bb0, w8sb_ad_1409beeb0);
        ScriptFuncBinding* b2 = &v->m_pMemory[w8sb_vec_add(v)];
        b2->m_pszReturnType = nullptr;
        b2->m_pszArgTypes = nullptr;
        b2->m_pszDescription = "Clears the callback for commands this element receives";
        b2->m_pszScriptName = "ClearCommandHandler";
        b2->m_pszFunction = "ClearCommandHandler";
        b2->m_pParamTypes = nullptr;
        *reinterpret_cast<u64*>(&b2->m_nParamCount) = 0;
        b2->m_bIsStatic = 0;
        b2->m_nFlags = 0;
        b2->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bee60);
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Adds a closure to handle keypress events.";
        b->m_pszArgTypes = "bool functionref( var hudelem, int keyId, bool isDown ) handlerFunc";
        b->m_pszScriptName = "AddKeyPressHandler";
        b->m_pszFunction = "AddKeyPressHandler";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = "void";
        b->m_nFlags = 0;
        w8sb_deduce_1407a6b70(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140986f40)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bede0);
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Returns whether the element is enabled (can be interacted with)";
        b->m_pszScriptName = "IsEnabled";
        b->m_pszFunction = "IsEnabled";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bed80);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    w8sb_bind_member(&g_HudElemDesc_w8sb.m_FuncBindings, "SetEnabled", "SetEnabled", "Sets whether the element is enabled (can be interacted with)", nullptr, nullptr, w8sb_deduce_140698ea0, w8sb_fn_1409870e0, w8sb_ad_1409bed20);
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Returns whether the element has focus";
        b->m_pszScriptName = "IsFocused";
        b->m_pszFunction = "IsFocused";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409becc0);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Gives the element focus";
        b->m_pszScriptName = "SetFocused";
        b->m_pszFunction = "SetFocused";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bec60);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        b->m_nReturnType = 6;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Enable spherical warp distortion.";
        b->m_pszScriptName = "WarpEnable";
        b->m_pszFunction = "WarpEnable";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bec10);
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_nReturnType = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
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
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bebc0);
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszScriptName = "GetUTF8Text";
        b->m_pszFunction = "Script_GetUTF8Text";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409beb30);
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
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszScriptName = "SetUTF8Text";
        b->m_pszFunction = "Script_SetUTF8Text";
        b->m_pszDescription = "";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = nullptr;
        b->m_pszArgTypes = nullptr;
        b->m_nFlags = 0;
        w8sb_deduce_140698e30(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140987790)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bead0);
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszScriptName = "SelectAll";
        b->m_pszFunction = "Script_SelectAll";
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bea80);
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
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Populates a GridButtonListPanel with a given number of RuiButtons.";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszArgTypes = "int numButtons";
        b->m_pszScriptName = "InitGridButtons";
        b->m_pszFunction = "InitGridButtons";
        b->m_pszReturnType = "void";
        b->m_nFlags = 0;
        w8sb_deduce_140698290(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140987c30)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409bea10);
    }
    {
        FuncVec* v = &g_HudElemDesc_w8sb.m_FuncBindings;
        ScriptFuncBinding* b = &v->m_pMemory[w8sb_vec_add(v)];
        b->m_pszDescription = "Populates a GridButtonListPanel with a specified number of RuiButtons, rows, and columns.";
        b->m_pszArgTypes = "int numButtons, int rows, int cols";
        b->m_pszScriptName = "InitGridButtonsDetailed";
        b->m_pszFunction = "InitGridButtonsDetailed";
        b->m_pParamTypes = nullptr;
        b->m_nParamCount = 0;
        b->m_bIsStatic = 0;
        b->m_pszReturnType = "void";
        b->m_nFlags = 0;
        w8sb_deduce_14069bf70(b, false, MemberFuncPtr(reinterpret_cast<void*>(w8sb_fn_140987ce0)));
        b->m_pAdapter = reinterpret_cast<void*>(w8sb_ad_1409be970);
    }
}
