// @decomp-flags /GA
// @decomp-remove-flag /GT
// HUD Squirrel script function registrations.

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD script constant and function registrations
// ---------------------------------------------------------------------------

namespace HudScriptRegistration
{

struct ParamVec
{
    u8 data[0x20];
    void Clear();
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
    u8          m_ParamVec[0x20];  // +0x40
    void*       m_pAdapter;        // +0x60
    u8          m_pad68[0x08];     // +0x68
    ScriptFuncBinding();
    ~ScriptFuncBinding();
};

struct CSquirrelVM
{
    void* m_pad00;
    void* m_hVM;  // +0x08
};

} // namespace HudScriptRegistration

using namespace HudScriptRegistration;

extern "C"
{
    void sq_startconsttable(void* sqvm);
    void sq_pushstring(void* sqvm, const char* s, int len);
    void sq_pushinteger(void* sqvm, int val);
    void sq_newslot(void* sqvm, int idx, int isStatic);
    void sq_endconsttable(void* sqvm);
    void ScriptFuncBinding_Ctor(ScriptFuncBinding* b);
    void ScriptFuncBinding_Dtor(ScriptFuncBinding* b);
    void ScriptParamVec_Clear(void* v);
    void ScriptVM_RegisterFunction(CSquirrelVM* vm, ScriptFuncBinding* b, bool bFlag);
    void ScriptVM_RegisterConstant(CSquirrelVM* vm, const char* name, int val);
    void Script_DeduceFunc_140698220(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_140698300(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_140698e30(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_14069b910(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1407a6b70(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1407a6be0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1407a6c80(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1407a7160(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1407a7330(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1408433e0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1408434c0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_140843530(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1408436b0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b1fb0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b20b0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2200(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2300(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2400(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2520(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b25c0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2630(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2700(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2820(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2920(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b29c0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2a90(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2b60(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2c80(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b2fa0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b30c0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b31a0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b3880(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b4350(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b4420(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b45a0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b4640(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b46e0(ScriptFuncBinding* b, void* fn);
    void Script_DeduceFunc_1409b47f0(ScriptFuncBinding* b, void* fn);
    void HudScript_14097a590();
    void HudScript_14097a5d0();
    void HudScript_14097da40();
    void HudScript_14097db10();
    void HudScript_14097dbe0();
    void HudScript_14097dc90();
    void HudScript_14097dd80();
    void HudScript_14097de20();
    void HudScript_14097de70();
    void HudScript_14097dec0();
    void HudScript_14097df20();
    void HudScript_14097df70();
    void HudScript_14097dfc0();
    void HudScript_14097e020();
    void HudScript_14097e110();
    void HudScript_14097e1a0();
    void HudScript_14097e200();
    void HudScript_14097e4f0();
    void HudScript_14097e7e0();
    void HudScript_14097eb60();
    void HudScript_14097ebe0();
    void HudScript_14097ec60();
    void HudScript_14097ecd0();
    void HudScript_14097eda0();
    void HudScript_14097ee50();
    void HudScript_14097eea0();
    void HudScript_14097ef00();
    void HudScript_14097ef50();
    void HudScript_14097f010();
    void HudScript_14097f0d0();
    void HudScript_14097f1b0();
    void HudScript_14097f270();
    void HudScript_14097f330();
    void HudScript_14097f410();
    void HudScript_14097f4e0();
    void HudScript_14097f5b0();
    void HudScript_14097f690();
    void HudScript_14097f770();
    void HudScript_14097f7c0();
    void HudScript_14097f810();
    void HudScript_14097f8c0();
    void HudScript_14097f970();
    void HudScript_14097fa20();
    void HudScript_14097fb30();
    void HudScript_14097fc40();
    void HudScript_14097fd10();
    void HudScript_14097fdd0();
    void HudScript_14097feb0();
    void HudScript_14097ff90();
    void HudScript_140980030();
    void HudScript_1409800d0();
    void HudScript_1409801f0();
    void HudScript_1409802b0();
    void HudScript_1409803c0();
    void HudScript_140980460();
    void HudScript_140980500();
    void HudScript_1409805a0();
    void HudScript_1409805f0();
    void HudScript_140980640();
    void HudScript_1409806c0();
    void HudScript_140980750();
    void HudScript_140980810();
    void HudScript_1409808d0();
    void HudScript_140980990();
    void HudScript_140980ae0();
    void HudScript_140980b50();
    void HudScript_140980bc0();
    void HudScript_140981190();
    void HudScript_140981230();
    void HudScript_1409812d0();
    void HudScript_140981320();
    void HudScript_1409813a0();
    void HudScript_140981420();
    void HudScript_1409814a0();
    void HudScript_140981530();
    void HudScript_140981660();
    void HudScript_140981720();
    void HudScript_1409817e0();
    void HudScript_140981890();
    void HudScript_140981970();
    void HudScript_140981a50();
    void HudScript_140981b30();
    void HudScript_140981c00();
    void HudScript_140981ce0();
    void HudScript_140981db0();
    void HudScript_140981e60();
    void HudScript_140981ee0();
    void HudScript_140981fd0();
    void HudScript_140982080();
    void HudScript_1409820d0();
    void HudScript_140982180();
    void HudScript_140982230();
    void HudScript_1409822e0();
    void HudScript_1409828c0();
    void HudScript_140982a20();
    void HudScript_140982ae0();
    void HudScript_140982b50();
    void HudScript_140982bb0();
    void HudScript_140982c80();
    void HudScript_140982d50();
    void HudScript_140982e50();
    void HudScript_140982f00();
    void HudScript_140982fb0();
    void HudScript_1409830a0();
    void HudScript_140983150();
    void HudScript_1409831d0();
    void HudScript_140983250();
    void HudScript_1409832d0();
    void HudScript_140983380();
    void HudScript_140983400();
    void HudScript_140983480();
    void HudScript_140983550();
    void HudScript_1409835f0();
    void HudScript_140983680();
    void HudScript_140983700();
    void HudScript_1409837a0();
    void HudScript_140983840();
    void HudScript_1409838d0();
    void HudScript_140983950();
    void HudScript_140983a00();
    void HudScript_140983c50();
    void HudScript_140983ce0();
    void HudScript_140983d70();
    void HudScript_140983f90();
    void HudScript_140984030();
    void HudScript_1409843e0();
    void HudScript_1409844b0();
    void HudScript_140984540();
    void HudScript_1409845d0();
    void HudScript_140984680();
    void HudScript_140984740();
    void HudScript_140984800();
    void HudScript_1409848d0();
    void HudScript_1409849e0();
    void HudScript_140984a90();
    void HudScript_140984ba0();
    void HudScript_140984c30();
    void HudScript_140984cb0();
    void HudScript_140984d20();
    void HudScript_140984ea0();
    void HudScript_140984ff0();
    void HudScript_1409850f0();
    void HudScript_1409851a0();
    void HudScript_140985470();
    void HudScript_140985ae0();
    void HudScript_140986670();
    void HudScript_140986790();
    void HudScript_140986870();
    void HudScript_140986940();
    void HudScript_140986b30();
    void HudScript_140986c00();
    void HudScript_140986cc0();
    void HudScript_140986dd0();
    void HudScript_140986f00();
    void HudScript_140987030();
    void HudScript_140987090();
    void HudScript_1409870f0();
    void HudScript_140987150();
    void HudScript_1409871f0();
    void HudScript_140987240();
    void HudScript_140987340();
    void HudScript_140987620();
    void HudScript_140987750();
    void HudScript_140987900();
    void HudScript_1409879d0();
    void HudScript_140987bf0();
    void HudScript_140987c90();
    void HudScript_140987d80();
    void HudScript_140987e10();
    void HudScript_140987f70();
    void HudScript_140987fc0();
    void HudScript_14098ddc0();
    void HudScript_14098dea0();
    void HudScript_14098e080();
    void HudScript_1409908a0();
    void HudScript_14099e070();
    void ScriptAdapter_1409b1eb0();
    void ScriptAdapter_1409b1ef0();
    void ScriptAdapter_1409b1f30();
    void ScriptAdapter_1409b1f70();
    void ScriptAdapter_1409b2d20();
    void ScriptAdapter_1409b2e60();
    void ScriptAdapter_1409b3160();
    void ScriptAdapter_1409b3240();
    void ScriptAdapter_1409b3380();
    void ScriptAdapter_1409b34c0();
    void ScriptAdapter_1409b3600();
    void ScriptAdapter_1409b3740();
    void ScriptAdapter_1409b3950();
    void ScriptAdapter_1409b3a90();
    void ScriptAdapter_1409b3bd0();
    void ScriptAdapter_1409b3d10();
    void ScriptAdapter_1409b3e50();
    void ScriptAdapter_1409b3f90();
    void ScriptAdapter_1409b40d0();
    void ScriptAdapter_1409b4210();
    void ScriptAdapter_1409b47b0();
    void ScriptAdapter_1409b6e70();
    void ScriptAdapter_1409b6ef0();
    void ScriptAdapter_1409b6f80();
    void ScriptAdapter_1409b7010();
    void ScriptAdapter_1409b7090();
    void ScriptAdapter_1409b7160();
    void ScriptAdapter_1409b7200();
    void ScriptAdapter_1409b7270();
    void ScriptAdapter_1409b72e0();
    void ScriptAdapter_1409b7380();
    void ScriptAdapter_1409b7420();
    void ScriptAdapter_1409b74a0();
    void ScriptAdapter_1409b7520();
    void ScriptAdapter_1409b7590();
    void ScriptAdapter_1409b7630();
    void ScriptAdapter_1409b76c0();
    void ScriptAdapter_1409b7760();
    void ScriptAdapter_1409b7810();
    void ScriptAdapter_1409b7890();
    void ScriptAdapter_1409b7910();
    void ScriptAdapter_1409b79a0();
    void ScriptAdapter_1409b7a60();
    void ScriptAdapter_1409b7b20();
    void ScriptAdapter_1409b7b90();
    void ScriptAdapter_1409b7c10();
    void ScriptAdapter_1409b7c90();
    void ScriptAdapter_1409b7d10();
    void ScriptAdapter_1409b7d90();
    void ScriptAdapter_1409b7e40();
    void ScriptAdapter_1409b7ed0();
    void ScriptAdapter_1409b7f60();
    void ScriptAdapter_1409b7ff0();
    void ScriptAdapter_1409b8060();
    void ScriptAdapter_1409b80e0();
    void ScriptAdapter_1409b8160();
    void ScriptAdapter_1409b81e0();
    void ScriptAdapter_1409b8290();
    void ScriptAdapter_1409b8340();
    void ScriptAdapter_1409b83c0();
    void ScriptAdapter_1409b8430();
    void ScriptAdapter_1409b84a0();
    void ScriptAdapter_1409b8510();
    void ScriptAdapter_1409b85b0();
    void ScriptAdapter_1409b8690();
    void ScriptAdapter_1409b8710();
    void ScriptAdapter_1409b8790();
    void ScriptAdapter_1409b8840();
    void ScriptAdapter_1409b8a00();
    void ScriptAdapter_1409b8a80();
    void ScriptAdapter_1409b8b30();
    void ScriptAdapter_1409b8cf0();
    void ScriptAdapter_1409b8df0();
    void ScriptAdapter_1409b8f10();
    void ScriptAdapter_1409b8fc0();
    void ScriptAdapter_1409b9060();
    void ScriptAdapter_1409b90e0();
    void ScriptAdapter_1409b9160();
    void ScriptAdapter_1409b9220();
    void ScriptAdapter_1409b92e0();
    void ScriptAdapter_1409b9390();
    void ScriptAdapter_1409b9440();
    void ScriptAdapter_1409b94f0();
    void ScriptAdapter_1409b9590();
    void ScriptAdapter_1409b9620();
    void ScriptAdapter_1409b96d0();
    void ScriptAdapter_1409b9780();
    void ScriptAdapter_1409b9810();
    void ScriptAdapter_1409b98a0();
    void ScriptAdapter_1409b9930();
    void ScriptAdapter_1409b99c0();
    void ScriptAdapter_1409b9a50();
    void ScriptAdapter_1409b9ac0();
    void ScriptAdapter_1409b9b40();
    void ScriptAdapter_1409b9bc0();
    void ScriptAdapter_1409b9ca0();
    void ScriptAdapter_1409b9d80();
    void ScriptAdapter_1409b9e20();
    void ScriptAdapter_1409b9ec0();
    void ScriptAdapter_1409b9f70();
    void ScriptAdapter_1409ba030();
    void ScriptAdapter_1409ba0c0();
    void ScriptAdapter_1409ba150();
    void ScriptAdapter_1409ba1e0();
    void ScriptAdapter_1409ba2d0();
    void ScriptAdapter_1409ba3c0();
    void ScriptAdapter_1409ba470();
    void ScriptAdapter_1409ba4f0();
    void ScriptAdapter_1409ba5a0();
    void ScriptAdapter_1409ba680();
    void ScriptAdapter_1409ba720();
    void ScriptAdapter_1409ba7c0();
    void ScriptAdapter_1409ba830();
    void ScriptAdapter_1409ba8d0();
    void ScriptAdapter_1409ba970();
    void ScriptAdapter_1409baa10();
    void ScriptAdapter_1409bab00();
    void ScriptAdapter_1409baba0();
    void ScriptAdapter_1409bac40();
    void ScriptAdapter_1409bace0();
    void ScriptAdapter_1409bad80();
    void ScriptAdapter_1409bae20();
    void ScriptAdapter_1409baec0();
    void ScriptAdapter_1409baf70();
    void ScriptAdapter_1409bb020();
    void ScriptAdapter_1409bb0f0();
    void ScriptAdapter_1409bb1a0();
    void ScriptAdapter_1409bb240();
    void ScriptAdapter_1409bb2e0();
    void ScriptAdapter_1409bb370();
    void ScriptAdapter_1409bb3f0();
    void ScriptAdapter_1409bb4a0();
    void ScriptAdapter_1409bb580();
    void ScriptAdapter_1409bb760();
    void ScriptAdapter_1409bb800();
    void ScriptAdapter_1409bb8a0();
    void ScriptAdapter_1409bb940();
    void ScriptAdapter_1409bb9e0();
    void ScriptAdapter_1409bbae0();
    void ScriptAdapter_1409bbbb0();
    void ScriptAdapter_1409bbc70();
    void ScriptAdapter_1409bbd40();
    void ScriptAdapter_1409bbdd0();
    void ScriptAdapter_1409bbe60();
    void ScriptAdapter_1409bbef0();
    void ScriptAdapter_1409bbf80();
    void ScriptAdapter_1409bc020();
    void ScriptAdapter_1409bc0c0();
    void ScriptAdapter_1409bc150();
    void ScriptAdapter_1409bc1e0();
    void ScriptAdapter_1409bc270();
    void ScriptAdapter_1409bc340();
    void ScriptAdapter_1409bc430();
    void ScriptAdapter_1409bc520();
    void ScriptAdapter_1409bc610();
    void ScriptAdapter_1409bc710();
    void ScriptAdapter_1409bc7d0();
    void ScriptAdapter_1409bc880();
    void ScriptAdapter_1409bc960();
    void ScriptAdapter_1409bca40();
    void ScriptAdapter_1409bcbe0();
    void ScriptAdapter_1409bcd80();
    void ScriptAdapter_1409bce60();
    void ScriptAdapter_1409bcf40();
    void ScriptAdapter_1409bd100();
    void ScriptAdapter_1409bd2c0();
    void ScriptAdapter_1409bd370();
    void ScriptAdapter_1409bd420();
    void ScriptAdapter_1409bd4d0();
    void ScriptAdapter_1409bd580();
    void ScriptAdapter_1409bd630();
    void ScriptAdapter_1409bd6e0();
    void ScriptAdapter_1409bd780();
    void ScriptAdapter_1409bd7f0();
    void ScriptAdapter_1409bd860();
    void ScriptAdapter_1409bd900();
    void ScriptAdapter_1409bd990();
    void ScriptAdapter_1409bda20();
    void ScriptAdapter_1409bdae0();
    void ScriptAdapter_1409bdb90();
    void ScriptAdapter_1409bdc20();
    void ScriptAdapter_1409bdd10();
    void ScriptAdapter_1409bddf0();
    void ScriptAdapter_1409bde70();
    void ScriptAdapter_1409bdf10();
    void ScriptAdapter_1409bdfe0();
    void ScriptAdapter_1409be070();
    void ScriptAdapter_1409be100();
    void ScriptAdapter_1409be1a0();
    void ScriptAdapter_1409be240();
    void ScriptAdapter_1409be2c0();
    void ScriptAdapter_1409be340();
    void ScriptAdapter_1409be3b0();
    void ScriptAdapter_1409be420();
    void ScriptAdapter_1409be4a0();
    void ScriptAdapter_1409be530();
    void ScriptAdapter_1409be5c0();
    void ScriptAdapter_1409be610();
    void ScriptAdapter_1409be6a0();
    void ScriptAdapter_1409be6e0();
    void ScriptAdapter_1409be790();
    void ScriptAdapter_1409be860();
    void ScriptAdapter_1409be8e0();
}


// @decomp va=0x1409908b0 symbol=RegisterHUDScriptFunctions status=cleaned name=RegisterHUDScriptFunctions subsys=hud_and_rui
extern "C" void RegisterHUDScriptFunctions(CSquirrelVM* vm)
{
    void* sqvm = vm->m_hVM;
    sq_startconsttable(sqvm);
    sq_pushstring(sqvm, "INTERPOLATOR_LINEAR", -1);
    sq_pushinteger(sqvm, 0);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "INTERPOLATOR_ACCEL", -1);
    sq_pushinteger(sqvm, 1);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "INTERPOLATOR_DEACCEL", -1);
    sq_pushinteger(sqvm, 2);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "INTERPOLATOR_PULSE", -1);
    sq_pushinteger(sqvm, 3);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "INTERPOLATOR_FLICKER", -1);
    sq_pushinteger(sqvm, 4);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "INTERPOLATOR_SIMPLESPLINE", -1);
    sq_pushinteger(sqvm, 5);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "INTERPOLATOR_BOUNCE", -1);
    sq_pushinteger(sqvm, 6);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CLAMP_NONE", -1);
    sq_pushinteger(sqvm, 0);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CLAMP_RECT", -1);
    sq_pushinteger(sqvm, 1);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CLAMP_ELLIPSE", -1);
    sq_pushinteger(sqvm, 2);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_TEXTURE_FG", -1);
    sq_pushinteger(sqvm, 0);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_TEXTURE_BG", -1);
    sq_pushinteger(sqvm, 1);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_TEXTURE_SEGMENT_BG", -1);
    sq_pushinteger(sqvm, 2);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_TEXTURE_CHANGE", -1);
    sq_pushinteger(sqvm, 3);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_SCRIPTED", -1);
    sq_pushinteger(sqvm, 0);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_ENTITY_HEALTH", -1);
    sq_pushinteger(sqvm, 1);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_PLAYER_SUIT_POWER", -1);
    sq_pushinteger(sqvm, 2);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_PLAYER_GRAPPLE_POWER", -1);
    sq_pushinteger(sqvm, 3);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_FRIENDLY_TEAM_SCORE", -1);
    sq_pushinteger(sqvm, 4);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_ENEMY_TEAM_SCORE", -1);
    sq_pushinteger(sqvm, 5);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_TOP_COMPETITOR_SCORE", -1);
    sq_pushinteger(sqvm, 6);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_WEAPON_CHARGE_FRACTION", -1);
    sq_pushinteger(sqvm, 7);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_WEAPON_READY_TO_FIRE_FRACTION", -1);
    sq_pushinteger(sqvm, 8);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_WEAPON_CLIP_AMMO_FRACTION", -1);
    sq_pushinteger(sqvm, 9);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_WEAPON_CLIP_AMMO_FRACTION_WITH_REGEN", -1);
    sq_pushinteger(sqvm, 10);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_WEAPON_REMAINING_AMMO_FRACTION", -1);
    sq_pushinteger(sqvm, 11);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_BOOST_METER_FRACTION", -1);
    sq_pushinteger(sqvm, 12);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_GLIDE_METER_FRACTION", -1);
    sq_pushinteger(sqvm, 13);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOURCE_SHIELD_FRACTION", -1);
    sq_pushinteger(sqvm, 14);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "SEGMENT_STRETCH", -1);
    sq_pushinteger(sqvm, 0);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "SEGMENT_SLIDE", -1);
    sq_pushinteger(sqvm, 1);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "SEGMENT_CLIP", -1);
    sq_pushinteger(sqvm, 2);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "SEGMENT_HIDE", -1);
    sq_pushinteger(sqvm, 3);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_EAST", -1);
    sq_pushinteger(sqvm, 0);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_WEST", -1);
    sq_pushinteger(sqvm, 1);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_NORTH", -1);
    sq_pushinteger(sqvm, 2);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "PROGRESS_SOUTH", -1);
    sq_pushinteger(sqvm, 3);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CHANGE_NONE", -1);
    sq_pushinteger(sqvm, 0);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CHANGE_CHUNK_LERP", -1);
    sq_pushinteger(sqvm, 1);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CHANGE_CHUNK_FADE", -1);
    sq_pushinteger(sqvm, 2);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CHANGE_CHUNK_FADE_COLOR", -1);
    sq_pushinteger(sqvm, 3);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CHANGEDIR_LOSS", -1);
    sq_pushinteger(sqvm, 0);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CHANGEDIR_GAIN", -1);
    sq_pushinteger(sqvm, 1);
    sq_newslot(sqvm, -3, 0);
    sq_pushstring(sqvm, "CHANGEDIR_BOTH", -1);
    sq_pushinteger(sqvm, 2);
    sq_newslot(sqvm, -3, 0);
    sq_endconsttable(sqvm);

    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_pszDescription = "Returns the current visibility state of the specified visGroup";
        ScriptParamVec_Clear(s_bind_0.m_ParamVec);
        s_bind_0.m_pszScriptName = "IsVisGroupVisible";
        s_bind_0.m_pszFunction = "IsVisGroupVisible";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        Script_DeduceFunc_140698220(&s_bind_0, (void*)&HudScript_14097a590);
        s_bind_0.m_pAdapter = (void*)&ScriptAdapter_1409be8e0;
        ScriptVM_RegisterFunction(vm, &s_bind_0, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_pszDescription = "Set the specified visGroup to the specified state.";
        ScriptParamVec_Clear(s_bind_1.m_ParamVec);
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "SetVisGroupVisible";
        s_bind_1.m_pszFunction = "SetVisGroupVisible";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        Script_DeduceFunc_140698300(&s_bind_1, (void*)&HudScript_14097a5d0);
        s_bind_1.m_pAdapter = (void*)&ScriptAdapter_1409be860;
        ScriptVM_RegisterFunction(vm, &s_bind_1, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_pszDescription = "Returns a new visGroup handle.";
        ScriptParamVec_Clear(s_bind_2.m_ParamVec);
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "CreateVisGroup";
        s_bind_2.m_pszFunction = "CreateVisGroup";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 5;
        s_bind_2.m_pAdapter = (void*)&ScriptAdapter_1409be790;
        ScriptVM_RegisterFunction(vm, &s_bind_2, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_pszDescription = "Returns the clients desired screen fade settings";
        ScriptParamVec_Clear(s_bind_3.m_ParamVec);
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "GetFadeParams";
        s_bind_3.m_pszFunction = "GetFadeParams";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 36;
        s_bind_3.m_pAdapter = (void*)&ScriptAdapter_1409be6e0;
        ScriptVM_RegisterFunction(vm, &s_bind_3, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_pszDescription = "Begin registration of remote functions and script network vars.";
        ScriptParamVec_Clear(s_bind_4.m_ParamVec);
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_pszScriptName = "Remote_BeginRegisteringFunctions";
        s_bind_4.m_nParamCount = 0;
        s_bind_4.m_nReturnType = 0;
        s_bind_4.m_pszFunction = "Script_Remote_BeginRegisteringFunctions_Client";
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_pAdapter = (void*)&ScriptAdapter_1409be6a0;
        ScriptVM_RegisterFunction(vm, &s_bind_4, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszDescription = "Begin registration of remote functions and script network vars for the level script.";
        ScriptParamVec_Clear(s_bind_5.m_ParamVec);
        s_bind_5.m_pParamTypes = nullptr;
        s_bind_5.m_pszScriptName = "Remote_BeginRegisteringLevelFunctions";
        s_bind_5.m_nParamCount = 0;
        s_bind_5.m_nReturnType = 0;
        s_bind_5.m_pszFunction = "Script_Remote_BeginRegisteringLevelFunctions_Client";
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = nullptr;
        s_bind_5.m_pszArgTypes = nullptr;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_pAdapter = (void*)&ScriptAdapter_1409be610;
        ScriptVM_RegisterFunction(vm, &s_bind_5, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_pszDescription = "Register a function name to be used in remote calls.";
        ScriptParamVec_Clear(s_bind_6.m_ParamVec);
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_pszScriptName = "Remote_RegisterUntypedFunction_deprecated";
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_pszFunction = "Script_Remote_RegisterUntypedFunction_Client";
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = nullptr;
        s_bind_6.m_pszArgTypes = nullptr;
        s_bind_6.m_nFlags = 0;
        Script_DeduceFunc_140698e30(&s_bind_6, (void*)&HudScript_1409908a0);
        s_bind_6.m_pAdapter = (void*)&ScriptAdapter_1409be5c0;
        ScriptVM_RegisterFunction(vm, &s_bind_6, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_pszDescription = "Register a function name to be used in remote calls. Specify argument types with \"bool\", \"int\", \"float\", \"vector\", and \"entity\". \"int\" must be followed by min, max + 1. \"float\" and \"vector\" must be followed by min, max, bit count. The value will be rounded to the nearest 1/2^(bit count) fraction of the specified range. Use 32 to send perfectly precise values.";
        s_bind_7.m_b28 = 0;
        s_bind_7.m_pszScriptName = "Remote_RegisterUIFunction";
        s_bind_7.m_pszFunction = "Script_Remote_RegisterUIFunction_Client";
        s_bind_7.m_pszReturnType = "void";
        s_bind_7.m_pszArgTypes = "string functionName, ...";
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_pAdapter = (void*)&ScriptAdapter_1409b1eb0;
        ScriptVM_RegisterFunction(vm, &s_bind_7, true);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_pszDescription = "Same as Remote_RegisterUIFunction, but the function is not required to exist. Useful for dev-only functions.";
        s_bind_8.m_pszReturnType = "void";
        s_bind_8.m_pszArgTypes = "string functionName, ...";
        s_bind_8.m_pszScriptName = "Remote_RegisterUIFunction_Optional";
        s_bind_8.m_b28 = 0;
        s_bind_8.m_pszFunction = "Script_Remote_RegisterUIFunction_Optional_Client";
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_pAdapter = (void*)&ScriptAdapter_1409b1ef0;
        ScriptVM_RegisterFunction(vm, &s_bind_8, true);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_pszDescription = "Register a function name to be used in remote calls. Specify argument types with \"bool\", \"int\", \"float\", \"vector\", and \"entity\". \"int\" must be followed by min, max + 1. \"float\" and \"vector\" must be followed by min, max, bit count. The value will be rounded to the nearest 1/2^(bit count) fraction of the specified range. Use 32 to send perfectly precise values.";
        s_bind_9.m_pszScriptName = "Remote_RegisterClientFunction";
        s_bind_9.m_pszReturnType = "void";
        s_bind_9.m_pszFunction = "Script_Remote_RegisterClientFunction_Client";
        s_bind_9.m_pszArgTypes = "string functionName, ...";
        s_bind_9.m_b28 = 0;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_pAdapter = (void*)&ScriptAdapter_1409b1f30;
        ScriptVM_RegisterFunction(vm, &s_bind_9, true);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_pszDescription = "Same as Remote_RegisterClientFunction, but the function is not required to exist. Useful for dev-only functions.";
        s_bind_10.m_pszReturnType = "void";
        s_bind_10.m_pszArgTypes = "string functionName, ...";
        s_bind_10.m_pszScriptName = "Remote_RegisterClientFunction_Optional";
        s_bind_10.m_b28 = 0;
        s_bind_10.m_pszFunction = "Script_Remote_RegisterClientFunction_Optional_Client";
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_pAdapter = (void*)&ScriptAdapter_1409b1f70;
        ScriptVM_RegisterFunction(vm, &s_bind_10, true);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_pszDescription = "Finish registration of remote functions and script network vars.";
        ScriptParamVec_Clear(s_bind_11.m_ParamVec);
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "Remote_EndRegisteringFunctions";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_nReturnType = 0;
        s_bind_11.m_pszFunction = "Script_Remote_EndRegisteringFunctions_Client";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_pAdapter = (void*)&ScriptAdapter_1409be530;
        ScriptVM_RegisterFunction(vm, &s_bind_11, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_pszDescription = "Finish registration of remote functions and script network vars for the level script.";
        ScriptParamVec_Clear(s_bind_12.m_ParamVec);
        s_bind_12.m_pParamTypes = nullptr;
        s_bind_12.m_pszScriptName = "Remote_EndRegisteringLevelFunctions";
        s_bind_12.m_nParamCount = 0;
        s_bind_12.m_nReturnType = 0;
        s_bind_12.m_pszFunction = "Script_Remote_EndRegisteringLevelFunctions_Client";
        s_bind_12.m_bIsStatic = 0;
        s_bind_12.m_pszReturnType = nullptr;
        s_bind_12.m_pszArgTypes = nullptr;
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_pAdapter = (void*)&ScriptAdapter_1409be4a0;
        ScriptVM_RegisterFunction(vm, &s_bind_12, false);
    }
    ScriptVM_RegisterConstant(vm, "HATT_NONE", 0);
    ScriptVM_RegisterConstant(vm, "HATT_UPTIME", 1);
    ScriptVM_RegisterConstant(vm, "HATT_COUNTDOWN_TIME", 2);
    ScriptVM_RegisterConstant(vm, "HATT_FRIENDLY_TEAM_NAME", 3);
    ScriptVM_RegisterConstant(vm, "HATT_ENEMY_TEAM_NAME", 4);
    ScriptVM_RegisterConstant(vm, "HATT_FRIENDLY_TEAM_SCORE", 5);
    ScriptVM_RegisterConstant(vm, "HATT_ENEMY_TEAM_SCORE", 6);
    ScriptVM_RegisterConstant(vm, "HATT_FRIENDLY_VS_ENEMY_TEAM_SCORE", 7);
    ScriptVM_RegisterConstant(vm, "HATT_FRIENDLY_TEAM_ROUND_SCORE", 8);
    ScriptVM_RegisterConstant(vm, "HATT_ENEMY_TEAM_ROUND_SCORE", 9);
    ScriptVM_RegisterConstant(vm, "HATT_FRIENDLY_VS_ENEMY_TEAM_ROUND_SCORE", 10);
    ScriptVM_RegisterConstant(vm, "HATT_TOP_COMPETITOR_SCORE", 12);
    ScriptVM_RegisterConstant(vm, "HATT_TOP_COMPETITOR_NAME", 11);
    ScriptVM_RegisterConstant(vm, "HATT_ACTIVE_WEAPON_NAME", 13);
    ScriptVM_RegisterConstant(vm, "HATT_ACTIVE_WEAPON_SHORT_NAME", 14);
    ScriptVM_RegisterConstant(vm, "HATT_ACTIVE_WEAPON_CLIP_AMMO", 15);
    ScriptVM_RegisterConstant(vm, "HATT_ACTIVE_WEAPON_MAX_AMMO", 16);
    ScriptVM_RegisterConstant(vm, "HATT_ACTIVE_WEAPON_MAGAZINE_COUNT", 17);
    ScriptVM_RegisterConstant(vm, "HATT_OFFHAND_WEAPON_NAME_0", 18);
    ScriptVM_RegisterConstant(vm, "HATT_OFFHAND_WEAPON_NAME_1", 19);
    ScriptVM_RegisterConstant(vm, "HATT_OFFHAND_WEAPON_AMMO_0", 20);
    ScriptVM_RegisterConstant(vm, "HATT_OFFHAND_WEAPON_AMMO_1", 21);
    ScriptVM_RegisterConstant(vm, "HATT_CHECK_HUD_EVAC_ETA", 22);
    ScriptVM_RegisterConstant(vm, "HATT_FRIENDLY_EVAC_HERE_LEAVING_TIME", 23);
    ScriptVM_RegisterConstant(vm, "HATT_ENEMY_EVAC_HERE_LEAVING_TIME", 24);
    ScriptVM_RegisterConstant(vm, "HATT_ETA_COUNTDOWN_TIME", 25);
    ScriptVM_RegisterConstant(vm, "HATT_LEAVING_COUNTDOWN_TIME", 26);
    ScriptVM_RegisterConstant(vm, "HATT_MATCHMAKING_EMPTY_SERVER_SEARCH_STATE", 27);
    ScriptVM_RegisterConstant(vm, "HATT_MATCHMAKING_EMPTY_SERVER_SEARCH_ERROR", 28);
    ScriptVM_RegisterConstant(vm, "HATT_GAME_COUNTDOWN_SECONDS", 29);
    ScriptVM_RegisterConstant(vm, "HATT_GAME_COUNTDOWN_MINUTES_SECONDS", 30);
    ScriptVM_RegisterConstant(vm, "HATT_GAME_COUNTDOWN_SECONDS_MILLISECONDS", 31);
    ScriptVM_RegisterConstant(vm, "HATT_GAME_COUNTDOWN_SECONDS_MILLISECONDS", 31);
    ScriptVM_RegisterConstant(vm, "HATT_GAME_COUNTDOWN_HOURS_MINUTES_SECONDS", 32);
    ScriptVM_RegisterConstant(vm, "HATT_GAME_COUNTDOWN_DAYS_HOURS_MINUTES_SECONDS", 33);
    ScriptVM_RegisterConstant(vm, "HATT_GAME_COUNTDOWN_HH_MM_SS", 34);
    ScriptVM_RegisterConstant(vm, "HATT_GAME_COUNTDOWN_DD_HH_MM_SS", 35);
    ScriptVM_RegisterConstant(vm, "HATT_UI_COUNTDOWN_SECONDS", 36);
    ScriptVM_RegisterConstant(vm, "HATT_UI_COUNTDOWN_MINUTES_SECONDS", 37);
    ScriptVM_RegisterConstant(vm, "HATT_UI_COUNTDOWN_SECONDS_MILLISECONDS", 38);
    ScriptVM_RegisterConstant(vm, "HATT_UI_COUNTDOWN_HOURS_MINUTES_SECONDS", 39);
    ScriptVM_RegisterConstant(vm, "HATT_UI_COUNTDOWN_DAYS_HOURS_MINUTES_SECONDS", 40);
    ScriptVM_RegisterConstant(vm, "HATT_UI_COUNTDOWN_HH_MM_SS", 41);
    ScriptVM_RegisterConstant(vm, "HATT_UI_COUNTDOWN_DD_HH_MM_SS", 42);
    ScriptVM_RegisterConstant(vm, "HATT_DISTANCE_METERS", 43);
    ScriptVM_RegisterConstant(vm, "HATT_DISTANCE_METERS_PRECISE", 44);
    ScriptVM_RegisterConstant(vm, "HATT_COUNT_TO", 45);
    ScriptVM_RegisterConstant(vm, "UIE_GET_FOCUS", 0);
    ScriptVM_RegisterConstant(vm, "UIE_LOSE_FOCUS", 1);
    ScriptVM_RegisterConstant(vm, "UIE_CLICK", 2);
    ScriptVM_RegisterConstant(vm, "UIE_CHANGE", 3);
    ScriptVM_RegisterConstant(vm, "UIE_CLICKRIGHT", 4);
    ScriptVM_RegisterConstant(vm, "UIE_DOUBLECLICK", 5);
    ScriptVM_RegisterConstant(vm, "UIE_MIDDLECLICK", 6);
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_pszDescription = "Destroy a hud element.";
        ScriptParamVec_Clear(s_bind_13.m_ParamVec);
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_pszScriptName = "Hud_Destroy";
        s_bind_13.m_pszFunction = "Hud_Destroy";
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = nullptr;
        s_bind_13.m_pszArgTypes = nullptr;
        s_bind_13.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_13, (void*)&HudScript_14097da40);
        s_bind_13.m_pAdapter = (void*)&ScriptAdapter_1409be420;
        ScriptVM_RegisterFunction(vm, &s_bind_13, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_pszDescription = "Reveal a hud element.";
        ScriptParamVec_Clear(s_bind_14.m_ParamVec);
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_pszScriptName = "Hud_Show";
        s_bind_14.m_pszFunction = "Hud_Show";
        s_bind_14.m_nParamCount = 0;
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = nullptr;
        s_bind_14.m_pszArgTypes = nullptr;
        s_bind_14.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_14, (void*)&HudScript_14097db10);
        s_bind_14.m_pAdapter = (void*)&ScriptAdapter_1409be3b0;
        ScriptVM_RegisterFunction(vm, &s_bind_14, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_pszDescription = "Hide a hud element.";
        ScriptParamVec_Clear(s_bind_15.m_ParamVec);
        s_bind_15.m_pParamTypes = nullptr;
        s_bind_15.m_pszScriptName = "Hud_Hide";
        s_bind_15.m_pszFunction = "Hud_Hide";
        s_bind_15.m_nParamCount = 0;
        s_bind_15.m_bIsStatic = 0;
        s_bind_15.m_pszReturnType = nullptr;
        s_bind_15.m_pszArgTypes = nullptr;
        s_bind_15.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_15, (void*)&HudScript_14097dbe0);
        s_bind_15.m_pAdapter = (void*)&ScriptAdapter_1409be340;
        ScriptVM_RegisterFunction(vm, &s_bind_15, false);
    }
    {
        static ScriptFuncBinding s_bind_16;
        s_bind_16.m_pszDescription = "Set visibility of a hud element.";
        ScriptParamVec_Clear(s_bind_16.m_ParamVec);
        s_bind_16.m_pParamTypes = nullptr;
        s_bind_16.m_pszScriptName = "Hud_SetVisible";
        s_bind_16.m_pszFunction = "Hud_SetVisible";
        s_bind_16.m_nParamCount = 0;
        s_bind_16.m_bIsStatic = 0;
        s_bind_16.m_pszReturnType = nullptr;
        s_bind_16.m_pszArgTypes = nullptr;
        s_bind_16.m_nFlags = 0;
        Script_DeduceFunc_1407a6be0(&s_bind_16, (void*)&HudScript_14097dc90);
        s_bind_16.m_pAdapter = (void*)&ScriptAdapter_1409be2c0;
        ScriptVM_RegisterFunction(vm, &s_bind_16, false);
    }
    {
        static ScriptFuncBinding s_bind_17;
        s_bind_17.m_pszDescription = "Refresh the visibility a hud element.";
        ScriptParamVec_Clear(s_bind_17.m_ParamVec);
        s_bind_17.m_pParamTypes = nullptr;
        s_bind_17.m_pszScriptName = "Hud_UpdateVisibility";
        s_bind_17.m_pszFunction = "Hud_UpdateVisibility";
        s_bind_17.m_nParamCount = 0;
        s_bind_17.m_bIsStatic = 0;
        s_bind_17.m_pszReturnType = nullptr;
        s_bind_17.m_pszArgTypes = nullptr;
        s_bind_17.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_17, (void*)&HudScript_14097dd80);
        s_bind_17.m_pAdapter = (void*)&ScriptAdapter_1409be240;
        ScriptVM_RegisterFunction(vm, &s_bind_17, false);
    }
    {
        static ScriptFuncBinding s_bind_18;
        s_bind_18.m_pszDescription = "Returns whether the given hud element is currently visible.";
        ScriptParamVec_Clear(s_bind_18.m_ParamVec);
        s_bind_18.m_pParamTypes = nullptr;
        s_bind_18.m_pszScriptName = "Hud_IsVisible";
        s_bind_18.m_pszFunction = "Hud_IsVisible";
        s_bind_18.m_nParamCount = 0;
        s_bind_18.m_bIsStatic = 0;
        s_bind_18.m_pszReturnType = nullptr;
        s_bind_18.m_pszArgTypes = nullptr;
        s_bind_18.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_18, (void*)&HudScript_14097dec0);
        s_bind_18.m_pAdapter = (void*)&ScriptAdapter_1409be1a0;
        ScriptVM_RegisterFunction(vm, &s_bind_18, false);
    }
    {
        static ScriptFuncBinding s_bind_19;
        s_bind_19.m_pszDescription = "Returns whether the given hud element is above the screen blur effect";
        ScriptParamVec_Clear(s_bind_19.m_ParamVec);
        s_bind_19.m_pParamTypes = nullptr;
        s_bind_19.m_pszScriptName = "Hud_IsAboveBlur";
        s_bind_19.m_pszFunction = "Hud_IsAboveBlur";
        s_bind_19.m_nParamCount = 0;
        s_bind_19.m_bIsStatic = 0;
        s_bind_19.m_pszReturnType = nullptr;
        s_bind_19.m_pszArgTypes = nullptr;
        s_bind_19.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_19, (void*)&HudScript_14097df20);
        s_bind_19.m_pAdapter = (void*)&ScriptAdapter_1409be100;
        ScriptVM_RegisterFunction(vm, &s_bind_19, false);
    }
    {
        static ScriptFuncBinding s_bind_20;
        s_bind_20.m_pszDescription = "Tells a hud element to draw before or after the screen blur effect";
        ScriptParamVec_Clear(s_bind_20.m_ParamVec);
        s_bind_20.m_pParamTypes = nullptr;
        s_bind_20.m_pszScriptName = "Hud_SetAboveBlur";
        s_bind_20.m_pszFunction = "Hud_SetAboveBlur";
        s_bind_20.m_nParamCount = 0;
        s_bind_20.m_bIsStatic = 0;
        s_bind_20.m_pszReturnType = nullptr;
        s_bind_20.m_pszArgTypes = nullptr;
        s_bind_20.m_nFlags = 0;
        Script_DeduceFunc_1407a6be0(&s_bind_20, (void*)&HudScript_14097df70);
        s_bind_20.m_pAdapter = (void*)&ScriptAdapter_1409be070;
        ScriptVM_RegisterFunction(vm, &s_bind_20, false);
    }
    {
        static ScriptFuncBinding s_bind_21;
        s_bind_21.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_21.m_ParamVec);
        s_bind_21.m_pParamTypes = nullptr;
        s_bind_21.m_pszScriptName = "Hud_SetVisGroupID";
        s_bind_21.m_pszFunction = "Hud_SetVisGroupID";
        s_bind_21.m_nParamCount = 0;
        s_bind_21.m_bIsStatic = 0;
        s_bind_21.m_pszReturnType = nullptr;
        s_bind_21.m_pszArgTypes = nullptr;
        s_bind_21.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_21, (void*)&HudScript_14097de20);
        s_bind_21.m_pAdapter = (void*)&ScriptAdapter_1409bdfe0;
        ScriptVM_RegisterFunction(vm, &s_bind_21, false);
    }
    {
        static ScriptFuncBinding s_bind_22;
        s_bind_22.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_22.m_ParamVec);
        s_bind_22.m_pParamTypes = nullptr;
        s_bind_22.m_pszScriptName = "Hud_GetVisGroupID";
        s_bind_22.m_pszFunction = "Hud_GetVisGroupID";
        s_bind_22.m_nParamCount = 0;
        s_bind_22.m_bIsStatic = 0;
        s_bind_22.m_pszReturnType = nullptr;
        s_bind_22.m_pszArgTypes = nullptr;
        s_bind_22.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_22, (void*)&HudScript_14097de70);
        s_bind_22.m_pAdapter = (void*)&ScriptAdapter_1409bdf10;
        ScriptVM_RegisterFunction(vm, &s_bind_22, false);
    }
    {
        static ScriptFuncBinding s_bind_23;
        s_bind_23.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_23.m_ParamVec);
        s_bind_23.m_pParamTypes = nullptr;
        s_bind_23.m_pszScriptName = "Hud_GetHudName";
        s_bind_23.m_nParamCount = 0;
        s_bind_23.m_pszFunction = "Hud_Script_GetHudName";
        s_bind_23.m_bIsStatic = 0;
        s_bind_23.m_pszReturnType = nullptr;
        s_bind_23.m_pszArgTypes = nullptr;
        s_bind_23.m_nFlags = 0;
        Script_DeduceFunc_140843530(&s_bind_23, (void*)&HudScript_14097dfc0);
        s_bind_23.m_pAdapter = (void*)&ScriptAdapter_1409bde70;
        ScriptVM_RegisterFunction(vm, &s_bind_23, false);
    }
    {
        static ScriptFuncBinding s_bind_24;
        s_bind_24.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_24.m_ParamVec);
        s_bind_24.m_pParamTypes = nullptr;
        s_bind_24.m_pszScriptName = "Hud_GetScriptID";
        s_bind_24.m_nParamCount = 0;
        s_bind_24.m_pszFunction = "Hud_Script_GetScriptID";
        s_bind_24.m_bIsStatic = 0;
        s_bind_24.m_pszReturnType = nullptr;
        s_bind_24.m_pszArgTypes = nullptr;
        s_bind_24.m_nFlags = 0;
        Script_DeduceFunc_140843530(&s_bind_24, (void*)&HudScript_14097e020);
        s_bind_24.m_pAdapter = (void*)&ScriptAdapter_1409bddf0;
        ScriptVM_RegisterFunction(vm, &s_bind_24, false);
    }
    {
        static ScriptFuncBinding s_bind_25;
        s_bind_25.m_pszDescription = "Set the auto text settings for this HUD element";
        ScriptParamVec_Clear(s_bind_25.m_ParamVec);
        s_bind_25.m_pParamTypes = nullptr;
        s_bind_25.m_pszScriptName = "Hud_SetAutoText";
        s_bind_25.m_nParamCount = 0;
        s_bind_25.m_pszFunction = "Hud_Script_SetAutoText";
        s_bind_25.m_bIsStatic = 0;
        s_bind_25.m_pszReturnType = nullptr;
        s_bind_25.m_pszArgTypes = nullptr;
        s_bind_25.m_nFlags = 0;
        Script_DeduceFunc_1409b1fb0(&s_bind_25, (void*)&HudScript_14097e110);
        s_bind_25.m_pAdapter = (void*)&ScriptAdapter_1409bdd10;
        ScriptVM_RegisterFunction(vm, &s_bind_25, false);
    }
    {
        static ScriptFuncBinding s_bind_26;
        s_bind_26.m_pszDescription = "Set the auto text settings for this HUD element";
        ScriptParamVec_Clear(s_bind_26.m_ParamVec);
        s_bind_26.m_pParamTypes = nullptr;
        s_bind_26.m_pszScriptName = "Hud_SetAutoTextWithAlternates";
        s_bind_26.m_nParamCount = 0;
        s_bind_26.m_pszFunction = "Hud_Script_SetAutoTextWithAlternates";
        s_bind_26.m_bIsStatic = 0;
        s_bind_26.m_pszReturnType = nullptr;
        s_bind_26.m_pszArgTypes = nullptr;
        s_bind_26.m_nFlags = 0;
        Script_DeduceFunc_1409b20b0(&s_bind_26, (void*)&HudScript_14097e1a0);
        s_bind_26.m_pAdapter = (void*)&ScriptAdapter_1409bdc20;
        ScriptVM_RegisterFunction(vm, &s_bind_26, false);
    }
    {
        static ScriptFuncBinding s_bind_27;
        s_bind_27.m_pszDescription = "Set the auto text settings for this HUD element";
        ScriptParamVec_Clear(s_bind_27.m_ParamVec);
        s_bind_27.m_pParamTypes = nullptr;
        s_bind_27.m_pszScriptName = "Hud_SetAutoTextVector";
        s_bind_27.m_nParamCount = 0;
        s_bind_27.m_pszFunction = "Hud_Script_SetAutoTextVector";
        s_bind_27.m_bIsStatic = 0;
        s_bind_27.m_pszReturnType = nullptr;
        s_bind_27.m_pszArgTypes = nullptr;
        s_bind_27.m_nFlags = 0;
        Script_DeduceFunc_1409b2200(&s_bind_27, (void*)&HudScript_14097e200);
        s_bind_27.m_pAdapter = (void*)&ScriptAdapter_1409bdb90;
        ScriptVM_RegisterFunction(vm, &s_bind_27, false);
    }
    {
        static ScriptFuncBinding s_bind_28;
        s_bind_28.m_pszDescription = "Set the auto text settings for this HUD element";
        ScriptParamVec_Clear(s_bind_28.m_ParamVec);
        s_bind_28.m_pParamTypes = nullptr;
        s_bind_28.m_pszScriptName = "Hud_SetAutoTextEntity";
        s_bind_28.m_nParamCount = 0;
        s_bind_28.m_pszFunction = "Hud_Script_SetAutoTextEntity";
        s_bind_28.m_bIsStatic = 0;
        s_bind_28.m_pszReturnType = nullptr;
        s_bind_28.m_pszArgTypes = nullptr;
        s_bind_28.m_nFlags = 0;
        Script_DeduceFunc_1409b2300(&s_bind_28, (void*)&HudScript_14097e4f0);
        s_bind_28.m_pAdapter = (void*)&ScriptAdapter_1409bdae0;
        ScriptVM_RegisterFunction(vm, &s_bind_28, false);
    }
    {
        static ScriptFuncBinding s_bind_29;
        s_bind_29.m_pszDescription = "Set the auto text settings for this HUD element. ( localization token, HATT type, start value, end value, transition time );";
        ScriptParamVec_Clear(s_bind_29.m_ParamVec);
        s_bind_29.m_pParamTypes = nullptr;
        s_bind_29.m_pszScriptName = "Hud_SetAutoTextCountTo";
        s_bind_29.m_nParamCount = 0;
        s_bind_29.m_pszFunction = "Hud_Script_SetAutoTextCountTo";
        s_bind_29.m_bIsStatic = 0;
        s_bind_29.m_pszReturnType = nullptr;
        s_bind_29.m_pszArgTypes = nullptr;
        s_bind_29.m_nFlags = 0;
        Script_DeduceFunc_1409b2400(&s_bind_29, (void*)&HudScript_14097e7e0);
        s_bind_29.m_pAdapter = (void*)&ScriptAdapter_1409bda20;
        ScriptVM_RegisterFunction(vm, &s_bind_29, false);
    }
    {
        static ScriptFuncBinding s_bind_30;
        s_bind_30.m_pszDescription = "Enable the auto text updating";
        ScriptParamVec_Clear(s_bind_30.m_ParamVec);
        s_bind_30.m_pParamTypes = nullptr;
        s_bind_30.m_pszScriptName = "Hud_EnableAutoText";
        s_bind_30.m_nParamCount = 0;
        s_bind_30.m_pszFunction = "Hud_Script_EnableAutoText";
        s_bind_30.m_bIsStatic = 0;
        s_bind_30.m_pszReturnType = nullptr;
        s_bind_30.m_pszArgTypes = nullptr;
        s_bind_30.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_30, (void*)&HudScript_14097eb60);
        s_bind_30.m_pAdapter = (void*)&ScriptAdapter_1409bd990;
        ScriptVM_RegisterFunction(vm, &s_bind_30, false);
    }
    {
        static ScriptFuncBinding s_bind_31;
        s_bind_31.m_pszDescription = "Disable the auto text updating";
        ScriptParamVec_Clear(s_bind_31.m_ParamVec);
        s_bind_31.m_pParamTypes = nullptr;
        s_bind_31.m_pszScriptName = "Hud_DisableAutoText";
        s_bind_31.m_nParamCount = 0;
        s_bind_31.m_pszFunction = "Hud_Script_DisableAutoText";
        s_bind_31.m_bIsStatic = 0;
        s_bind_31.m_pszReturnType = nullptr;
        s_bind_31.m_pszArgTypes = nullptr;
        s_bind_31.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_31, (void*)&HudScript_14097ebe0);
        s_bind_31.m_pAdapter = (void*)&ScriptAdapter_1409bd900;
        ScriptVM_RegisterFunction(vm, &s_bind_31, false);
    }
    {
        static ScriptFuncBinding s_bind_32;
        s_bind_32.m_pszDescription = "Returns true if an auto text has been set for it and it is enabled";
        ScriptParamVec_Clear(s_bind_32.m_ParamVec);
        s_bind_32.m_pParamTypes = nullptr;
        s_bind_32.m_pszScriptName = "Hud_IsAutoText";
        s_bind_32.m_nParamCount = 0;
        s_bind_32.m_pszFunction = "Hud_Script_IsAutoText";
        s_bind_32.m_bIsStatic = 0;
        s_bind_32.m_pszReturnType = nullptr;
        s_bind_32.m_pszArgTypes = nullptr;
        s_bind_32.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_32, (void*)&HudScript_14097ec60);
        s_bind_32.m_pAdapter = (void*)&ScriptAdapter_1409bd860;
        ScriptVM_RegisterFunction(vm, &s_bind_32, false);
    }
    {
        static ScriptFuncBinding s_bind_33;
        s_bind_33.m_pszDescription = "Enable replacing key bindings with the actual key";
        ScriptParamVec_Clear(s_bind_33.m_ParamVec);
        s_bind_33.m_pParamTypes = nullptr;
        s_bind_33.m_pszScriptName = "Hud_EnableKeyBindingIcons";
        s_bind_33.m_nParamCount = 0;
        s_bind_33.m_pszFunction = "Hud_Script_EnableKeyBindingIcons";
        s_bind_33.m_bIsStatic = 0;
        s_bind_33.m_pszReturnType = nullptr;
        s_bind_33.m_pszArgTypes = nullptr;
        s_bind_33.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_33, (void*)&HudScript_14097ecd0);
        s_bind_33.m_pAdapter = (void*)&ScriptAdapter_1409bd7f0;
        ScriptVM_RegisterFunction(vm, &s_bind_33, false);
    }
    {
        static ScriptFuncBinding s_bind_34;
        s_bind_34.m_pszDescription = "Disable replacing key bindings with the actual key";
        ScriptParamVec_Clear(s_bind_34.m_ParamVec);
        s_bind_34.m_pParamTypes = nullptr;
        s_bind_34.m_pszScriptName = "Hud_DisableKeyBindingIcons";
        s_bind_34.m_nParamCount = 0;
        s_bind_34.m_pszFunction = "Hud_Script_DisableKeyBindingIcons";
        s_bind_34.m_bIsStatic = 0;
        s_bind_34.m_pszReturnType = nullptr;
        s_bind_34.m_pszArgTypes = nullptr;
        s_bind_34.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_34, (void*)&HudScript_14097eda0);
        s_bind_34.m_pAdapter = (void*)&ScriptAdapter_1409bd780;
        ScriptVM_RegisterFunction(vm, &s_bind_34, false);
    }
    {
        static ScriptFuncBinding s_bind_35;
        s_bind_35.m_pszDescription = "Scale key binding icon sizes by this amount";
        ScriptParamVec_Clear(s_bind_35.m_ParamVec);
        s_bind_35.m_pParamTypes = nullptr;
        s_bind_35.m_pszScriptName = "Hud_SetKeyBindingIconScale";
        s_bind_35.m_nParamCount = 0;
        s_bind_35.m_pszFunction = "Hud_Script_SetKeyBindingIconScale";
        s_bind_35.m_bIsStatic = 0;
        s_bind_35.m_pszReturnType = nullptr;
        s_bind_35.m_pszArgTypes = nullptr;
        s_bind_35.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_35, (void*)&HudScript_14097ee50);
        s_bind_35.m_pAdapter = (void*)&ScriptAdapter_1409bd6e0;
        ScriptVM_RegisterFunction(vm, &s_bind_35, false);
    }
    {
        static ScriptFuncBinding s_bind_36;
        s_bind_36.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_36.m_ParamVec);
        s_bind_36.m_pParamTypes = nullptr;
        s_bind_36.m_pszScriptName = "Hud_GetWidth";
        s_bind_36.m_pszFunction = "Hud_GetWidth";
        s_bind_36.m_nParamCount = 0;
        s_bind_36.m_bIsStatic = 0;
        s_bind_36.m_pszReturnType = nullptr;
        s_bind_36.m_pszArgTypes = nullptr;
        s_bind_36.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_36, (void*)&HudScript_14097ef50);
        s_bind_36.m_pAdapter = (void*)&ScriptAdapter_1409bd630;
        ScriptVM_RegisterFunction(vm, &s_bind_36, false);
    }
    {
        static ScriptFuncBinding s_bind_37;
        s_bind_37.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_37.m_ParamVec);
        s_bind_37.m_pParamTypes = nullptr;
        s_bind_37.m_pszScriptName = "Hud_GetHeight";
        s_bind_37.m_pszFunction = "Hud_GetHeight";
        s_bind_37.m_nParamCount = 0;
        s_bind_37.m_bIsStatic = 0;
        s_bind_37.m_pszReturnType = nullptr;
        s_bind_37.m_pszArgTypes = nullptr;
        s_bind_37.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_37, (void*)&HudScript_14097f010);
        s_bind_37.m_pAdapter = (void*)&ScriptAdapter_1409bd580;
        ScriptVM_RegisterFunction(vm, &s_bind_37, false);
    }
    {
        static ScriptFuncBinding s_bind_38;
        s_bind_38.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_38.m_ParamVec);
        s_bind_38.m_pParamTypes = nullptr;
        s_bind_38.m_pszScriptName = "Hud_GetX";
        s_bind_38.m_pszFunction = "Hud_GetX";
        s_bind_38.m_nParamCount = 0;
        s_bind_38.m_bIsStatic = 0;
        s_bind_38.m_pszReturnType = nullptr;
        s_bind_38.m_pszArgTypes = nullptr;
        s_bind_38.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_38, (void*)&HudScript_14097f1b0);
        s_bind_38.m_pAdapter = (void*)&ScriptAdapter_1409bd4d0;
        ScriptVM_RegisterFunction(vm, &s_bind_38, false);
    }
    {
        static ScriptFuncBinding s_bind_39;
        s_bind_39.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_39.m_ParamVec);
        s_bind_39.m_pParamTypes = nullptr;
        s_bind_39.m_pszScriptName = "Hud_GetY";
        s_bind_39.m_pszFunction = "Hud_GetY";
        s_bind_39.m_nParamCount = 0;
        s_bind_39.m_bIsStatic = 0;
        s_bind_39.m_pszReturnType = nullptr;
        s_bind_39.m_pszArgTypes = nullptr;
        s_bind_39.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_39, (void*)&HudScript_14097f270);
        s_bind_39.m_pAdapter = (void*)&ScriptAdapter_1409bd420;
        ScriptVM_RegisterFunction(vm, &s_bind_39, false);
    }
    {
        static ScriptFuncBinding s_bind_40;
        s_bind_40.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_40.m_ParamVec);
        s_bind_40.m_pParamTypes = nullptr;
        s_bind_40.m_pszScriptName = "Hud_GetAbsX";
        s_bind_40.m_pszFunction = "Hud_GetAbsX";
        s_bind_40.m_nParamCount = 0;
        s_bind_40.m_bIsStatic = 0;
        s_bind_40.m_pszReturnType = nullptr;
        s_bind_40.m_pszArgTypes = nullptr;
        s_bind_40.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_40, (void*)&HudScript_14097f410);
        s_bind_40.m_pAdapter = (void*)&ScriptAdapter_1409bd370;
        ScriptVM_RegisterFunction(vm, &s_bind_40, false);
    }
    {
        static ScriptFuncBinding s_bind_41;
        s_bind_41.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_41.m_ParamVec);
        s_bind_41.m_pParamTypes = nullptr;
        s_bind_41.m_pszScriptName = "Hud_GetAbsY";
        s_bind_41.m_pszFunction = "Hud_GetAbsY";
        s_bind_41.m_nParamCount = 0;
        s_bind_41.m_bIsStatic = 0;
        s_bind_41.m_pszReturnType = nullptr;
        s_bind_41.m_pszArgTypes = nullptr;
        s_bind_41.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_41, (void*)&HudScript_14097f4e0);
        s_bind_41.m_pAdapter = (void*)&ScriptAdapter_1409bd2c0;
        ScriptVM_RegisterFunction(vm, &s_bind_41, false);
    }
    {
        static ScriptFuncBinding s_bind_42;
        s_bind_42.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_42.m_ParamVec);
        s_bind_42.m_pParamTypes = nullptr;
        s_bind_42.m_pszScriptName = "Hud_GetAbsPos";
        s_bind_42.m_pszFunction = "Hud_GetAbsPos";
        s_bind_42.m_nParamCount = 0;
        s_bind_42.m_bIsStatic = 0;
        s_bind_42.m_pszReturnType = nullptr;
        s_bind_42.m_pszArgTypes = nullptr;
        s_bind_42.m_nFlags = 0;
        Script_DeduceFunc_1409b25c0(&s_bind_42, (void*)&HudScript_14097f5b0);
        s_bind_42.m_pAdapter = (void*)&ScriptAdapter_1409bd100;
        ScriptVM_RegisterFunction(vm, &s_bind_42, false);
    }
    {
        static ScriptFuncBinding s_bind_43;
        s_bind_43.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_43.m_ParamVec);
        s_bind_43.m_pParamTypes = nullptr;
        s_bind_43.m_pszScriptName = "Hud_GetParentRelativePos";
        s_bind_43.m_pszFunction = "Hud_GetParentRelativePos";
        s_bind_43.m_nParamCount = 0;
        s_bind_43.m_bIsStatic = 0;
        s_bind_43.m_pszReturnType = nullptr;
        s_bind_43.m_pszArgTypes = nullptr;
        s_bind_43.m_nFlags = 0;
        Script_DeduceFunc_1409b25c0(&s_bind_43, (void*)&HudScript_14097f690);
        s_bind_43.m_pAdapter = (void*)&ScriptAdapter_1409bcf40;
        ScriptVM_RegisterFunction(vm, &s_bind_43, false);
    }
    {
        static ScriptFuncBinding s_bind_44;
        s_bind_44.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_44.m_ParamVec);
        s_bind_44.m_pParamTypes = nullptr;
        s_bind_44.m_pszScriptName = "Hud_GetBaseWidth";
        s_bind_44.m_pszFunction = "Hud_GetBaseWidth";
        s_bind_44.m_nParamCount = 0;
        s_bind_44.m_bIsStatic = 0;
        s_bind_44.m_pszReturnType = nullptr;
        s_bind_44.m_pszArgTypes = nullptr;
        s_bind_44.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_44, (void*)&HudScript_14097f770);
        s_bind_44.m_pAdapter = (void*)&ScriptAdapter_1409bce60;
        ScriptVM_RegisterFunction(vm, &s_bind_44, false);
    }
    {
        static ScriptFuncBinding s_bind_45;
        s_bind_45.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_45.m_ParamVec);
        s_bind_45.m_pParamTypes = nullptr;
        s_bind_45.m_pszScriptName = "Hud_GetBaseHeight";
        s_bind_45.m_pszFunction = "Hud_GetBaseHeight";
        s_bind_45.m_nParamCount = 0;
        s_bind_45.m_bIsStatic = 0;
        s_bind_45.m_pszReturnType = nullptr;
        s_bind_45.m_pszArgTypes = nullptr;
        s_bind_45.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_45, (void*)&HudScript_14097f7c0);
        s_bind_45.m_pAdapter = (void*)&ScriptAdapter_1409bcd80;
        ScriptVM_RegisterFunction(vm, &s_bind_45, false);
    }
    {
        static ScriptFuncBinding s_bind_46;
        s_bind_46.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_46.m_ParamVec);
        s_bind_46.m_pParamTypes = nullptr;
        s_bind_46.m_pszScriptName = "Hud_GetBasePos";
        s_bind_46.m_pszFunction = "Hud_GetBasePos";
        s_bind_46.m_nParamCount = 0;
        s_bind_46.m_bIsStatic = 0;
        s_bind_46.m_pszReturnType = nullptr;
        s_bind_46.m_pszArgTypes = nullptr;
        s_bind_46.m_nFlags = 0;
        Script_DeduceFunc_1409b25c0(&s_bind_46, (void*)&HudScript_14097f810);
        s_bind_46.m_pAdapter = (void*)&ScriptAdapter_1409bcbe0;
        ScriptVM_RegisterFunction(vm, &s_bind_46, false);
    }
    {
        static ScriptFuncBinding s_bind_47;
        s_bind_47.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_47.m_ParamVec);
        s_bind_47.m_pParamTypes = nullptr;
        s_bind_47.m_pszScriptName = "Hud_GetBaseSize";
        s_bind_47.m_pszFunction = "Hud_GetBaseSize";
        s_bind_47.m_nParamCount = 0;
        s_bind_47.m_bIsStatic = 0;
        s_bind_47.m_pszReturnType = nullptr;
        s_bind_47.m_pszArgTypes = nullptr;
        s_bind_47.m_nFlags = 0;
        Script_DeduceFunc_1409b25c0(&s_bind_47, (void*)&HudScript_14097f8c0);
        s_bind_47.m_pAdapter = (void*)&ScriptAdapter_1409bca40;
        ScriptVM_RegisterFunction(vm, &s_bind_47, false);
    }
    {
        static ScriptFuncBinding s_bind_48;
        s_bind_48.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_48.m_ParamVec);
        s_bind_48.m_pParamTypes = nullptr;
        s_bind_48.m_pszScriptName = "Hud_GetBaseX";
        s_bind_48.m_pszFunction = "Hud_GetBaseX";
        s_bind_48.m_nParamCount = 0;
        s_bind_48.m_bIsStatic = 0;
        s_bind_48.m_pszReturnType = nullptr;
        s_bind_48.m_pszArgTypes = nullptr;
        s_bind_48.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_48, (void*)&HudScript_1409805a0);
        s_bind_48.m_pAdapter = (void*)&ScriptAdapter_1409bc960;
        ScriptVM_RegisterFunction(vm, &s_bind_48, false);
    }
    {
        static ScriptFuncBinding s_bind_49;
        s_bind_49.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_49.m_ParamVec);
        s_bind_49.m_pParamTypes = nullptr;
        s_bind_49.m_pszScriptName = "Hud_GetBaseY";
        s_bind_49.m_pszFunction = "Hud_GetBaseY";
        s_bind_49.m_nParamCount = 0;
        s_bind_49.m_bIsStatic = 0;
        s_bind_49.m_pszReturnType = nullptr;
        s_bind_49.m_pszArgTypes = nullptr;
        s_bind_49.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_49, (void*)&HudScript_1409805f0);
        s_bind_49.m_pAdapter = (void*)&ScriptAdapter_1409bc880;
        ScriptVM_RegisterFunction(vm, &s_bind_49, false);
    }
    {
        static ScriptFuncBinding s_bind_50;
        s_bind_50.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_50.m_ParamVec);
        s_bind_50.m_pParamTypes = nullptr;
        s_bind_50.m_pszScriptName = "Hud_SetClampToScreen";
        s_bind_50.m_pszFunction = "Hud_SetClampToScreen";
        s_bind_50.m_nParamCount = 0;
        s_bind_50.m_bIsStatic = 0;
        s_bind_50.m_pszReturnType = nullptr;
        s_bind_50.m_pszArgTypes = nullptr;
        s_bind_50.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_50, (void*)&HudScript_140980640);
        s_bind_50.m_pAdapter = (void*)&ScriptAdapter_1409bc7d0;
        ScriptVM_RegisterFunction(vm, &s_bind_50, false);
    }
    {
        static ScriptFuncBinding s_bind_51;
        s_bind_51.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_51.m_ParamVec);
        s_bind_51.m_pParamTypes = nullptr;
        s_bind_51.m_pszScriptName = "Hud_SetClampBounds";
        s_bind_51.m_pszFunction = "Hud_SetClampBounds";
        s_bind_51.m_nParamCount = 0;
        s_bind_51.m_bIsStatic = 0;
        s_bind_51.m_pszReturnType = nullptr;
        s_bind_51.m_pszArgTypes = nullptr;
        s_bind_51.m_nFlags = 0;
        Script_DeduceFunc_1409b2630(&s_bind_51, (void*)&HudScript_140980b50);
        s_bind_51.m_pAdapter = (void*)&ScriptAdapter_1409bc710;
        ScriptVM_RegisterFunction(vm, &s_bind_51, false);
    }
    {
        static ScriptFuncBinding s_bind_52;
        s_bind_52.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_52.m_ParamVec);
        s_bind_52.m_pParamTypes = nullptr;
        s_bind_52.m_pszScriptName = "Hud_SetWorldSpaceScale";
        s_bind_52.m_pszFunction = "Hud_SetWorldSpaceScale";
        s_bind_52.m_nParamCount = 0;
        s_bind_52.m_bIsStatic = 0;
        s_bind_52.m_pszReturnType = nullptr;
        s_bind_52.m_pszArgTypes = nullptr;
        s_bind_52.m_nFlags = 0;
        Script_DeduceFunc_1409b2700(&s_bind_52, (void*)&HudScript_1409806c0);
        s_bind_52.m_pAdapter = (void*)&ScriptAdapter_1409bc610;
        ScriptVM_RegisterFunction(vm, &s_bind_52, false);
    }
    {
        static ScriptFuncBinding s_bind_53;
        s_bind_53.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_53.m_ParamVec);
        s_bind_53.m_pParamTypes = nullptr;
        s_bind_53.m_pszScriptName = "Hud_SetADSFade";
        s_bind_53.m_pszFunction = "Hud_SetADSFade";
        s_bind_53.m_nParamCount = 0;
        s_bind_53.m_bIsStatic = 0;
        s_bind_53.m_pszReturnType = nullptr;
        s_bind_53.m_pszArgTypes = nullptr;
        s_bind_53.m_nFlags = 0;
        Script_DeduceFunc_1409b2700(&s_bind_53, (void*)&HudScript_140980750);
        s_bind_53.m_pAdapter = (void*)&ScriptAdapter_1409bc520;
        ScriptVM_RegisterFunction(vm, &s_bind_53, false);
    }
    {
        static ScriptFuncBinding s_bind_54;
        s_bind_54.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_54.m_ParamVec);
        s_bind_54.m_pParamTypes = nullptr;
        s_bind_54.m_pszScriptName = "Hud_SetDistanceFade";
        s_bind_54.m_pszFunction = "Hud_SetDistanceFade";
        s_bind_54.m_nParamCount = 0;
        s_bind_54.m_bIsStatic = 0;
        s_bind_54.m_pszReturnType = nullptr;
        s_bind_54.m_pszArgTypes = nullptr;
        s_bind_54.m_nFlags = 0;
        Script_DeduceFunc_1409b2700(&s_bind_54, (void*)&HudScript_1409808d0);
        s_bind_54.m_pAdapter = (void*)&ScriptAdapter_1409bc430;
        ScriptVM_RegisterFunction(vm, &s_bind_54, false);
    }
    {
        static ScriptFuncBinding s_bind_55;
        s_bind_55.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_55.m_ParamVec);
        s_bind_55.m_pParamTypes = nullptr;
        s_bind_55.m_pszScriptName = "Hud_SetFOVFade";
        s_bind_55.m_pszFunction = "Hud_SetFOVFade";
        s_bind_55.m_nParamCount = 0;
        s_bind_55.m_bIsStatic = 0;
        s_bind_55.m_pszReturnType = nullptr;
        s_bind_55.m_pszArgTypes = nullptr;
        s_bind_55.m_nFlags = 0;
        Script_DeduceFunc_1409b2700(&s_bind_55, (void*)&HudScript_140980810);
        s_bind_55.m_pAdapter = (void*)&ScriptAdapter_1409bc340;
        ScriptVM_RegisterFunction(vm, &s_bind_55, false);
    }
    {
        static ScriptFuncBinding s_bind_56;
        s_bind_56.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_56.m_ParamVec);
        s_bind_56.m_pParamTypes = nullptr;
        s_bind_56.m_pszScriptName = "Hud_SetPulsate";
        s_bind_56.m_pszFunction = "Hud_SetPulsate";
        s_bind_56.m_nParamCount = 0;
        s_bind_56.m_bIsStatic = 0;
        s_bind_56.m_pszReturnType = nullptr;
        s_bind_56.m_pszArgTypes = nullptr;
        s_bind_56.m_nFlags = 0;
        Script_DeduceFunc_1409b2820(&s_bind_56, (void*)&HudScript_140980990);
        s_bind_56.m_pAdapter = (void*)&ScriptAdapter_1409bc270;
        ScriptVM_RegisterFunction(vm, &s_bind_56, false);
    }
    {
        static ScriptFuncBinding s_bind_57;
        s_bind_57.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_57.m_ParamVec);
        s_bind_57.m_pParamTypes = nullptr;
        s_bind_57.m_pszScriptName = "Hud_ClearPulsate";
        s_bind_57.m_pszFunction = "Hud_ClearPulsate";
        s_bind_57.m_nParamCount = 0;
        s_bind_57.m_bIsStatic = 0;
        s_bind_57.m_pszReturnType = nullptr;
        s_bind_57.m_pszArgTypes = nullptr;
        s_bind_57.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_57, (void*)&HudScript_140980ae0);
        s_bind_57.m_pAdapter = (void*)&ScriptAdapter_1409bc1e0;
        ScriptVM_RegisterFunction(vm, &s_bind_57, false);
    }
    {
        static ScriptFuncBinding s_bind_58;
        s_bind_58.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_58.m_ParamVec);
        s_bind_58.m_pParamTypes = nullptr;
        s_bind_58.m_pszScriptName = "Hud_SetOffscreenArrow";
        s_bind_58.m_pszFunction = "Hud_SetOffscreenArrow";
        s_bind_58.m_nParamCount = 0;
        s_bind_58.m_bIsStatic = 0;
        s_bind_58.m_pszReturnType = nullptr;
        s_bind_58.m_pszArgTypes = nullptr;
        s_bind_58.m_nFlags = 0;
        Script_DeduceFunc_1407a6be0(&s_bind_58, (void*)&HudScript_140980bc0);
        s_bind_58.m_pAdapter = (void*)&ScriptAdapter_1409bc150;
        ScriptVM_RegisterFunction(vm, &s_bind_58, false);
    }
    {
        static ScriptFuncBinding s_bind_59;
        s_bind_59.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_59.m_ParamVec);
        s_bind_59.m_pParamTypes = nullptr;
        s_bind_59.m_pszScriptName = "Hud_IsOnScreen";
        s_bind_59.m_pszFunction = "Hud_IsOnScreen";
        s_bind_59.m_nParamCount = 0;
        s_bind_59.m_bIsStatic = 0;
        s_bind_59.m_pszReturnType = nullptr;
        s_bind_59.m_pszArgTypes = nullptr;
        s_bind_59.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_59, (void*)&HudScript_1409812d0);
        s_bind_59.m_pAdapter = (void*)&ScriptAdapter_1409bc0c0;
        ScriptVM_RegisterFunction(vm, &s_bind_59, false);
    }
    {
        static ScriptFuncBinding s_bind_60;
        s_bind_60.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_60.m_ParamVec);
        s_bind_60.m_pParamTypes = nullptr;
        s_bind_60.m_pszScriptName = "Hud_IsLabel";
        s_bind_60.m_pszFunction = "Hud_IsLabel";
        s_bind_60.m_nParamCount = 0;
        s_bind_60.m_bIsStatic = 0;
        s_bind_60.m_pszReturnType = nullptr;
        s_bind_60.m_pszArgTypes = nullptr;
        s_bind_60.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_60, (void*)&HudScript_14097eea0);
        s_bind_60.m_pAdapter = (void*)&ScriptAdapter_1409bc020;
        ScriptVM_RegisterFunction(vm, &s_bind_60, false);
    }
    {
        static ScriptFuncBinding s_bind_61;
        s_bind_61.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_61.m_ParamVec);
        s_bind_61.m_pParamTypes = nullptr;
        s_bind_61.m_pszScriptName = "Hud_IsRuiPanel";
        s_bind_61.m_pszFunction = "Hud_IsRuiPanel";
        s_bind_61.m_nParamCount = 0;
        s_bind_61.m_bIsStatic = 0;
        s_bind_61.m_pszReturnType = nullptr;
        s_bind_61.m_pszArgTypes = nullptr;
        s_bind_61.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_61, (void*)&HudScript_14097ef00);
        s_bind_61.m_pAdapter = (void*)&ScriptAdapter_1409bbf80;
        ScriptVM_RegisterFunction(vm, &s_bind_61, false);
    }
    {
        static ScriptFuncBinding s_bind_62;
        s_bind_62.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_62.m_ParamVec);
        s_bind_62.m_pParamTypes = nullptr;
        s_bind_62.m_pszScriptName = "Hud_SetNavUp";
        s_bind_62.m_pszFunction = "Hud_SetNavUp";
        s_bind_62.m_nParamCount = 0;
        s_bind_62.m_bIsStatic = 0;
        s_bind_62.m_pszReturnType = nullptr;
        s_bind_62.m_pszArgTypes = nullptr;
        s_bind_62.m_nFlags = 0;
        Script_DeduceFunc_1409b2920(&s_bind_62, (void*)&HudScript_1409820d0);
        s_bind_62.m_pAdapter = (void*)&ScriptAdapter_1409bbef0;
        ScriptVM_RegisterFunction(vm, &s_bind_62, false);
    }
    {
        static ScriptFuncBinding s_bind_63;
        s_bind_63.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_63.m_ParamVec);
        s_bind_63.m_pParamTypes = nullptr;
        s_bind_63.m_pszScriptName = "Hud_SetNavDown";
        s_bind_63.m_pszFunction = "Hud_SetNavDown";
        s_bind_63.m_nParamCount = 0;
        s_bind_63.m_bIsStatic = 0;
        s_bind_63.m_pszReturnType = nullptr;
        s_bind_63.m_pszArgTypes = nullptr;
        s_bind_63.m_nFlags = 0;
        Script_DeduceFunc_1409b2920(&s_bind_63, (void*)&HudScript_140982180);
        s_bind_63.m_pAdapter = (void*)&ScriptAdapter_1409bbe60;
        ScriptVM_RegisterFunction(vm, &s_bind_63, false);
    }
    {
        static ScriptFuncBinding s_bind_64;
        s_bind_64.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_64.m_ParamVec);
        s_bind_64.m_pParamTypes = nullptr;
        s_bind_64.m_pszScriptName = "Hud_SetNavLeft";
        s_bind_64.m_pszFunction = "Hud_SetNavLeft";
        s_bind_64.m_nParamCount = 0;
        s_bind_64.m_bIsStatic = 0;
        s_bind_64.m_pszReturnType = nullptr;
        s_bind_64.m_pszArgTypes = nullptr;
        s_bind_64.m_nFlags = 0;
        Script_DeduceFunc_1409b2920(&s_bind_64, (void*)&HudScript_140982230);
        s_bind_64.m_pAdapter = (void*)&ScriptAdapter_1409bbdd0;
        ScriptVM_RegisterFunction(vm, &s_bind_64, false);
    }
    {
        static ScriptFuncBinding s_bind_65;
        s_bind_65.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_65.m_ParamVec);
        s_bind_65.m_pParamTypes = nullptr;
        s_bind_65.m_pszScriptName = "Hud_SetNavRight";
        s_bind_65.m_pszFunction = "Hud_SetNavRight";
        s_bind_65.m_nParamCount = 0;
        s_bind_65.m_bIsStatic = 0;
        s_bind_65.m_pszReturnType = nullptr;
        s_bind_65.m_pszArgTypes = nullptr;
        s_bind_65.m_nFlags = 0;
        Script_DeduceFunc_1409b2920(&s_bind_65, (void*)&HudScript_1409822e0);
        s_bind_65.m_pAdapter = (void*)&ScriptAdapter_1409bbd40;
        ScriptVM_RegisterFunction(vm, &s_bind_65, false);
    }
    {
        static ScriptFuncBinding s_bind_66;
        s_bind_66.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_66.m_ParamVec);
        s_bind_66.m_pParamTypes = nullptr;
        s_bind_66.m_pszScriptName = "Hud_SetBaseSize";
        s_bind_66.m_pszFunction = "Hud_SetBaseSize";
        s_bind_66.m_nParamCount = 0;
        s_bind_66.m_bIsStatic = 0;
        s_bind_66.m_pszReturnType = nullptr;
        s_bind_66.m_pszArgTypes = nullptr;
        s_bind_66.m_nFlags = 0;
        Script_DeduceFunc_1409b29c0(&s_bind_66, (void*)&HudScript_1409813a0);
        s_bind_66.m_pAdapter = (void*)&ScriptAdapter_1409bbc70;
        ScriptVM_RegisterFunction(vm, &s_bind_66, false);
    }
    {
        static ScriptFuncBinding s_bind_67;
        s_bind_67.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_67.m_ParamVec);
        s_bind_67.m_pParamTypes = nullptr;
        s_bind_67.m_pszScriptName = "Hud_SetTextTypeWriter";
        s_bind_67.m_pszFunction = "Hud_SetTextTypeWriter";
        s_bind_67.m_nParamCount = 0;
        s_bind_67.m_bIsStatic = 0;
        s_bind_67.m_pszReturnType = nullptr;
        s_bind_67.m_pszArgTypes = nullptr;
        s_bind_67.m_nFlags = 0;
        Script_DeduceFunc_1409b2a90(&s_bind_67, (void*)&HudScript_140986670);
        s_bind_67.m_pAdapter = (void*)&ScriptAdapter_1409bbbb0;
        ScriptVM_RegisterFunction(vm, &s_bind_67, false);
    }
    {
        static ScriptFuncBinding s_bind_68;
        s_bind_68.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_68.m_ParamVec);
        s_bind_68.m_pParamTypes = nullptr;
        s_bind_68.m_pszScriptName = "Hud_SetBasePos";
        s_bind_68.m_pszFunction = "Hud_SetBasePos";
        s_bind_68.m_nParamCount = 0;
        s_bind_68.m_bIsStatic = 0;
        s_bind_68.m_pszReturnType = nullptr;
        s_bind_68.m_pszArgTypes = nullptr;
        s_bind_68.m_nFlags = 0;
        Script_DeduceFunc_1409b29c0(&s_bind_68, (void*)&HudScript_140981320);
        s_bind_68.m_pAdapter = (void*)&ScriptAdapter_1409bbae0;
        ScriptVM_RegisterFunction(vm, &s_bind_68, false);
    }
    {
        static ScriptFuncBinding s_bind_69;
        s_bind_69.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_69.m_ParamVec);
        s_bind_69.m_pParamTypes = nullptr;
        s_bind_69.m_pszScriptName = "Hud_SetBaseColor";
        s_bind_69.m_pszFunction = "Hud_SetBaseColor";
        s_bind_69.m_nParamCount = 0;
        s_bind_69.m_bIsStatic = 0;
        s_bind_69.m_pszReturnType = nullptr;
        s_bind_69.m_pszArgTypes = nullptr;
        s_bind_69.m_nFlags = 0;
        Script_DeduceFunc_1409b2b60(&s_bind_69, (void*)&HudScript_140981e60);
        s_bind_69.m_pAdapter = (void*)&ScriptAdapter_1409bb9e0;
        ScriptVM_RegisterFunction(vm, &s_bind_69, false);
    }
    {
        static ScriptFuncBinding s_bind_70;
        s_bind_70.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_70.m_ParamVec);
        s_bind_70.m_pParamTypes = nullptr;
        s_bind_70.m_pszScriptName = "Hud_SetX";
        s_bind_70.m_pszFunction = "Hud_SetX";
        s_bind_70.m_nParamCount = 0;
        s_bind_70.m_bIsStatic = 0;
        s_bind_70.m_pszReturnType = nullptr;
        s_bind_70.m_pszArgTypes = nullptr;
        s_bind_70.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_70, (void*)&HudScript_140981890);
        s_bind_70.m_pAdapter = (void*)&ScriptAdapter_1409bb940;
        ScriptVM_RegisterFunction(vm, &s_bind_70, false);
    }
    {
        static ScriptFuncBinding s_bind_71;
        s_bind_71.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_71.m_ParamVec);
        s_bind_71.m_pParamTypes = nullptr;
        s_bind_71.m_pszScriptName = "Hud_SetY";
        s_bind_71.m_pszFunction = "Hud_SetY";
        s_bind_71.m_nParamCount = 0;
        s_bind_71.m_bIsStatic = 0;
        s_bind_71.m_pszReturnType = nullptr;
        s_bind_71.m_pszArgTypes = nullptr;
        s_bind_71.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_71, (void*)&HudScript_140981970);
        s_bind_71.m_pAdapter = (void*)&ScriptAdapter_1409bb8a0;
        ScriptVM_RegisterFunction(vm, &s_bind_71, false);
    }
    {
        static ScriptFuncBinding s_bind_72;
        s_bind_72.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_72.m_ParamVec);
        s_bind_72.m_pParamTypes = nullptr;
        s_bind_72.m_pszScriptName = "Hud_OffsetX";
        s_bind_72.m_pszFunction = "Hud_OffsetX";
        s_bind_72.m_nParamCount = 0;
        s_bind_72.m_bIsStatic = 0;
        s_bind_72.m_pszReturnType = nullptr;
        s_bind_72.m_pszArgTypes = nullptr;
        s_bind_72.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_72, (void*)&HudScript_140981a50);
        s_bind_72.m_pAdapter = (void*)&ScriptAdapter_1409bb800;
        ScriptVM_RegisterFunction(vm, &s_bind_72, false);
    }
    {
        static ScriptFuncBinding s_bind_73;
        s_bind_73.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_73.m_ParamVec);
        s_bind_73.m_pParamTypes = nullptr;
        s_bind_73.m_pszScriptName = "Hud_OffsetY";
        s_bind_73.m_pszFunction = "Hud_OffsetY";
        s_bind_73.m_nParamCount = 0;
        s_bind_73.m_bIsStatic = 0;
        s_bind_73.m_pszReturnType = nullptr;
        s_bind_73.m_pszArgTypes = nullptr;
        s_bind_73.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_73, (void*)&HudScript_140981c00);
        s_bind_73.m_pAdapter = (void*)&ScriptAdapter_1409bb760;
        ScriptVM_RegisterFunction(vm, &s_bind_73, false);
    }
    {
        static ScriptFuncBinding s_bind_74;
        s_bind_74.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_74.m_ParamVec);
        s_bind_74.m_pParamTypes = nullptr;
        s_bind_74.m_pszScriptName = "Hud_GetBaseColor";
        s_bind_74.m_pszFunction = "Hud_GetBaseColor";
        s_bind_74.m_nParamCount = 0;
        s_bind_74.m_bIsStatic = 0;
        s_bind_74.m_pszReturnType = nullptr;
        s_bind_74.m_pszArgTypes = nullptr;
        s_bind_74.m_nFlags = 0;
        Script_DeduceFunc_1409b25c0(&s_bind_74, (void*)&HudScript_140981ee0);
        s_bind_74.m_pAdapter = (void*)&ScriptAdapter_1409bb580;
        ScriptVM_RegisterFunction(vm, &s_bind_74, false);
    }
    {
        static ScriptFuncBinding s_bind_75;
        s_bind_75.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_75.m_ParamVec);
        s_bind_75.m_pParamTypes = nullptr;
        s_bind_75.m_pszScriptName = "Hud_GetBaseAlpha";
        s_bind_75.m_pszFunction = "Hud_GetBaseAlpha";
        s_bind_75.m_nParamCount = 0;
        s_bind_75.m_bIsStatic = 0;
        s_bind_75.m_pszReturnType = nullptr;
        s_bind_75.m_pszArgTypes = nullptr;
        s_bind_75.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_75, (void*)&HudScript_140982080);
        s_bind_75.m_pAdapter = (void*)&ScriptAdapter_1409bb4a0;
        ScriptVM_RegisterFunction(vm, &s_bind_75, false);
    }
    {
        static ScriptFuncBinding s_bind_76;
        s_bind_76.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_76.m_ParamVec);
        s_bind_76.m_pParamTypes = nullptr;
        s_bind_76.m_pszScriptName = "Hud_GetCursorPriority";
        s_bind_76.m_pszFunction = "Hud_GetCursorPriority";
        s_bind_76.m_nParamCount = 0;
        s_bind_76.m_bIsStatic = 0;
        s_bind_76.m_pszReturnType = nullptr;
        s_bind_76.m_pszArgTypes = nullptr;
        s_bind_76.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_76, (void*)&HudScript_140981db0);
        s_bind_76.m_pAdapter = (void*)&ScriptAdapter_1409bb3f0;
        ScriptVM_RegisterFunction(vm, &s_bind_76, false);
    }
    {
        static ScriptFuncBinding s_bind_77;
        s_bind_77.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_77.m_ParamVec);
        s_bind_77.m_pParamTypes = nullptr;
        s_bind_77.m_pszScriptName = "Hud_SetCursorPriority";
        s_bind_77.m_pszFunction = "Hud_SetCursorPriority";
        s_bind_77.m_nParamCount = 0;
        s_bind_77.m_bIsStatic = 0;
        s_bind_77.m_pszReturnType = nullptr;
        s_bind_77.m_pszArgTypes = nullptr;
        s_bind_77.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_77, (void*)&HudScript_140981ce0);
        s_bind_77.m_pAdapter = (void*)&ScriptAdapter_1409bb370;
        ScriptVM_RegisterFunction(vm, &s_bind_77, false);
    }
    {
        static ScriptFuncBinding s_bind_78;
        s_bind_78.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_78.m_ParamVec);
        s_bind_78.m_pParamTypes = nullptr;
        s_bind_78.m_pszScriptName = "Hud_SetCursorVelocityModifier";
        s_bind_78.m_pszFunction = "Hud_SetCursorVelocityModifier";
        s_bind_78.m_nParamCount = 0;
        s_bind_78.m_bIsStatic = 0;
        s_bind_78.m_pszReturnType = nullptr;
        s_bind_78.m_pszArgTypes = nullptr;
        s_bind_78.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_78, (void*)&HudScript_140981420);
        s_bind_78.m_pAdapter = (void*)&ScriptAdapter_1409bb2e0;
        ScriptVM_RegisterFunction(vm, &s_bind_78, false);
    }
    {
        static ScriptFuncBinding s_bind_79;
        s_bind_79.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_79.m_ParamVec);
        s_bind_79.m_pParamTypes = nullptr;
        s_bind_79.m_pszScriptName = "Hud_SetCounterscrollScale";
        s_bind_79.m_pszFunction = "Hud_SetCounterscrollScale";
        s_bind_79.m_nParamCount = 0;
        s_bind_79.m_bIsStatic = 0;
        s_bind_79.m_pszReturnType = nullptr;
        s_bind_79.m_pszArgTypes = nullptr;
        s_bind_79.m_nFlags = 0;
        Script_DeduceFunc_1409b2630(&s_bind_79, (void*)&HudScript_1409814a0);
        s_bind_79.m_pAdapter = (void*)&ScriptAdapter_1409bb240;
        ScriptVM_RegisterFunction(vm, &s_bind_79, false);
    }
    {
        static ScriptFuncBinding s_bind_80;
        s_bind_80.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_80.m_ParamVec);
        s_bind_80.m_pParamTypes = nullptr;
        s_bind_80.m_pszScriptName = "Hud_SetBarProgress";
        s_bind_80.m_pszFunction = "Hud_SetBarProgress";
        s_bind_80.m_nParamCount = 0;
        s_bind_80.m_bIsStatic = 0;
        s_bind_80.m_pszReturnType = nullptr;
        s_bind_80.m_pszArgTypes = nullptr;
        s_bind_80.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_80, (void*)&HudScript_14097f970);
        s_bind_80.m_pAdapter = (void*)&ScriptAdapter_1409bb1a0;
        ScriptVM_RegisterFunction(vm, &s_bind_80, false);
    }
    {
        static ScriptFuncBinding s_bind_81;
        s_bind_81.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_81.m_ParamVec);
        s_bind_81.m_pParamTypes = nullptr;
        s_bind_81.m_pszScriptName = "Hud_SetBarProgressAndRate";
        s_bind_81.m_pszFunction = "Hud_SetBarProgressAndRate";
        s_bind_81.m_nParamCount = 0;
        s_bind_81.m_bIsStatic = 0;
        s_bind_81.m_pszReturnType = nullptr;
        s_bind_81.m_pszArgTypes = nullptr;
        s_bind_81.m_nFlags = 0;
        Script_DeduceFunc_1409b2630(&s_bind_81, (void*)&HudScript_14097fa20);
        s_bind_81.m_pAdapter = (void*)&ScriptAdapter_1409bb0f0;
        ScriptVM_RegisterFunction(vm, &s_bind_81, false);
    }
    {
        static ScriptFuncBinding s_bind_82;
        s_bind_82.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_82.m_ParamVec);
        s_bind_82.m_pParamTypes = nullptr;
        s_bind_82.m_pszScriptName = "Hud_SetBarProgressOverTime";
        s_bind_82.m_pszFunction = "Hud_SetBarProgressOverTime";
        s_bind_82.m_nParamCount = 0;
        s_bind_82.m_bIsStatic = 0;
        s_bind_82.m_pszReturnType = nullptr;
        s_bind_82.m_pszArgTypes = nullptr;
        s_bind_82.m_nFlags = 0;
        Script_DeduceFunc_1409b2820(&s_bind_82, (void*)&HudScript_14097fb30);
        s_bind_82.m_pAdapter = (void*)&ScriptAdapter_1409bb020;
        ScriptVM_RegisterFunction(vm, &s_bind_82, false);
    }
    {
        static ScriptFuncBinding s_bind_83;
        s_bind_83.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_83.m_ParamVec);
        s_bind_83.m_pParamTypes = nullptr;
        s_bind_83.m_pszScriptName = "Hud_GetBarProgress";
        s_bind_83.m_pszFunction = "Hud_GetBarProgress";
        s_bind_83.m_nParamCount = 0;
        s_bind_83.m_bIsStatic = 0;
        s_bind_83.m_pszReturnType = nullptr;
        s_bind_83.m_pszArgTypes = nullptr;
        s_bind_83.m_nFlags = 0;
        Script_DeduceFunc_1408433e0(&s_bind_83, (void*)&HudScript_14097fc40);
        s_bind_83.m_pAdapter = (void*)&ScriptAdapter_1409baf70;
        ScriptVM_RegisterFunction(vm, &s_bind_83, false);
    }
    {
        static ScriptFuncBinding s_bind_84;
        s_bind_84.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_84.m_ParamVec);
        s_bind_84.m_pParamTypes = nullptr;
        s_bind_84.m_pszScriptName = "Hud_SetBarSegmentInfo";
        s_bind_84.m_pszFunction = "Hud_SetBarSegmentInfo";
        s_bind_84.m_nParamCount = 0;
        s_bind_84.m_bIsStatic = 0;
        s_bind_84.m_pszReturnType = nullptr;
        s_bind_84.m_pszArgTypes = nullptr;
        s_bind_84.m_nFlags = 0;
        Script_DeduceFunc_1409b29c0(&s_bind_84, (void*)&HudScript_14097fd10);
        s_bind_84.m_pAdapter = (void*)&ScriptAdapter_1409baec0;
        ScriptVM_RegisterFunction(vm, &s_bind_84, false);
    }
    {
        static ScriptFuncBinding s_bind_85;
        s_bind_85.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_85.m_ParamVec);
        s_bind_85.m_pParamTypes = nullptr;
        s_bind_85.m_pszScriptName = "Hud_SetBarInset";
        s_bind_85.m_pszFunction = "Hud_SetBarInset";
        s_bind_85.m_nParamCount = 0;
        s_bind_85.m_bIsStatic = 0;
        s_bind_85.m_pszReturnType = nullptr;
        s_bind_85.m_pszArgTypes = nullptr;
        s_bind_85.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_85, (void*)&HudScript_14097fdd0);
        s_bind_85.m_pAdapter = (void*)&ScriptAdapter_1409bae20;
        ScriptVM_RegisterFunction(vm, &s_bind_85, false);
    }
    {
        static ScriptFuncBinding s_bind_86;
        s_bind_86.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_86.m_ParamVec);
        s_bind_86.m_pParamTypes = nullptr;
        s_bind_86.m_pszScriptName = "Hud_SetBarMargin";
        s_bind_86.m_pszFunction = "Hud_SetBarMargin";
        s_bind_86.m_nParamCount = 0;
        s_bind_86.m_bIsStatic = 0;
        s_bind_86.m_pszReturnType = nullptr;
        s_bind_86.m_pszArgTypes = nullptr;
        s_bind_86.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_86, (void*)&HudScript_14097feb0);
        s_bind_86.m_pAdapter = (void*)&ScriptAdapter_1409bad80;
        ScriptVM_RegisterFunction(vm, &s_bind_86, false);
    }
    {
        static ScriptFuncBinding s_bind_87;
        s_bind_87.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_87.m_ParamVec);
        s_bind_87.m_pParamTypes = nullptr;
        s_bind_87.m_pszScriptName = "Hud_SetBarProgressDirection";
        s_bind_87.m_pszFunction = "Hud_SetBarProgressDirection";
        s_bind_87.m_nParamCount = 0;
        s_bind_87.m_bIsStatic = 0;
        s_bind_87.m_pszReturnType = nullptr;
        s_bind_87.m_pszArgTypes = nullptr;
        s_bind_87.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_87, (void*)&HudScript_14097ff90);
        s_bind_87.m_pAdapter = (void*)&ScriptAdapter_1409bace0;
        ScriptVM_RegisterFunction(vm, &s_bind_87, false);
    }
    {
        static ScriptFuncBinding s_bind_88;
        s_bind_88.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_88.m_ParamVec);
        s_bind_88.m_pParamTypes = nullptr;
        s_bind_88.m_pszScriptName = "Hud_SetBarSegmentFill";
        s_bind_88.m_pszFunction = "Hud_SetBarSegmentFill";
        s_bind_88.m_nParamCount = 0;
        s_bind_88.m_bIsStatic = 0;
        s_bind_88.m_pszReturnType = nullptr;
        s_bind_88.m_pszArgTypes = nullptr;
        s_bind_88.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_88, (void*)&HudScript_140980030);
        s_bind_88.m_pAdapter = (void*)&ScriptAdapter_1409bac40;
        ScriptVM_RegisterFunction(vm, &s_bind_88, false);
    }
    {
        static ScriptFuncBinding s_bind_89;
        s_bind_89.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_89.m_ParamVec);
        s_bind_89.m_pParamTypes = nullptr;
        s_bind_89.m_pszScriptName = "Hud_SetBarProgressSource";
        s_bind_89.m_pszFunction = "Hud_SetBarProgressSource";
        s_bind_89.m_nParamCount = 0;
        s_bind_89.m_bIsStatic = 0;
        s_bind_89.m_pszReturnType = nullptr;
        s_bind_89.m_pszArgTypes = nullptr;
        s_bind_89.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_89, (void*)&HudScript_1409800d0);
        s_bind_89.m_pAdapter = (void*)&ScriptAdapter_1409baba0;
        ScriptVM_RegisterFunction(vm, &s_bind_89, false);
    }
    {
        static ScriptFuncBinding s_bind_90;
        s_bind_90.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_90.m_ParamVec);
        s_bind_90.m_pParamTypes = nullptr;
        s_bind_90.m_pszScriptName = "Hud_SetBarProgressSourceEntity";
        s_bind_90.m_pszFunction = "Hud_SetBarProgressSourceEntity";
        s_bind_90.m_nParamCount = 0;
        s_bind_90.m_bIsStatic = 0;
        s_bind_90.m_pszReturnType = nullptr;
        s_bind_90.m_pszArgTypes = nullptr;
        s_bind_90.m_nFlags = 0;
        Script_DeduceFunc_1409b2c80(&s_bind_90, (void*)&HudScript_1409801f0);
        s_bind_90.m_pAdapter = (void*)&ScriptAdapter_1409bab00;
        ScriptVM_RegisterFunction(vm, &s_bind_90, false);
    }
    {
        static ScriptFuncBinding s_bind_91;
        s_bind_91.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_91.m_ParamVec);
        s_bind_91.m_pParamTypes = nullptr;
        s_bind_91.m_pszScriptName = "Hud_SetBarProgressRemap";
        s_bind_91.m_pszFunction = "Hud_SetBarProgressRemap";
        s_bind_91.m_nParamCount = 0;
        s_bind_91.m_bIsStatic = 0;
        s_bind_91.m_pszReturnType = nullptr;
        s_bind_91.m_pszArgTypes = nullptr;
        s_bind_91.m_nFlags = 0;
        Script_DeduceFunc_1409b2700(&s_bind_91, (void*)&HudScript_1409802b0);
        s_bind_91.m_pAdapter = (void*)&ScriptAdapter_1409baa10;
        ScriptVM_RegisterFunction(vm, &s_bind_91, false);
    }
    {
        static ScriptFuncBinding s_bind_92;
        s_bind_92.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_92.m_ParamVec);
        s_bind_92.m_pParamTypes = nullptr;
        s_bind_92.m_pszScriptName = "Hud_SetBarChangeStyle";
        s_bind_92.m_pszFunction = "Hud_SetBarChangeStyle";
        s_bind_92.m_nParamCount = 0;
        s_bind_92.m_bIsStatic = 0;
        s_bind_92.m_pszReturnType = nullptr;
        s_bind_92.m_pszArgTypes = nullptr;
        s_bind_92.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_92, (void*)&HudScript_1409803c0);
        s_bind_92.m_pAdapter = (void*)&ScriptAdapter_1409ba970;
        ScriptVM_RegisterFunction(vm, &s_bind_92, false);
    }
    {
        static ScriptFuncBinding s_bind_93;
        s_bind_93.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_93.m_ParamVec);
        s_bind_93.m_pParamTypes = nullptr;
        s_bind_93.m_pszScriptName = "Hud_SetBarChangeDir";
        s_bind_93.m_pszFunction = "Hud_SetBarChangeDir";
        s_bind_93.m_nParamCount = 0;
        s_bind_93.m_bIsStatic = 0;
        s_bind_93.m_pszReturnType = nullptr;
        s_bind_93.m_pszArgTypes = nullptr;
        s_bind_93.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_93, (void*)&HudScript_140980500);
        s_bind_93.m_pAdapter = (void*)&ScriptAdapter_1409ba8d0;
        ScriptVM_RegisterFunction(vm, &s_bind_93, false);
    }
    {
        static ScriptFuncBinding s_bind_94;
        s_bind_94.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_94.m_ParamVec);
        s_bind_94.m_pParamTypes = nullptr;
        s_bind_94.m_pszScriptName = "Hud_SetBarChangeDuration";
        s_bind_94.m_pszFunction = "Hud_SetBarChangeDuration";
        s_bind_94.m_nParamCount = 0;
        s_bind_94.m_bIsStatic = 0;
        s_bind_94.m_pszReturnType = nullptr;
        s_bind_94.m_pszArgTypes = nullptr;
        s_bind_94.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_94, (void*)&HudScript_140980460);
        s_bind_94.m_pAdapter = (void*)&ScriptAdapter_1409ba830;
        ScriptVM_RegisterFunction(vm, &s_bind_94, false);
    }
    {
        static ScriptFuncBinding s_bind_95;
        s_bind_95.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_95.m_ParamVec);
        s_bind_95.m_pParamTypes = nullptr;
        s_bind_95.m_pszScriptName = "Hud_ReturnToBaseColor";
        s_bind_95.m_pszFunction = "Hud_ReturnToBaseColor";
        s_bind_95.m_nParamCount = 0;
        s_bind_95.m_bIsStatic = 0;
        s_bind_95.m_pszReturnType = nullptr;
        s_bind_95.m_pszArgTypes = nullptr;
        s_bind_95.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_95, (void*)&HudScript_1409817e0);
        s_bind_95.m_pAdapter = (void*)&ScriptAdapter_1409ba7c0;
        ScriptVM_RegisterFunction(vm, &s_bind_95, false);
    }
    {
        static ScriptFuncBinding s_bind_96;
        s_bind_96.m_pszDescription = "Sets the color of an element with components (red, green, blue, alpha); given as 0-255 values.";
        ScriptParamVec_Clear(s_bind_96.m_ParamVec);
        s_bind_96.m_nParamCount = 3;
        s_bind_96.m_nReturnType = 0;
        s_bind_96.m_pszScriptName = "Hud_SetColor";
        s_bind_96.m_pParamTypes = "......";
        s_bind_96.m_pszFunction = "Hud_Script_SetColor";
        s_bind_96.m_bIsStatic = 0;
        s_bind_96.m_pszReturnType = "";
        s_bind_96.m_pszArgTypes = "";
        s_bind_96.m_nFlags = 0;
        s_bind_96.m_pAdapter = (void*)&ScriptAdapter_1409b2d20;
        ScriptVM_RegisterFunction(vm, &s_bind_96, true);
    }
    {
        static ScriptFuncBinding s_bind_97;
        s_bind_97.m_pszDescription = "Sets the background color of an element with components (red, green, blue, alpha); given as 0-255 values.";
        ScriptParamVec_Clear(s_bind_97.m_ParamVec);
        s_bind_97.m_pParamTypes = "......";
        s_bind_97.m_pszScriptName = "Hud_SetColorBG";
        s_bind_97.m_nParamCount = 3;
        s_bind_97.m_nReturnType = 0;
        s_bind_97.m_pszFunction = "Hud_Script_SetColorBG";
        s_bind_97.m_bIsStatic = 0;
        s_bind_97.m_pszReturnType = "";
        s_bind_97.m_pszArgTypes = "";
        s_bind_97.m_nFlags = 0;
        s_bind_97.m_pAdapter = (void*)&ScriptAdapter_1409b2e60;
        ScriptVM_RegisterFunction(vm, &s_bind_97, true);
    }
    {
        static ScriptFuncBinding s_bind_98;
        s_bind_98.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_98.m_ParamVec);
        s_bind_98.m_pParamTypes = nullptr;
        s_bind_98.m_pszScriptName = "Hud_SetAlpha";
        s_bind_98.m_nParamCount = 0;
        s_bind_98.m_pszFunction = "Hud_Script_SetAlpha";
        s_bind_98.m_bIsStatic = 0;
        s_bind_98.m_pszReturnType = nullptr;
        s_bind_98.m_pszArgTypes = nullptr;
        s_bind_98.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_98, (void*)&HudScript_140982a20);
        s_bind_98.m_pAdapter = (void*)&ScriptAdapter_1409ba720;
        ScriptVM_RegisterFunction(vm, &s_bind_98, false);
    }
    {
        static ScriptFuncBinding s_bind_99;
        s_bind_99.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_99.m_ParamVec);
        s_bind_99.m_pParamTypes = nullptr;
        s_bind_99.m_pszScriptName = "Hud_SetPanelAlpha";
        s_bind_99.m_nParamCount = 0;
        s_bind_99.m_pszFunction = "Hud_Script_SetPanelAlpha";
        s_bind_99.m_bIsStatic = 0;
        s_bind_99.m_pszReturnType = nullptr;
        s_bind_99.m_pszArgTypes = nullptr;
        s_bind_99.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_99, (void*)&HudScript_140982ae0);
        s_bind_99.m_pAdapter = (void*)&ScriptAdapter_1409ba680;
        ScriptVM_RegisterFunction(vm, &s_bind_99, false);
    }
    {
        static ScriptFuncBinding s_bind_100;
        s_bind_100.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_100.m_ParamVec);
        s_bind_100.m_pParamTypes = nullptr;
        s_bind_100.m_pszScriptName = "Hud_GetPanelAlpha";
        s_bind_100.m_nParamCount = 0;
        s_bind_100.m_pszFunction = "Hud_Script_GetPanelAlpha";
        s_bind_100.m_bIsStatic = 0;
        s_bind_100.m_pszReturnType = nullptr;
        s_bind_100.m_pszArgTypes = nullptr;
        s_bind_100.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_100, (void*)&HudScript_140982b50);
        s_bind_100.m_pAdapter = (void*)&ScriptAdapter_1409ba5a0;
        ScriptVM_RegisterFunction(vm, &s_bind_100, false);
    }
    {
        static ScriptFuncBinding s_bind_101;
        s_bind_101.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_101.m_ParamVec);
        s_bind_101.m_pParamTypes = nullptr;
        s_bind_101.m_pszScriptName = "Hud_GetAlpha";
        s_bind_101.m_pszFunction = "Hud_GetAlpha";
        s_bind_101.m_nParamCount = 0;
        s_bind_101.m_bIsStatic = 0;
        s_bind_101.m_pszReturnType = nullptr;
        s_bind_101.m_pszArgTypes = nullptr;
        s_bind_101.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_101, (void*)&HudScript_140982bb0);
        s_bind_101.m_pAdapter = (void*)&ScriptAdapter_1409ba4f0;
        ScriptVM_RegisterFunction(vm, &s_bind_101, false);
    }
    {
        static ScriptFuncBinding s_bind_102;
        s_bind_102.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_102.m_ParamVec);
        s_bind_102.m_pParamTypes = nullptr;
        s_bind_102.m_pszScriptName = "Hud_SetBaseAlpha";
        s_bind_102.m_pszFunction = "Hud_SetBaseAlpha";
        s_bind_102.m_nParamCount = 0;
        s_bind_102.m_bIsStatic = 0;
        s_bind_102.m_pszReturnType = nullptr;
        s_bind_102.m_pszArgTypes = nullptr;
        s_bind_102.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_102, (void*)&HudScript_140981fd0);
        s_bind_102.m_pAdapter = (void*)&ScriptAdapter_1409ba470;
        ScriptVM_RegisterFunction(vm, &s_bind_102, false);
    }
    {
        static ScriptFuncBinding s_bind_103;
        s_bind_103.m_pszDescription = "Get the estimated drawn width of this label.";
        ScriptParamVec_Clear(s_bind_103.m_ParamVec);
        s_bind_103.m_pParamTypes = nullptr;
        s_bind_103.m_pszScriptName = "Hud_GetTextWidth";
        s_bind_103.m_pszFunction = "Hud_GetTextWidth";
        s_bind_103.m_nParamCount = 0;
        s_bind_103.m_bIsStatic = 0;
        s_bind_103.m_pszReturnType = nullptr;
        s_bind_103.m_pszArgTypes = nullptr;
        s_bind_103.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_103, (void*)&HudScript_140982c80);
        s_bind_103.m_pAdapter = (void*)&ScriptAdapter_1409ba3c0;
        ScriptVM_RegisterFunction(vm, &s_bind_103, false);
    }
    {
        static ScriptFuncBinding s_bind_104;
        s_bind_104.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_104.m_ParamVec);
        s_bind_104.m_pParamTypes = nullptr;
        s_bind_104.m_pszScriptName = "Hud_SetEntity";
        s_bind_104.m_nParamCount = 0;
        s_bind_104.m_pszFunction = "Hud_Script_SetEntity";
        s_bind_104.m_bIsStatic = 0;
        s_bind_104.m_pszReturnType = nullptr;
        s_bind_104.m_pszArgTypes = nullptr;
        s_bind_104.m_nFlags = 0;
        Script_DeduceFunc_1409b2fa0(&s_bind_104, (void*)&HudScript_140983c50);
        s_bind_104.m_pAdapter = (void*)&ScriptAdapter_1409ba2d0;
        ScriptVM_RegisterFunction(vm, &s_bind_104, false);
    }
    {
        static ScriptFuncBinding s_bind_105;
        s_bind_105.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_105.m_ParamVec);
        s_bind_105.m_pParamTypes = nullptr;
        s_bind_105.m_pszScriptName = "Hud_SetEntityOverhead";
        s_bind_105.m_nParamCount = 0;
        s_bind_105.m_pszFunction = "Hud_Script_SetEntityOverhead";
        s_bind_105.m_bIsStatic = 0;
        s_bind_105.m_pszReturnType = nullptr;
        s_bind_105.m_pszArgTypes = nullptr;
        s_bind_105.m_nFlags = 0;
        Script_DeduceFunc_1409b2fa0(&s_bind_105, (void*)&HudScript_140983ce0);
        s_bind_105.m_pAdapter = (void*)&ScriptAdapter_1409ba1e0;
        ScriptVM_RegisterFunction(vm, &s_bind_105, false);
    }
    {
        static ScriptFuncBinding s_bind_106;
        s_bind_106.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_106.m_ParamVec);
        s_bind_106.m_pParamTypes = nullptr;
        s_bind_106.m_pszScriptName = "Hud_SetHideOnEntityOverheadCloak";
        s_bind_106.m_pszFunction = "Hud_SetHideOnEntityOverheadCloak";
        s_bind_106.m_nParamCount = 0;
        s_bind_106.m_bIsStatic = 0;
        s_bind_106.m_pszReturnType = nullptr;
        s_bind_106.m_pszArgTypes = nullptr;
        s_bind_106.m_nFlags = 0;
        Script_DeduceFunc_1407a6be0(&s_bind_106, (void*)&HudScript_140983d70);
        s_bind_106.m_pAdapter = (void*)&ScriptAdapter_1409ba150;
        ScriptVM_RegisterFunction(vm, &s_bind_106, false);
    }
    {
        static ScriptFuncBinding s_bind_107;
        s_bind_107.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_107.m_ParamVec);
        s_bind_107.m_pParamTypes = nullptr;
        s_bind_107.m_pszScriptName = "Hud_SetOrigin";
        s_bind_107.m_pszFunction = "Hud_SetOrigin";
        s_bind_107.m_nParamCount = 0;
        s_bind_107.m_bIsStatic = 0;
        s_bind_107.m_pszReturnType = nullptr;
        s_bind_107.m_pszArgTypes = nullptr;
        s_bind_107.m_nFlags = 0;
        Script_DeduceFunc_1409b30c0(&s_bind_107, (void*)&HudScript_140983f90);
        s_bind_107.m_pAdapter = (void*)&ScriptAdapter_1409ba0c0;
        ScriptVM_RegisterFunction(vm, &s_bind_107, false);
    }
    {
        static ScriptFuncBinding s_bind_108;
        s_bind_108.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_108.m_ParamVec);
        s_bind_108.m_pParamTypes = nullptr;
        s_bind_108.m_pszScriptName = "Hud_ClearWorldOrigin";
        s_bind_108.m_pszFunction = "Hud_ClearWorldOrigin";
        s_bind_108.m_nParamCount = 0;
        s_bind_108.m_bIsStatic = 0;
        s_bind_108.m_pszReturnType = nullptr;
        s_bind_108.m_pszArgTypes = nullptr;
        s_bind_108.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_108, (void*)&HudScript_140984030);
        s_bind_108.m_pAdapter = (void*)&ScriptAdapter_1409ba030;
        ScriptVM_RegisterFunction(vm, &s_bind_108, false);
    }
    {
        static ScriptFuncBinding s_bind_109;
        s_bind_109.m_pszDescription = "Adds a hint to the hint system with a max of 3 string args to the hint.";
        ScriptParamVec_Clear(s_bind_109.m_ParamVec);
        s_bind_109.m_pParamTypes = "......";
        s_bind_109.m_pszArgTypes = "float, float, asset, string, [param1, param2, param3...]";
        s_bind_109.m_nParamCount = 3;
        s_bind_109.m_nReturnType = 0;
        s_bind_109.m_pszScriptName = "AddPlayerHint";
        s_bind_109.m_pszFunction = "AddPlayerHint";
        s_bind_109.m_bIsStatic = 1;
        s_bind_109.m_pszReturnType = "";
        s_bind_109.m_nFlags = 0;
        s_bind_109.m_pAdapter = (void*)&ScriptAdapter_1409b3160;
        ScriptVM_RegisterFunction(vm, &s_bind_109, true);
    }
    {
        static ScriptFuncBinding s_bind_110;
        s_bind_110.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_110.m_ParamVec);
        s_bind_110.m_pParamTypes = nullptr;
        s_bind_110.m_pszScriptName = "HidePlayerHint";
        s_bind_110.m_pszFunction = "HidePlayerHint";
        s_bind_110.m_nParamCount = 0;
        s_bind_110.m_bIsStatic = 0;
        s_bind_110.m_pszReturnType = nullptr;
        s_bind_110.m_pszArgTypes = nullptr;
        s_bind_110.m_nFlags = 0;
        Script_DeduceFunc_140698e30(&s_bind_110, (void*)&HudScript_14099e070);
        s_bind_110.m_pAdapter = (void*)&ScriptAdapter_1409b9f70;
        ScriptVM_RegisterFunction(vm, &s_bind_110, false);
    }
    {
        static ScriptFuncBinding s_bind_111;
        s_bind_111.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_111.m_ParamVec);
        s_bind_111.m_pParamTypes = nullptr;
        s_bind_111.m_pszScriptName = "Hud_SetScale";
        s_bind_111.m_pszFunction = "Hud_SetScale";
        s_bind_111.m_nParamCount = 0;
        s_bind_111.m_bIsStatic = 0;
        s_bind_111.m_pszReturnType = nullptr;
        s_bind_111.m_pszArgTypes = nullptr;
        s_bind_111.m_nFlags = 0;
        Script_DeduceFunc_1409b2630(&s_bind_111, (void*)&HudScript_140984d20);
        s_bind_111.m_pAdapter = (void*)&ScriptAdapter_1409b9ec0;
        ScriptVM_RegisterFunction(vm, &s_bind_111, false);
    }
    {
        static ScriptFuncBinding s_bind_112;
        s_bind_112.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_112.m_ParamVec);
        s_bind_112.m_pParamTypes = nullptr;
        s_bind_112.m_pszScriptName = "Hud_SetScaleX";
        s_bind_112.m_pszFunction = "Hud_SetScaleX";
        s_bind_112.m_nParamCount = 0;
        s_bind_112.m_bIsStatic = 0;
        s_bind_112.m_pszReturnType = nullptr;
        s_bind_112.m_pszArgTypes = nullptr;
        s_bind_112.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_112, (void*)&HudScript_140984ea0);
        s_bind_112.m_pAdapter = (void*)&ScriptAdapter_1409b9e20;
        ScriptVM_RegisterFunction(vm, &s_bind_112, false);
    }
    {
        static ScriptFuncBinding s_bind_113;
        s_bind_113.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_113.m_ParamVec);
        s_bind_113.m_pParamTypes = nullptr;
        s_bind_113.m_pszScriptName = "Hud_SetScaleY";
        s_bind_113.m_pszFunction = "Hud_SetScaleY";
        s_bind_113.m_nParamCount = 0;
        s_bind_113.m_bIsStatic = 0;
        s_bind_113.m_pszReturnType = nullptr;
        s_bind_113.m_pszArgTypes = nullptr;
        s_bind_113.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_113, (void*)&HudScript_140984ff0);
        s_bind_113.m_pAdapter = (void*)&ScriptAdapter_1409b9d80;
        ScriptVM_RegisterFunction(vm, &s_bind_113, false);
    }
    {
        static ScriptFuncBinding s_bind_114;
        s_bind_114.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_114.m_ParamVec);
        s_bind_114.m_pParamTypes = nullptr;
        s_bind_114.m_pszScriptName = "Hud_GetScaleX";
        s_bind_114.m_pszFunction = "Hud_GetScaleX";
        s_bind_114.m_nParamCount = 0;
        s_bind_114.m_bIsStatic = 0;
        s_bind_114.m_pszReturnType = nullptr;
        s_bind_114.m_pszArgTypes = nullptr;
        s_bind_114.m_nFlags = 0;
        Script_DeduceFunc_1408433e0(&s_bind_114, (void*)&HudScript_1409850f0);
        s_bind_114.m_pAdapter = (void*)&ScriptAdapter_1409b9ca0;
        ScriptVM_RegisterFunction(vm, &s_bind_114, false);
    }
    {
        static ScriptFuncBinding s_bind_115;
        s_bind_115.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_115.m_ParamVec);
        s_bind_115.m_pParamTypes = nullptr;
        s_bind_115.m_pszScriptName = "Hud_GetScaleY";
        s_bind_115.m_pszFunction = "Hud_GetScaleY";
        s_bind_115.m_nParamCount = 0;
        s_bind_115.m_bIsStatic = 0;
        s_bind_115.m_pszReturnType = nullptr;
        s_bind_115.m_pszArgTypes = nullptr;
        s_bind_115.m_nFlags = 0;
        Script_DeduceFunc_1408433e0(&s_bind_115, (void*)&HudScript_1409851a0);
        s_bind_115.m_pAdapter = (void*)&ScriptAdapter_1409b9bc0;
        ScriptVM_RegisterFunction(vm, &s_bind_115, false);
    }
    {
        static ScriptFuncBinding s_bind_116;
        s_bind_116.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_116.m_ParamVec);
        s_bind_116.m_pParamTypes = nullptr;
        s_bind_116.m_pszScriptName = "Hud_ReturnToBasePos";
        s_bind_116.m_pszFunction = "Hud_ReturnToBasePos";
        s_bind_116.m_nParamCount = 0;
        s_bind_116.m_bIsStatic = 0;
        s_bind_116.m_pszReturnType = nullptr;
        s_bind_116.m_pszArgTypes = nullptr;
        s_bind_116.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_116, (void*)&HudScript_140981660);
        s_bind_116.m_pAdapter = (void*)&ScriptAdapter_1409b9b40;
        ScriptVM_RegisterFunction(vm, &s_bind_116, false);
    }
    {
        static ScriptFuncBinding s_bind_117;
        s_bind_117.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_117.m_ParamVec);
        s_bind_117.m_pParamTypes = nullptr;
        s_bind_117.m_pszScriptName = "Hud_ReturnToBaseSize";
        s_bind_117.m_pszFunction = "Hud_ReturnToBaseSize";
        s_bind_117.m_nParamCount = 0;
        s_bind_117.m_bIsStatic = 0;
        s_bind_117.m_pszReturnType = nullptr;
        s_bind_117.m_pszArgTypes = nullptr;
        s_bind_117.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_117, (void*)&HudScript_140981720);
        s_bind_117.m_pAdapter = (void*)&ScriptAdapter_1409b9ac0;
        ScriptVM_RegisterFunction(vm, &s_bind_117, false);
    }
    {
        static ScriptFuncBinding s_bind_118;
        s_bind_118.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_118.m_ParamVec);
        s_bind_118.m_pParamTypes = nullptr;
        s_bind_118.m_pszScriptName = "Hud_IsSelected";
        s_bind_118.m_pszFunction = "Hud_IsSelected";
        s_bind_118.m_nParamCount = 0;
        s_bind_118.m_bIsStatic = 0;
        s_bind_118.m_pszReturnType = nullptr;
        s_bind_118.m_pszArgTypes = nullptr;
        s_bind_118.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_118, (void*)&HudScript_1409843e0);
        s_bind_118.m_pAdapter = (void*)&ScriptAdapter_1409b9a50;
        ScriptVM_RegisterFunction(vm, &s_bind_118, false);
    }
    {
        static ScriptFuncBinding s_bind_119;
        s_bind_119.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_119.m_ParamVec);
        s_bind_119.m_pParamTypes = nullptr;
        s_bind_119.m_pszScriptName = "Hud_IsLocked";
        s_bind_119.m_pszFunction = "Hud_IsLocked";
        s_bind_119.m_nParamCount = 0;
        s_bind_119.m_bIsStatic = 0;
        s_bind_119.m_pszReturnType = nullptr;
        s_bind_119.m_pszArgTypes = nullptr;
        s_bind_119.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_119, (void*)&HudScript_140984540);
        s_bind_119.m_pAdapter = (void*)&ScriptAdapter_1409b99c0;
        ScriptVM_RegisterFunction(vm, &s_bind_119, false);
    }
    {
        static ScriptFuncBinding s_bind_120;
        s_bind_120.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_120.m_ParamVec);
        s_bind_120.m_pParamTypes = nullptr;
        s_bind_120.m_pszScriptName = "Hud_IsNew";
        s_bind_120.m_pszFunction = "Hud_IsNew";
        s_bind_120.m_nParamCount = 0;
        s_bind_120.m_bIsStatic = 0;
        s_bind_120.m_pszReturnType = nullptr;
        s_bind_120.m_pszArgTypes = nullptr;
        s_bind_120.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_120, (void*)&HudScript_1409844b0);
        s_bind_120.m_pAdapter = (void*)&ScriptAdapter_1409b9930;
        ScriptVM_RegisterFunction(vm, &s_bind_120, false);
    }
    {
        static ScriptFuncBinding s_bind_121;
        s_bind_121.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_121.m_ParamVec);
        s_bind_121.m_pParamTypes = nullptr;
        s_bind_121.m_pszScriptName = "Hud_SetSelected";
        s_bind_121.m_pszFunction = "Hud_SetSelected";
        s_bind_121.m_nParamCount = 0;
        s_bind_121.m_bIsStatic = 0;
        s_bind_121.m_pszReturnType = nullptr;
        s_bind_121.m_pszArgTypes = nullptr;
        s_bind_121.m_nFlags = 0;
        Script_DeduceFunc_1407a6be0(&s_bind_121, (void*)&HudScript_1409845d0);
        s_bind_121.m_pAdapter = (void*)&ScriptAdapter_1409b98a0;
        ScriptVM_RegisterFunction(vm, &s_bind_121, false);
    }
    {
        static ScriptFuncBinding s_bind_122;
        s_bind_122.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_122.m_ParamVec);
        s_bind_122.m_pParamTypes = nullptr;
        s_bind_122.m_pszScriptName = "Hud_SetLocked";
        s_bind_122.m_pszFunction = "Hud_SetLocked";
        s_bind_122.m_nParamCount = 0;
        s_bind_122.m_bIsStatic = 0;
        s_bind_122.m_pszReturnType = nullptr;
        s_bind_122.m_pszArgTypes = nullptr;
        s_bind_122.m_nFlags = 0;
        Script_DeduceFunc_1407a6be0(&s_bind_122, (void*)&HudScript_140984740);
        s_bind_122.m_pAdapter = (void*)&ScriptAdapter_1409b9810;
        ScriptVM_RegisterFunction(vm, &s_bind_122, false);
    }
    {
        static ScriptFuncBinding s_bind_123;
        s_bind_123.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_123.m_ParamVec);
        s_bind_123.m_pParamTypes = nullptr;
        s_bind_123.m_pszScriptName = "Hud_SetNew";
        s_bind_123.m_pszFunction = "Hud_SetNew";
        s_bind_123.m_nParamCount = 0;
        s_bind_123.m_bIsStatic = 0;
        s_bind_123.m_pszReturnType = nullptr;
        s_bind_123.m_pszArgTypes = nullptr;
        s_bind_123.m_nFlags = 0;
        Script_DeduceFunc_1407a6be0(&s_bind_123, (void*)&HudScript_140984680);
        s_bind_123.m_pAdapter = (void*)&ScriptAdapter_1409b9780;
        ScriptVM_RegisterFunction(vm, &s_bind_123, false);
    }
    {
        static ScriptFuncBinding s_bind_124;
        s_bind_124.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_124.m_ParamVec);
        s_bind_124.m_pParamTypes = nullptr;
        s_bind_124.m_pszScriptName = "Hud_GetListSize";
        s_bind_124.m_pszFunction = "Hud_GetListSize";
        s_bind_124.m_nParamCount = 0;
        s_bind_124.m_bIsStatic = 0;
        s_bind_124.m_pszReturnType = nullptr;
        s_bind_124.m_pszArgTypes = nullptr;
        s_bind_124.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_124, (void*)&HudScript_140984800);
        s_bind_124.m_pAdapter = (void*)&ScriptAdapter_1409b96d0;
        ScriptVM_RegisterFunction(vm, &s_bind_124, false);
    }
    {
        static ScriptFuncBinding s_bind_125;
        s_bind_125.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_125.m_ParamVec);
        s_bind_125.m_pParamTypes = nullptr;
        s_bind_125.m_pszScriptName = "Hud_GetListItem";
        s_bind_125.m_pszFunction = "Hud_GetListItem";
        s_bind_125.m_nParamCount = 0;
        s_bind_125.m_bIsStatic = 0;
        s_bind_125.m_pszReturnType = nullptr;
        s_bind_125.m_pszArgTypes = nullptr;
        s_bind_125.m_nFlags = 0;
        Script_DeduceFunc_1409b31a0(&s_bind_125, (void*)&HudScript_1409848d0);
        s_bind_125.m_pAdapter = (void*)&ScriptAdapter_1409b9620;
        ScriptVM_RegisterFunction(vm, &s_bind_125, false);
    }
    {
        static ScriptFuncBinding s_bind_126;
        s_bind_126.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_126.m_ParamVec);
        s_bind_126.m_pParamTypes = nullptr;
        s_bind_126.m_pszScriptName = "Hud_GetListSelectedItem";
        s_bind_126.m_pszFunction = "Hud_GetListSelectedItem";
        s_bind_126.m_nParamCount = 0;
        s_bind_126.m_bIsStatic = 0;
        s_bind_126.m_pszReturnType = nullptr;
        s_bind_126.m_pszArgTypes = nullptr;
        s_bind_126.m_nFlags = 0;
        Script_DeduceFunc_1407a7330(&s_bind_126, (void*)&HudScript_1409849e0);
        s_bind_126.m_pAdapter = (void*)&ScriptAdapter_1409b9590;
        ScriptVM_RegisterFunction(vm, &s_bind_126, false);
    }
    {
        static ScriptFuncBinding s_bind_127;
        s_bind_127.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_127.m_ParamVec);
        s_bind_127.m_pParamTypes = nullptr;
        s_bind_127.m_pszScriptName = "Hud_GetListPanelSelectedItem";
        s_bind_127.m_pszFunction = "Hud_GetListPanelSelectedItem";
        s_bind_127.m_nParamCount = 0;
        s_bind_127.m_bIsStatic = 0;
        s_bind_127.m_pszReturnType = nullptr;
        s_bind_127.m_pszArgTypes = nullptr;
        s_bind_127.m_nFlags = 0;
        Script_DeduceFunc_140843530(&s_bind_127, (void*)&HudScript_140984a90);
        s_bind_127.m_pAdapter = (void*)&ScriptAdapter_1409b94f0;
        ScriptVM_RegisterFunction(vm, &s_bind_127, false);
    }
    {
        static ScriptFuncBinding s_bind_128;
        s_bind_128.m_pszDescription = "Returns the name of the row that is currently selected in a ListPanel";
        ScriptParamVec_Clear(s_bind_128.m_ParamVec);
        s_bind_128.m_pParamTypes = nullptr;
        s_bind_128.m_pszScriptName = "Hud_GetListPanelSelectionRowNum";
        s_bind_128.m_pszFunction = "Hud_GetListPanelSelectionRowNum";
        s_bind_128.m_nParamCount = 0;
        s_bind_128.m_bIsStatic = 0;
        s_bind_128.m_pszReturnType = nullptr;
        s_bind_128.m_pszArgTypes = nullptr;
        s_bind_128.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_128, (void*)&HudScript_140984ba0);
        s_bind_128.m_pAdapter = (void*)&ScriptAdapter_1409b9440;
        ScriptVM_RegisterFunction(vm, &s_bind_128, false);
    }
    {
        static ScriptFuncBinding s_bind_129;
        s_bind_129.m_pszDescription = "Returns the number of rows that are in a ListPanel";
        ScriptParamVec_Clear(s_bind_129.m_ParamVec);
        s_bind_129.m_pParamTypes = nullptr;
        s_bind_129.m_pszScriptName = "Hud_GetListPanelRowCount";
        s_bind_129.m_pszFunction = "Hud_GetListPanelRowCount";
        s_bind_129.m_nParamCount = 0;
        s_bind_129.m_bIsStatic = 0;
        s_bind_129.m_pszReturnType = nullptr;
        s_bind_129.m_pszArgTypes = nullptr;
        s_bind_129.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_129, (void*)&HudScript_140984c30);
        s_bind_129.m_pAdapter = (void*)&ScriptAdapter_1409b9390;
        ScriptVM_RegisterFunction(vm, &s_bind_129, false);
    }
    {
        static ScriptFuncBinding s_bind_130;
        s_bind_130.m_pszDescription = "Sets the pin sibling by name";
        ScriptParamVec_Clear(s_bind_130.m_ParamVec);
        s_bind_130.m_pParamTypes = nullptr;
        s_bind_130.m_pszScriptName = "Hud_SetPinSibling";
        s_bind_130.m_pszFunction = "Hud_SetPinSibling";
        s_bind_130.m_nParamCount = 0;
        s_bind_130.m_bIsStatic = 0;
        s_bind_130.m_pszReturnType = nullptr;
        s_bind_130.m_pszArgTypes = nullptr;
        s_bind_130.m_nFlags = 0;
        Script_DeduceFunc_1407a6c80(&s_bind_130, (void*)&HudScript_140984cb0);
        s_bind_130.m_pAdapter = (void*)&ScriptAdapter_1409b92e0;
        ScriptVM_RegisterFunction(vm, &s_bind_130, false);
    }
    {
        static ScriptFuncBinding s_bind_131;
        s_bind_131.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_131.m_ParamVec);
        s_bind_131.m_nParamCount = 1;
        s_bind_131.m_nReturnType = 0;
        s_bind_131.m_pszScriptName = "Hud_MoveOverTime";
        s_bind_131.m_pParamTypes = "..nnni";
        s_bind_131.m_pszFunction = "Hud_Script_MoveOverTime";
        s_bind_131.m_bIsStatic = 0;
        s_bind_131.m_pszReturnType = "";
        s_bind_131.m_pszArgTypes = "x, y, duration, [interpolator]";
        s_bind_131.m_nFlags = 0;
        s_bind_131.m_pAdapter = (void*)&ScriptAdapter_1409b3240;
        ScriptVM_RegisterFunction(vm, &s_bind_131, true);
    }
    {
        static ScriptFuncBinding s_bind_132;
        s_bind_132.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_132.m_ParamVec);
        s_bind_132.m_nParamCount = 1;
        s_bind_132.m_nReturnType = 0;
        s_bind_132.m_pParamTypes = "..iiiini";
        s_bind_132.m_bIsStatic = 0;
        s_bind_132.m_pszArgTypes = "r, g, b, a, duration, [interpolator]";
        s_bind_132.m_pszReturnType = "";
        s_bind_132.m_pszScriptName = "Hud_ColorOverTime";
        s_bind_132.m_nFlags = 0;
        s_bind_132.m_pszFunction = "Hud_Script_ColorOverTime";
        s_bind_132.m_pAdapter = (void*)&ScriptAdapter_1409b3380;
        ScriptVM_RegisterFunction(vm, &s_bind_132, true);
    }
    {
        static ScriptFuncBinding s_bind_133;
        s_bind_133.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_133.m_ParamVec);
        s_bind_133.m_pParamTypes = "..nnni";
        s_bind_133.m_pszArgTypes = "wScale, hScale, duration, [interpolator]";
        s_bind_133.m_nParamCount = 1;
        s_bind_133.m_nReturnType = 0;
        s_bind_133.m_pszScriptName = "Hud_ScaleOverTime";
        s_bind_133.m_bIsStatic = 0;
        s_bind_133.m_pszFunction = "Hud_Script_ScaleOverTime";
        s_bind_133.m_pszReturnType = "";
        s_bind_133.m_nFlags = 0;
        s_bind_133.m_pAdapter = (void*)&ScriptAdapter_1409b34c0;
        ScriptVM_RegisterFunction(vm, &s_bind_133, true);
    }
    {
        static ScriptFuncBinding s_bind_134;
        s_bind_134.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_134.m_ParamVec);
        s_bind_134.m_pParamTypes = "..nnni";
        s_bind_134.m_pszScriptName = "Hud_OffsetOverTime";
        s_bind_134.m_nParamCount = 1;
        s_bind_134.m_nReturnType = 0;
        s_bind_134.m_pszFunction = "Hud_Script_OffsetOverTime";
        s_bind_134.m_bIsStatic = 0;
        s_bind_134.m_pszReturnType = "";
        s_bind_134.m_pszArgTypes = "x, y, duration, [interpolator]";
        s_bind_134.m_nFlags = 0;
        s_bind_134.m_pAdapter = (void*)&ScriptAdapter_1409b3600;
        ScriptVM_RegisterFunction(vm, &s_bind_134, true);
    }
    {
        static ScriptFuncBinding s_bind_135;
        s_bind_135.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_135.m_ParamVec);
        s_bind_135.m_nParamCount = 1;
        s_bind_135.m_nReturnType = 0;
        s_bind_135.m_pParamTypes = "..ini";
        s_bind_135.m_bIsStatic = 0;
        s_bind_135.m_pszArgTypes = "a, duration, [interpolator]";
        s_bind_135.m_pszReturnType = "";
        s_bind_135.m_pszScriptName = "Hud_FadeOverTime";
        s_bind_135.m_nFlags = 0;
        s_bind_135.m_pszFunction = "Hud_Script_FadeOverTime";
        s_bind_135.m_pAdapter = (void*)&ScriptAdapter_1409b3740;
        ScriptVM_RegisterFunction(vm, &s_bind_135, true);
    }
    {
        static ScriptFuncBinding s_bind_136;
        s_bind_136.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_136.m_ParamVec);
        s_bind_136.m_pParamTypes = nullptr;
        s_bind_136.m_pszScriptName = "Hud_ReturnToBasePosOverTime";
        s_bind_136.m_pszFunction = "Hud_ReturnToBasePosOverTime";
        s_bind_136.m_nParamCount = 0;
        s_bind_136.m_bIsStatic = 0;
        s_bind_136.m_pszReturnType = nullptr;
        s_bind_136.m_pszArgTypes = nullptr;
        s_bind_136.m_nFlags = 0;
        Script_DeduceFunc_1409b3880(&s_bind_136, (void*)&HudScript_140985470);
        s_bind_136.m_pAdapter = (void*)&ScriptAdapter_1409b9220;
        ScriptVM_RegisterFunction(vm, &s_bind_136, false);
    }
    {
        static ScriptFuncBinding s_bind_137;
        s_bind_137.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_137.m_ParamVec);
        s_bind_137.m_pParamTypes = nullptr;
        s_bind_137.m_pszScriptName = "Hud_ReturnToBaseScaleOverTime";
        s_bind_137.m_pszFunction = "Hud_ReturnToBaseScaleOverTime";
        s_bind_137.m_nParamCount = 0;
        s_bind_137.m_bIsStatic = 0;
        s_bind_137.m_pszReturnType = nullptr;
        s_bind_137.m_pszArgTypes = nullptr;
        s_bind_137.m_nFlags = 0;
        Script_DeduceFunc_1409b3880(&s_bind_137, (void*)&HudScript_140985ae0);
        s_bind_137.m_pAdapter = (void*)&ScriptAdapter_1409b9160;
        ScriptVM_RegisterFunction(vm, &s_bind_137, false);
    }
    {
        static ScriptFuncBinding s_bind_138;
        s_bind_138.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_138.m_ParamVec);
        s_bind_138.m_nParamCount = 1;
        s_bind_138.m_nReturnType = 0;
        s_bind_138.m_pszScriptName = "Hud_SetXOverTime";
        s_bind_138.m_pParamTypes = "..nni";
        s_bind_138.m_pszFunction = "Hud_Script_SetXOverTime";
        s_bind_138.m_bIsStatic = 0;
        s_bind_138.m_pszReturnType = "";
        s_bind_138.m_pszArgTypes = "x, duration, [interpolator]";
        s_bind_138.m_nFlags = 0;
        s_bind_138.m_pAdapter = (void*)&ScriptAdapter_1409b3950;
        ScriptVM_RegisterFunction(vm, &s_bind_138, true);
    }
    {
        static ScriptFuncBinding s_bind_139;
        s_bind_139.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_139.m_ParamVec);
        s_bind_139.m_pParamTypes = "..nni";
        s_bind_139.m_pszScriptName = "Hud_SetYOverTime";
        s_bind_139.m_nParamCount = 1;
        s_bind_139.m_nReturnType = 0;
        s_bind_139.m_pszFunction = "Hud_Script_SetYOverTime";
        s_bind_139.m_bIsStatic = 0;
        s_bind_139.m_pszReturnType = "";
        s_bind_139.m_pszArgTypes = "y, duration, [interpolator]";
        s_bind_139.m_nFlags = 0;
        s_bind_139.m_pAdapter = (void*)&ScriptAdapter_1409b3a90;
        ScriptVM_RegisterFunction(vm, &s_bind_139, true);
    }
    {
        static ScriptFuncBinding s_bind_140;
        s_bind_140.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_140.m_ParamVec);
        s_bind_140.m_pParamTypes = "..nni";
        s_bind_140.m_pszScriptName = "Hud_OffsetXOverTime";
        s_bind_140.m_nParamCount = 1;
        s_bind_140.m_nReturnType = 0;
        s_bind_140.m_pszFunction = "Hud_Script_OffsetXOverTime";
        s_bind_140.m_bIsStatic = 0;
        s_bind_140.m_pszReturnType = "";
        s_bind_140.m_pszArgTypes = "x, duration, [interpolator]";
        s_bind_140.m_nFlags = 0;
        s_bind_140.m_pAdapter = (void*)&ScriptAdapter_1409b3bd0;
        ScriptVM_RegisterFunction(vm, &s_bind_140, true);
    }
    {
        static ScriptFuncBinding s_bind_141;
        s_bind_141.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_141.m_ParamVec);
        s_bind_141.m_pParamTypes = "..nni";
        s_bind_141.m_pszScriptName = "Hud_OffsetYOverTime";
        s_bind_141.m_nParamCount = 1;
        s_bind_141.m_nReturnType = 0;
        s_bind_141.m_pszFunction = "Hud_Script_OffsetYOverTime";
        s_bind_141.m_bIsStatic = 0;
        s_bind_141.m_pszReturnType = "";
        s_bind_141.m_pszArgTypes = "y, duration, [interpolator]";
        s_bind_141.m_nFlags = 0;
        s_bind_141.m_pAdapter = (void*)&ScriptAdapter_1409b3d10;
        ScriptVM_RegisterFunction(vm, &s_bind_141, true);
    }
    {
        static ScriptFuncBinding s_bind_142;
        s_bind_142.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_142.m_ParamVec);
        s_bind_142.m_nParamCount = 1;
        s_bind_142.m_nReturnType = 0;
        s_bind_142.m_pParamTypes = "..ni";
        s_bind_142.m_bIsStatic = 0;
        s_bind_142.m_pszArgTypes = "duration, [interpolator]";
        s_bind_142.m_pszReturnType = "";
        s_bind_142.m_pszScriptName = "Hud_HideOverTime";
        s_bind_142.m_nFlags = 0;
        s_bind_142.m_pszFunction = "Hud_Script_HideOverTime";
        s_bind_142.m_pAdapter = (void*)&ScriptAdapter_1409b3e50;
        ScriptVM_RegisterFunction(vm, &s_bind_142, true);
    }
    {
        static ScriptFuncBinding s_bind_143;
        s_bind_143.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_143.m_ParamVec);
        s_bind_143.m_nParamCount = 1;
        s_bind_143.m_nReturnType = 0;
        s_bind_143.m_pParamTypes = "..iiiinni";
        s_bind_143.m_bIsStatic = 0;
        s_bind_143.m_pszArgTypes = "r, g, b, a, duration, delay, [interpolator]";
        s_bind_143.m_pszReturnType = "";
        s_bind_143.m_pszScriptName = "Hud_ColorOverTimeDelayed";
        s_bind_143.m_nFlags = 0;
        s_bind_143.m_pszFunction = "Hud_Script_ColorOverTimeDelayed";
        s_bind_143.m_pAdapter = (void*)&ScriptAdapter_1409b3f90;
        ScriptVM_RegisterFunction(vm, &s_bind_143, true);
    }
    {
        static ScriptFuncBinding s_bind_144;
        s_bind_144.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_144.m_ParamVec);
        s_bind_144.m_nParamCount = 1;
        s_bind_144.m_nReturnType = 0;
        s_bind_144.m_pParamTypes = "..inni";
        s_bind_144.m_bIsStatic = 0;
        s_bind_144.m_pszArgTypes = "a, duration, delay, [interpolator]";
        s_bind_144.m_pszReturnType = "";
        s_bind_144.m_pszScriptName = "Hud_FadeOverTimeDelayed";
        s_bind_144.m_nFlags = 0;
        s_bind_144.m_pszFunction = "Hud_Script_FadeOverTimeDelayed";
        s_bind_144.m_pAdapter = (void*)&ScriptAdapter_1409b40d0;
        ScriptVM_RegisterFunction(vm, &s_bind_144, true);
    }
    {
        static ScriptFuncBinding s_bind_145;
        s_bind_145.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_145.m_ParamVec);
        s_bind_145.m_pParamTypes = nullptr;
        s_bind_145.m_pszScriptName = "Hud_RunAnimationScript";
        s_bind_145.m_nParamCount = 0;
        s_bind_145.m_pszFunction = "Hud_Script_RunAnimationScript";
        s_bind_145.m_bIsStatic = 0;
        s_bind_145.m_pszReturnType = nullptr;
        s_bind_145.m_pszArgTypes = nullptr;
        s_bind_145.m_nFlags = 0;
        Script_DeduceFunc_1407a6c80(&s_bind_145, (void*)&HudScript_140986870);
        s_bind_145.m_pAdapter = (void*)&ScriptAdapter_1409b90e0;
        ScriptVM_RegisterFunction(vm, &s_bind_145, false);
    }
    {
        static ScriptFuncBinding s_bind_146;
        s_bind_146.m_pszDescription = "Set the text of a label element. Optional parameters for localized-string '%s1'-type format vars.";
        ScriptParamVec_Clear(s_bind_146.m_ParamVec);
        s_bind_146.m_nParamCount = 0;
        s_bind_146.m_nReturnType = 0;
        s_bind_146.m_pParamTypes = "..s";
        s_bind_146.m_bIsStatic = 1;
        s_bind_146.m_pszArgTypes = "index, string, [param1, param2, param3...]";
        s_bind_146.m_pszReturnType = "";
        s_bind_146.m_pszScriptName = "Hud_SetText";
        s_bind_146.m_nFlags = 0;
        s_bind_146.m_pszFunction = "Hud_Script_SetText";
        s_bind_146.m_pAdapter = (void*)&ScriptAdapter_1409b4210;
        ScriptVM_RegisterFunction(vm, &s_bind_146, true);
    }
    {
        static ScriptFuncBinding s_bind_147;
        s_bind_147.m_pszDescription = "Sets the drawtext rui of an element that renders text (only supports RichText element at the moment).";
        ScriptParamVec_Clear(s_bind_147.m_ParamVec);
        s_bind_147.m_pParamTypes = nullptr;
        s_bind_147.m_pszScriptName = "Hud_SetDrawTextRui";
        s_bind_147.m_pszFunction = "Hud_SetDrawTextRui";
        s_bind_147.m_nParamCount = 0;
        s_bind_147.m_bIsStatic = 0;
        s_bind_147.m_pszReturnType = nullptr;
        s_bind_147.m_pszArgTypes = nullptr;
        s_bind_147.m_nFlags = 0;
        Script_DeduceFunc_1407a6c80(&s_bind_147, (void*)&HudScript_140981190);
        s_bind_147.m_pAdapter = (void*)&ScriptAdapter_1409b9060;
        ScriptVM_RegisterFunction(vm, &s_bind_147, false);
    }
    {
        static ScriptFuncBinding s_bind_148;
        s_bind_148.m_pszDescription = "Set the image of an imagePanel element.";
        ScriptParamVec_Clear(s_bind_148.m_ParamVec);
        s_bind_148.m_pParamTypes = nullptr;
        s_bind_148.m_pszArgTypes = "var hudelem, asset";
        s_bind_148.m_nParamCount = 0;
        s_bind_148.m_pszScriptName = "Hud_SetImage";
        s_bind_148.m_pszFunction = "Hud_SetImage";
        s_bind_148.m_bIsStatic = 0;
        s_bind_148.m_pszReturnType = "void";
        s_bind_148.m_nFlags = 0;
        Script_DeduceFunc_1407a6c80(&s_bind_148, (void*)&HudScript_140981230);
        s_bind_148.m_pAdapter = (void*)&ScriptAdapter_1409b8fc0;
        ScriptVM_RegisterFunction(vm, &s_bind_148, false);
    }
    {
        static ScriptFuncBinding s_bind_149;
        s_bind_149.m_pszDescription = "Sets an image in the label on the left side, or right side if the second parameter is true.";
        ScriptParamVec_Clear(s_bind_149.m_ParamVec);
        s_bind_149.m_pParamTypes = nullptr;
        s_bind_149.m_pszArgTypes = "var hudelem, asset, bool rightSide";
        s_bind_149.m_nParamCount = 0;
        s_bind_149.m_pszScriptName = "Hud_SetLabelImage";
        s_bind_149.m_pszFunction = "Hud_SetLabelImage";
        s_bind_149.m_bIsStatic = 0;
        s_bind_149.m_pszReturnType = "void";
        s_bind_149.m_nFlags = 0;
        Script_DeduceFunc_1409b4350(&s_bind_149, (void*)&HudScript_140986940);
        s_bind_149.m_pAdapter = (void*)&ScriptAdapter_1409b8f10;
        ScriptVM_RegisterFunction(vm, &s_bind_149, false);
    }
    {
        static ScriptFuncBinding s_bind_150;
        s_bind_150.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_150.m_ParamVec);
        s_bind_150.m_pParamTypes = nullptr;
        s_bind_150.m_pszScriptName = "Hud_RunAnimationCommand";
        s_bind_150.m_pszFunction = "Hud_RunAnimationCommand";
        s_bind_150.m_nParamCount = 0;
        s_bind_150.m_bIsStatic = 0;
        s_bind_150.m_pszReturnType = nullptr;
        s_bind_150.m_pszArgTypes = nullptr;
        s_bind_150.m_nFlags = 0;
        Script_DeduceFunc_1409b4420(&s_bind_150, (void*)&HudScript_140986790);
        s_bind_150.m_pAdapter = (void*)&ScriptAdapter_1409b8df0;
        ScriptVM_RegisterFunction(vm, &s_bind_150, false);
    }
    {
        static ScriptFuncBinding s_bind_151;
        s_bind_151.m_pszDescription = "Gets the color of an element as an array with four elements (red, green, blue, alpha);.";
        ScriptParamVec_Clear(s_bind_151.m_ParamVec);
        s_bind_151.m_pParamTypes = nullptr;
        s_bind_151.m_pszScriptName = "Hud_GetColor";
        s_bind_151.m_pszFunction = "Hud_GetColor";
        s_bind_151.m_nParamCount = 0;
        s_bind_151.m_bIsStatic = 0;
        s_bind_151.m_pszReturnType = nullptr;
        s_bind_151.m_pszArgTypes = nullptr;
        s_bind_151.m_nFlags = 0;
        Script_DeduceFunc_1409b25c0(&s_bind_151, (void*)&HudScript_1409828c0);
        s_bind_151.m_pAdapter = (void*)&ScriptAdapter_1409b8cf0;
        ScriptVM_RegisterFunction(vm, &s_bind_151, false);
    }
    {
        static ScriptFuncBinding s_bind_152;
        s_bind_152.m_pszDescription = "Get the position of the given hud element, as an array with two elements.";
        ScriptParamVec_Clear(s_bind_152.m_ParamVec);
        s_bind_152.m_pParamTypes = nullptr;
        s_bind_152.m_pszScriptName = "Hud_GetPos";
        s_bind_152.m_pszFunction = "Hud_GetPos";
        s_bind_152.m_nParamCount = 0;
        s_bind_152.m_bIsStatic = 0;
        s_bind_152.m_pszReturnType = nullptr;
        s_bind_152.m_pszArgTypes = nullptr;
        s_bind_152.m_nFlags = 0;
        Script_DeduceFunc_1409b25c0(&s_bind_152, (void*)&HudScript_14097f330);
        s_bind_152.m_pAdapter = (void*)&ScriptAdapter_1409b8b30;
        ScriptVM_RegisterFunction(vm, &s_bind_152, false);
    }
    {
        static ScriptFuncBinding s_bind_153;
        s_bind_153.m_pszDescription = "Set the position of the given hud element.";
        ScriptParamVec_Clear(s_bind_153.m_ParamVec);
        s_bind_153.m_pParamTypes = nullptr;
        s_bind_153.m_pszScriptName = "Hud_SetPos";
        s_bind_153.m_pszFunction = "Hud_SetPos";
        s_bind_153.m_nParamCount = 0;
        s_bind_153.m_bIsStatic = 0;
        s_bind_153.m_pszReturnType = nullptr;
        s_bind_153.m_pszArgTypes = nullptr;
        s_bind_153.m_nFlags = 0;
        Script_DeduceFunc_1409b29c0(&s_bind_153, (void*)&HudScript_140981530);
        s_bind_153.m_pAdapter = (void*)&ScriptAdapter_1409b8a80;
        ScriptVM_RegisterFunction(vm, &s_bind_153, false);
    }
    {
        static ScriptFuncBinding s_bind_154;
        s_bind_154.m_pszDescription = "Set the Z position of the given hud element.";
        ScriptParamVec_Clear(s_bind_154.m_ParamVec);
        s_bind_154.m_pParamTypes = nullptr;
        s_bind_154.m_pszScriptName = "Hud_SetZ";
        s_bind_154.m_pszFunction = "Hud_SetZ";
        s_bind_154.m_nParamCount = 0;
        s_bind_154.m_bIsStatic = 0;
        s_bind_154.m_pszReturnType = nullptr;
        s_bind_154.m_pszArgTypes = nullptr;
        s_bind_154.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_154, (void*)&HudScript_140981b30);
        s_bind_154.m_pAdapter = (void*)&ScriptAdapter_1409b8a00;
        ScriptVM_RegisterFunction(vm, &s_bind_154, false);
    }
    {
        static ScriptFuncBinding s_bind_155;
        s_bind_155.m_pszDescription = "Get the size of the given hud element, as an array with two elements.";
        ScriptParamVec_Clear(s_bind_155.m_ParamVec);
        s_bind_155.m_pParamTypes = nullptr;
        s_bind_155.m_pszScriptName = "Hud_GetSize";
        s_bind_155.m_pszFunction = "Hud_GetSize";
        s_bind_155.m_nParamCount = 0;
        s_bind_155.m_bIsStatic = 0;
        s_bind_155.m_pszReturnType = nullptr;
        s_bind_155.m_pszArgTypes = nullptr;
        s_bind_155.m_nFlags = 0;
        Script_DeduceFunc_1409b25c0(&s_bind_155, (void*)&HudScript_14097f0d0);
        s_bind_155.m_pAdapter = (void*)&ScriptAdapter_1409b8840;
        ScriptVM_RegisterFunction(vm, &s_bind_155, false);
    }
    {
        static ScriptFuncBinding s_bind_156;
        s_bind_156.m_pszDescription = "Set the size of the given hud element.";
        ScriptParamVec_Clear(s_bind_156.m_ParamVec);
        s_bind_156.m_pParamTypes = nullptr;
        s_bind_156.m_pszScriptName = "Hud_SetSize";
        s_bind_156.m_pszFunction = "Hud_SetSize";
        s_bind_156.m_nParamCount = 0;
        s_bind_156.m_bIsStatic = 0;
        s_bind_156.m_pszReturnType = nullptr;
        s_bind_156.m_pszArgTypes = nullptr;
        s_bind_156.m_nFlags = 0;
        Script_DeduceFunc_1409b29c0(&s_bind_156, (void*)&HudScript_140982d50);
        s_bind_156.m_pAdapter = (void*)&ScriptAdapter_1409b8790;
        ScriptVM_RegisterFunction(vm, &s_bind_156, false);
    }
    {
        static ScriptFuncBinding s_bind_157;
        s_bind_157.m_pszDescription = "Set the width of the given hud element.";
        ScriptParamVec_Clear(s_bind_157.m_ParamVec);
        s_bind_157.m_pParamTypes = nullptr;
        s_bind_157.m_pszScriptName = "Hud_SetWidth";
        s_bind_157.m_pszFunction = "Hud_SetWidth";
        s_bind_157.m_nParamCount = 0;
        s_bind_157.m_bIsStatic = 0;
        s_bind_157.m_pszReturnType = nullptr;
        s_bind_157.m_pszArgTypes = nullptr;
        s_bind_157.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_157, (void*)&HudScript_140982e50);
        s_bind_157.m_pAdapter = (void*)&ScriptAdapter_1409b8710;
        ScriptVM_RegisterFunction(vm, &s_bind_157, false);
    }
    {
        static ScriptFuncBinding s_bind_158;
        s_bind_158.m_pszDescription = "Set the height of the given hud element.";
        ScriptParamVec_Clear(s_bind_158.m_ParamVec);
        s_bind_158.m_pParamTypes = nullptr;
        s_bind_158.m_pszScriptName = "Hud_SetHeight";
        s_bind_158.m_pszFunction = "Hud_SetHeight";
        s_bind_158.m_nParamCount = 0;
        s_bind_158.m_bIsStatic = 0;
        s_bind_158.m_pszReturnType = nullptr;
        s_bind_158.m_pszArgTypes = nullptr;
        s_bind_158.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_158, (void*)&HudScript_140982f00);
        s_bind_158.m_pAdapter = (void*)&ScriptAdapter_1409b8690;
        ScriptVM_RegisterFunction(vm, &s_bind_158, false);
    }
    {
        static ScriptFuncBinding s_bind_159;
        s_bind_159.m_pszDescription = "Get the rotation of the given hud element.";
        ScriptParamVec_Clear(s_bind_159.m_ParamVec);
        s_bind_159.m_pParamTypes = nullptr;
        s_bind_159.m_pszScriptName = "Hud_GetRotation";
        s_bind_159.m_pszFunction = "Hud_GetRotation";
        s_bind_159.m_nParamCount = 0;
        s_bind_159.m_bIsStatic = 0;
        s_bind_159.m_pszReturnType = nullptr;
        s_bind_159.m_pszArgTypes = nullptr;
        s_bind_159.m_nFlags = 0;
        Script_DeduceFunc_1408433e0(&s_bind_159, (void*)&HudScript_1409830a0);
        s_bind_159.m_pAdapter = (void*)&ScriptAdapter_1409b85b0;
        ScriptVM_RegisterFunction(vm, &s_bind_159, false);
    }
    {
        static ScriptFuncBinding s_bind_160;
        s_bind_160.m_pszDescription = "Set the rotation of the given hud element.";
        ScriptParamVec_Clear(s_bind_160.m_ParamVec);
        s_bind_160.m_pParamTypes = nullptr;
        s_bind_160.m_pszScriptName = "Hud_SetRotation";
        s_bind_160.m_pszFunction = "Hud_SetRotation";
        s_bind_160.m_nParamCount = 0;
        s_bind_160.m_bIsStatic = 0;
        s_bind_160.m_pszReturnType = nullptr;
        s_bind_160.m_pszArgTypes = nullptr;
        s_bind_160.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_160, (void*)&HudScript_140982fb0);
        s_bind_160.m_pAdapter = (void*)&ScriptAdapter_1409b8510;
        ScriptVM_RegisterFunction(vm, &s_bind_160, false);
    }
    {
        static ScriptFuncBinding s_bind_161;
        s_bind_161.m_pszDescription = "Sets a button as pressed";
        ScriptParamVec_Clear(s_bind_161.m_ParamVec);
        s_bind_161.m_pParamTypes = nullptr;
        s_bind_161.m_pszScriptName = "Hud_SetButtonPressed";
        s_bind_161.m_pszFunction = "Hud_SetButtonPressed";
        s_bind_161.m_nParamCount = 0;
        s_bind_161.m_bIsStatic = 0;
        s_bind_161.m_pszReturnType = nullptr;
        s_bind_161.m_pszArgTypes = nullptr;
        s_bind_161.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_161, (void*)&HudScript_1409831d0);
        s_bind_161.m_pAdapter = (void*)&ScriptAdapter_1409b84a0;
        ScriptVM_RegisterFunction(vm, &s_bind_161, false);
    }
    {
        static ScriptFuncBinding s_bind_162;
        s_bind_162.m_pszDescription = "Sets a button as not-pressed";
        ScriptParamVec_Clear(s_bind_162.m_ParamVec);
        s_bind_162.m_pParamTypes = nullptr;
        s_bind_162.m_pszScriptName = "Hud_SetButtonNotPressed";
        s_bind_162.m_pszFunction = "Hud_SetButtonNotPressed";
        s_bind_162.m_nParamCount = 0;
        s_bind_162.m_bIsStatic = 0;
        s_bind_162.m_pszReturnType = nullptr;
        s_bind_162.m_pszArgTypes = nullptr;
        s_bind_162.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_162, (void*)&HudScript_140983250);
        s_bind_162.m_pAdapter = (void*)&ScriptAdapter_1409b8430;
        ScriptVM_RegisterFunction(vm, &s_bind_162, false);
    }
    {
        static ScriptFuncBinding s_bind_163;
        s_bind_163.m_pszDescription = "Returns whether a ToggleButton is toggled";
        ScriptParamVec_Clear(s_bind_163.m_ParamVec);
        s_bind_163.m_pParamTypes = nullptr;
        s_bind_163.m_pszScriptName = "Hud_IsButtonToggled";
        s_bind_163.m_pszFunction = "Hud_IsButtonToggled";
        s_bind_163.m_nParamCount = 0;
        s_bind_163.m_bIsStatic = 0;
        s_bind_163.m_pszReturnType = nullptr;
        s_bind_163.m_pszArgTypes = nullptr;
        s_bind_163.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_163, (void*)&HudScript_140983150);
        s_bind_163.m_pAdapter = (void*)&ScriptAdapter_1409b83c0;
        ScriptVM_RegisterFunction(vm, &s_bind_163, false);
    }
    {
        static ScriptFuncBinding s_bind_164;
        s_bind_164.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_164.m_ParamVec);
        s_bind_164.m_pParamTypes = nullptr;
        s_bind_164.m_pszScriptName = "Hud_DialogList_AddListItem";
        s_bind_164.m_pszFunction = "Hud_DialogList_AddListItem";
        s_bind_164.m_nParamCount = 0;
        s_bind_164.m_bIsStatic = 0;
        s_bind_164.m_pszReturnType = nullptr;
        s_bind_164.m_pszArgTypes = nullptr;
        s_bind_164.m_nFlags = 0;
        Script_DeduceFunc_1407a7160(&s_bind_164, (void*)&HudScript_1409832d0);
        s_bind_164.m_pAdapter = (void*)&ScriptAdapter_1409b8340;
        ScriptVM_RegisterFunction(vm, &s_bind_164, false);
    }
    {
        static ScriptFuncBinding s_bind_165;
        s_bind_165.m_pszDescription = "Gets the size of the dialog list button";
        ScriptParamVec_Clear(s_bind_165.m_ParamVec);
        s_bind_165.m_pParamTypes = nullptr;
        s_bind_165.m_pszScriptName = "Hud_GetDialogListItemCount";
        s_bind_165.m_pszFunction = "Hud_GetDialogListItemCount";
        s_bind_165.m_nParamCount = 0;
        s_bind_165.m_bIsStatic = 0;
        s_bind_165.m_pszReturnType = nullptr;
        s_bind_165.m_pszArgTypes = nullptr;
        s_bind_165.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_165, (void*)&HudScript_140983380);
        s_bind_165.m_pAdapter = (void*)&ScriptAdapter_1409b8290;
        ScriptVM_RegisterFunction(vm, &s_bind_165, false);
    }
    {
        static ScriptFuncBinding s_bind_166;
        s_bind_166.m_pszDescription = "Gets the index of the selected entry of a dialog list button";
        ScriptParamVec_Clear(s_bind_166.m_ParamVec);
        s_bind_166.m_pParamTypes = nullptr;
        s_bind_166.m_pszScriptName = "Hud_GetDialogListSelectionIndex";
        s_bind_166.m_pszFunction = "Hud_GetDialogListSelectionIndex";
        s_bind_166.m_nParamCount = 0;
        s_bind_166.m_bIsStatic = 0;
        s_bind_166.m_pszReturnType = nullptr;
        s_bind_166.m_pszArgTypes = nullptr;
        s_bind_166.m_nFlags = 0;
        Script_DeduceFunc_1408434c0(&s_bind_166, (void*)&HudScript_140983400);
        s_bind_166.m_pAdapter = (void*)&ScriptAdapter_1409b81e0;
        ScriptVM_RegisterFunction(vm, &s_bind_166, false);
    }
    {
        static ScriptFuncBinding s_bind_167;
        s_bind_167.m_pszDescription = "Sets the selected entry of a dialog list button by its index";
        ScriptParamVec_Clear(s_bind_167.m_ParamVec);
        s_bind_167.m_pParamTypes = nullptr;
        s_bind_167.m_pszScriptName = "Hud_SetDialogListSelectionIndex";
        s_bind_167.m_pszFunction = "Hud_SetDialogListSelectionIndex";
        s_bind_167.m_nParamCount = 0;
        s_bind_167.m_bIsStatic = 0;
        s_bind_167.m_pszReturnType = nullptr;
        s_bind_167.m_pszArgTypes = nullptr;
        s_bind_167.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_167, (void*)&HudScript_140983480);
        s_bind_167.m_pAdapter = (void*)&ScriptAdapter_1409b8160;
        ScriptVM_RegisterFunction(vm, &s_bind_167, false);
    }
    {
        static ScriptFuncBinding s_bind_168;
        s_bind_168.m_pszDescription = "Gets the string value of the selected entry of a dialog list button";
        ScriptParamVec_Clear(s_bind_168.m_ParamVec);
        s_bind_168.m_pParamTypes = nullptr;
        s_bind_168.m_pszScriptName = "Hud_GetDialogListSelectionValue";
        s_bind_168.m_pszFunction = "Hud_GetDialogListSelectionValue";
        s_bind_168.m_nParamCount = 0;
        s_bind_168.m_bIsStatic = 0;
        s_bind_168.m_pszReturnType = nullptr;
        s_bind_168.m_pszArgTypes = nullptr;
        s_bind_168.m_nFlags = 0;
        Script_DeduceFunc_140843530(&s_bind_168, (void*)&HudScript_140983550);
        s_bind_168.m_pAdapter = (void*)&ScriptAdapter_1409b80e0;
        ScriptVM_RegisterFunction(vm, &s_bind_168, false);
    }
    {
        static ScriptFuncBinding s_bind_169;
        s_bind_169.m_pszDescription = "Sets the selected entry of a dialog list button by its string value";
        ScriptParamVec_Clear(s_bind_169.m_ParamVec);
        s_bind_169.m_pParamTypes = nullptr;
        s_bind_169.m_pszScriptName = "Hud_SetDialogListSelectionValue";
        s_bind_169.m_pszFunction = "Hud_SetDialogListSelectionValue";
        s_bind_169.m_nParamCount = 0;
        s_bind_169.m_bIsStatic = 0;
        s_bind_169.m_pszReturnType = nullptr;
        s_bind_169.m_pszArgTypes = nullptr;
        s_bind_169.m_nFlags = 0;
        Script_DeduceFunc_1407a6c80(&s_bind_169, (void*)&HudScript_1409835f0);
        s_bind_169.m_pAdapter = (void*)&ScriptAdapter_1409b8060;
        ScriptVM_RegisterFunction(vm, &s_bind_169, false);
    }
    {
        static ScriptFuncBinding s_bind_170;
        s_bind_170.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_170.m_ParamVec);
        s_bind_170.m_pParamTypes = nullptr;
        s_bind_170.m_pszScriptName = "Hud_GetDialogListValueIsNonDefault";
        s_bind_170.m_pszFunction = "Hud_GetDialogListValueIsNonDefault";
        s_bind_170.m_nParamCount = 0;
        s_bind_170.m_bIsStatic = 0;
        s_bind_170.m_pszReturnType = nullptr;
        s_bind_170.m_pszArgTypes = nullptr;
        s_bind_170.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_170, (void*)&HudScript_140983680);
        s_bind_170.m_pAdapter = (void*)&ScriptAdapter_1409b7ff0;
        ScriptVM_RegisterFunction(vm, &s_bind_170, false);
    }
    {
        static ScriptFuncBinding s_bind_171;
        s_bind_171.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_171.m_ParamVec);
        s_bind_171.m_pParamTypes = nullptr;
        s_bind_171.m_pszScriptName = "Hud_SliderControl_SetMin";
        s_bind_171.m_pszFunction = "Hud_SliderControl_SetMin";
        s_bind_171.m_nParamCount = 0;
        s_bind_171.m_bIsStatic = 0;
        s_bind_171.m_pszReturnType = nullptr;
        s_bind_171.m_pszArgTypes = nullptr;
        s_bind_171.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_171, (void*)&HudScript_140983700);
        s_bind_171.m_pAdapter = (void*)&ScriptAdapter_1409b7f60;
        ScriptVM_RegisterFunction(vm, &s_bind_171, false);
    }
    {
        static ScriptFuncBinding s_bind_172;
        s_bind_172.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_172.m_ParamVec);
        s_bind_172.m_pParamTypes = nullptr;
        s_bind_172.m_pszScriptName = "Hud_SliderControl_SetMax";
        s_bind_172.m_pszFunction = "Hud_SliderControl_SetMax";
        s_bind_172.m_nParamCount = 0;
        s_bind_172.m_bIsStatic = 0;
        s_bind_172.m_pszReturnType = nullptr;
        s_bind_172.m_pszArgTypes = nullptr;
        s_bind_172.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_172, (void*)&HudScript_1409837a0);
        s_bind_172.m_pAdapter = (void*)&ScriptAdapter_1409b7ed0;
        ScriptVM_RegisterFunction(vm, &s_bind_172, false);
    }
    {
        static ScriptFuncBinding s_bind_173;
        s_bind_173.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_173.m_ParamVec);
        s_bind_173.m_pParamTypes = nullptr;
        s_bind_173.m_pszScriptName = "Hud_SliderControl_SetStepSize";
        s_bind_173.m_pszFunction = "Hud_SliderControl_SetStepSize";
        s_bind_173.m_nParamCount = 0;
        s_bind_173.m_bIsStatic = 0;
        s_bind_173.m_pszReturnType = nullptr;
        s_bind_173.m_pszArgTypes = nullptr;
        s_bind_173.m_nFlags = 0;
        Script_DeduceFunc_1409b2520(&s_bind_173, (void*)&HudScript_140983840);
        s_bind_173.m_pAdapter = (void*)&ScriptAdapter_1409b7e40;
        ScriptVM_RegisterFunction(vm, &s_bind_173, false);
    }
    {
        static ScriptFuncBinding s_bind_174;
        s_bind_174.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_174.m_ParamVec);
        s_bind_174.m_pParamTypes = nullptr;
        s_bind_174.m_pszScriptName = "Hud_SliderControl_GetCurrentValue";
        s_bind_174.m_pszFunction = "Hud_SliderControl_GetCurrentValue";
        s_bind_174.m_nParamCount = 0;
        s_bind_174.m_bIsStatic = 0;
        s_bind_174.m_pszReturnType = nullptr;
        s_bind_174.m_pszArgTypes = nullptr;
        s_bind_174.m_nFlags = 0;
        Script_DeduceFunc_1408433e0(&s_bind_174, (void*)&HudScript_1409838d0);
        s_bind_174.m_pAdapter = (void*)&ScriptAdapter_1409b7d90;
        ScriptVM_RegisterFunction(vm, &s_bind_174, false);
    }
    {
        static ScriptFuncBinding s_bind_175;
        s_bind_175.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_175.m_ParamVec);
        s_bind_175.m_pParamTypes = nullptr;
        s_bind_175.m_pszScriptName = "Hud_SetPlaylistVarName";
        s_bind_175.m_pszFunction = "Hud_SetPlaylistVarName";
        s_bind_175.m_nParamCount = 0;
        s_bind_175.m_bIsStatic = 0;
        s_bind_175.m_pszReturnType = nullptr;
        s_bind_175.m_pszArgTypes = nullptr;
        s_bind_175.m_nFlags = 0;
        Script_DeduceFunc_1407a6c80(&s_bind_175, (void*)&HudScript_140983950);
        s_bind_175.m_pAdapter = (void*)&ScriptAdapter_1409b7d10;
        ScriptVM_RegisterFunction(vm, &s_bind_175, false);
    }
    {
        static ScriptFuncBinding s_bind_176;
        s_bind_176.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_176.m_ParamVec);
        s_bind_176.m_pParamTypes = nullptr;
        s_bind_176.m_pszScriptName = "Hud_SetGamemodeIdx";
        s_bind_176.m_pszFunction = "Hud_SetGamemodeIdx";
        s_bind_176.m_nParamCount = 0;
        s_bind_176.m_bIsStatic = 0;
        s_bind_176.m_pszReturnType = nullptr;
        s_bind_176.m_pszArgTypes = nullptr;
        s_bind_176.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_176, (void*)&HudScript_140983a00);
        s_bind_176.m_pAdapter = (void*)&ScriptAdapter_1409b7c90;
        ScriptVM_RegisterFunction(vm, &s_bind_176, false);
    }
    {
        static ScriptFuncBinding s_bind_177;
        s_bind_177.m_pszDescription = "Gets a child HUD element (for use with CNestedPanel);";
        ScriptParamVec_Clear(s_bind_177.m_ParamVec);
        s_bind_177.m_pParamTypes = nullptr;
        s_bind_177.m_pszScriptName = "Hud_HudElement";
        s_bind_177.m_pszFunction = "Hud_HudElement";
        s_bind_177.m_nParamCount = 0;
        s_bind_177.m_bIsStatic = 0;
        s_bind_177.m_pszReturnType = nullptr;
        s_bind_177.m_pszArgTypes = nullptr;
        s_bind_177.m_nFlags = 0;
        Script_DeduceFunc_1409b45a0(&s_bind_177, (void*)&HudScript_14098ddc0);
        s_bind_177.m_pAdapter = (void*)&ScriptAdapter_1409b7c10;
        ScriptVM_RegisterFunction(vm, &s_bind_177, false);
    }
    {
        static ScriptFuncBinding s_bind_178;
        s_bind_178.m_pszDescription = "Gets a child HUD element (for use with CNestedPanel);";
        ScriptParamVec_Clear(s_bind_178.m_ParamVec);
        s_bind_178.m_pParamTypes = nullptr;
        s_bind_178.m_pszScriptName = "Hud_GetChild";
        s_bind_178.m_nParamCount = 0;
        s_bind_178.m_bIsStatic = 0;
        s_bind_178.m_pszReturnType = nullptr;
        s_bind_178.m_pszArgTypes = nullptr;
        s_bind_178.m_pszFunction = "Hud_HudElement";
        s_bind_178.m_nFlags = 0;
        Script_DeduceFunc_1409b45a0(&s_bind_178, (void*)&HudScript_14098ddc0);
        s_bind_178.m_pAdapter = (void*)&ScriptAdapter_1409b7c10;
        ScriptVM_RegisterFunction(vm, &s_bind_178, false);
    }
    {
        static ScriptFuncBinding s_bind_179;
        s_bind_179.m_pszDescription = "Checks if a child HUD element for a given name exists";
        ScriptParamVec_Clear(s_bind_179.m_ParamVec);
        s_bind_179.m_pParamTypes = nullptr;
        s_bind_179.m_pszScriptName = "Hud_HasChild";
        s_bind_179.m_pszFunction = "Hud_HasChild";
        s_bind_179.m_nParamCount = 0;
        s_bind_179.m_bIsStatic = 0;
        s_bind_179.m_pszReturnType = nullptr;
        s_bind_179.m_pszArgTypes = nullptr;
        s_bind_179.m_nFlags = 0;
        Script_DeduceFunc_1409b4640(&s_bind_179, (void*)&HudScript_14098dea0);
        s_bind_179.m_pAdapter = (void*)&ScriptAdapter_1409b7b90;
        ScriptVM_RegisterFunction(vm, &s_bind_179, false);
    }
    {
        static ScriptFuncBinding s_bind_180;
        s_bind_180.m_pszDescription = "Gets the parent HUD element";
        ScriptParamVec_Clear(s_bind_180.m_ParamVec);
        s_bind_180.m_pParamTypes = nullptr;
        s_bind_180.m_pszScriptName = "Hud_GetParent";
        s_bind_180.m_nParamCount = 0;
        s_bind_180.m_pszFunction = "Hud_Script_GetParent";
        s_bind_180.m_bIsStatic = 0;
        s_bind_180.m_pszReturnType = nullptr;
        s_bind_180.m_pszArgTypes = nullptr;
        s_bind_180.m_nFlags = 0;
        Script_DeduceFunc_1407a7330(&s_bind_180, (void*)&HudScript_14098e080);
        s_bind_180.m_pAdapter = (void*)&ScriptAdapter_1409b7b20;
        ScriptVM_RegisterFunction(vm, &s_bind_180, false);
    }
    {
        static ScriptFuncBinding s_bind_181;
        s_bind_181.m_pszDescription = "Adds a closure to handle an event such as UIE_CLICK";
        ScriptParamVec_Clear(s_bind_181.m_ParamVec);
        s_bind_181.m_pParamTypes = nullptr;
        s_bind_181.m_pszScriptName = "Hud_AddEventHandler";
        s_bind_181.m_pszFunction = "Hud_AddEventHandler";
        s_bind_181.m_nParamCount = 0;
        s_bind_181.m_bIsStatic = 0;
        s_bind_181.m_pszReturnType = nullptr;
        s_bind_181.m_pszArgTypes = nullptr;
        s_bind_181.m_nFlags = 0;
        Script_DeduceFunc_1409b46e0(&s_bind_181, (void*)&HudScript_140986cc0);
        s_bind_181.m_pAdapter = (void*)&ScriptAdapter_1409b7a60;
        ScriptVM_RegisterFunction(vm, &s_bind_181, false);
    }
    {
        static ScriptFuncBinding s_bind_182;
        s_bind_182.m_pszDescription = "Removes a closure that was set to handle an event";
        ScriptParamVec_Clear(s_bind_182.m_ParamVec);
        s_bind_182.m_pParamTypes = nullptr;
        s_bind_182.m_pszScriptName = "Hud_RemoveEventHandler";
        s_bind_182.m_pszFunction = "Hud_RemoveEventHandler";
        s_bind_182.m_nParamCount = 0;
        s_bind_182.m_bIsStatic = 0;
        s_bind_182.m_pszReturnType = nullptr;
        s_bind_182.m_pszArgTypes = nullptr;
        s_bind_182.m_nFlags = 0;
        Script_DeduceFunc_1409b46e0(&s_bind_182, (void*)&HudScript_140986dd0);
        s_bind_182.m_pAdapter = (void*)&ScriptAdapter_1409b79a0;
        ScriptVM_RegisterFunction(vm, &s_bind_182, false);
    }
    {
        static ScriptFuncBinding s_bind_183;
        s_bind_183.m_pszDescription = "Sets the callback for commands this element listens for";
        ScriptParamVec_Clear(s_bind_183.m_ParamVec);
        s_bind_183.m_pParamTypes = nullptr;
        s_bind_183.m_pszScriptName = "Hud_SetCommandHandler";
        s_bind_183.m_pszFunction = "Hud_SetCommandHandler";
        s_bind_183.m_nParamCount = 0;
        s_bind_183.m_bIsStatic = 0;
        s_bind_183.m_pszReturnType = nullptr;
        s_bind_183.m_pszArgTypes = nullptr;
        s_bind_183.m_nFlags = 0;
        Script_DeduceFunc_1409b2920(&s_bind_183, (void*)&HudScript_140986b30);
        s_bind_183.m_pAdapter = (void*)&ScriptAdapter_1409b7910;
        ScriptVM_RegisterFunction(vm, &s_bind_183, false);
    }
    {
        static ScriptFuncBinding s_bind_184;
        s_bind_184.m_pszDescription = "Removes the callback for commands this element listens for";
        ScriptParamVec_Clear(s_bind_184.m_ParamVec);
        s_bind_184.m_pParamTypes = nullptr;
        s_bind_184.m_pszScriptName = "Hud_ClearCommandHandler";
        s_bind_184.m_pszFunction = "Hud_ClearCommandHandler";
        s_bind_184.m_nParamCount = 0;
        s_bind_184.m_bIsStatic = 0;
        s_bind_184.m_pszReturnType = nullptr;
        s_bind_184.m_pszArgTypes = nullptr;
        s_bind_184.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_184, (void*)&HudScript_140986c00);
        s_bind_184.m_pAdapter = (void*)&ScriptAdapter_1409b7890;
        ScriptVM_RegisterFunction(vm, &s_bind_184, false);
    }
    {
        static ScriptFuncBinding s_bind_185;
        s_bind_185.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_185.m_ParamVec);
        s_bind_185.m_pParamTypes = nullptr;
        s_bind_185.m_pszScriptName = "Hud_HandleEvent";
        s_bind_185.m_nParamCount = 0;
        s_bind_185.m_pszFunction = "Hud_Script_HandleEvent";
        s_bind_185.m_bIsStatic = 0;
        s_bind_185.m_pszReturnType = nullptr;
        s_bind_185.m_pszArgTypes = nullptr;
        s_bind_185.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_185, (void*)&HudScript_140987340);
        s_bind_185.m_pAdapter = (void*)&ScriptAdapter_1409b7810;
        ScriptVM_RegisterFunction(vm, &s_bind_185, false);
    }
    {
        static ScriptFuncBinding s_bind_186;
        s_bind_186.m_pszDescription = "Adds a closure to handle keypress events.";
        ScriptParamVec_Clear(s_bind_186.m_ParamVec);
        s_bind_186.m_pParamTypes = nullptr;
        s_bind_186.m_pszArgTypes = "var hudelem, bool functionref( var hudelem, int keyId, bool isDown ) handlerFunc";
        s_bind_186.m_nParamCount = 0;
        s_bind_186.m_pszScriptName = "Hud_AddKeyPressHandler";
        s_bind_186.m_pszFunction = "Hud_AddKeyPressHandler";
        s_bind_186.m_bIsStatic = 0;
        s_bind_186.m_pszReturnType = "void";
        s_bind_186.m_nFlags = 0;
        Script_DeduceFunc_1409b2920(&s_bind_186, (void*)&HudScript_140986f00);
        s_bind_186.m_pAdapter = (void*)&ScriptAdapter_1409b7760;
        ScriptVM_RegisterFunction(vm, &s_bind_186, false);
    }
    {
        static ScriptFuncBinding s_bind_187;
        s_bind_187.m_pszDescription = "Returns whether the element is enabled (can be interacted with);";
        ScriptParamVec_Clear(s_bind_187.m_ParamVec);
        s_bind_187.m_pParamTypes = nullptr;
        s_bind_187.m_pszScriptName = "Hud_IsEnabled";
        s_bind_187.m_pszFunction = "Hud_IsEnabled";
        s_bind_187.m_nParamCount = 0;
        s_bind_187.m_bIsStatic = 0;
        s_bind_187.m_pszReturnType = nullptr;
        s_bind_187.m_pszArgTypes = nullptr;
        s_bind_187.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_187, (void*)&HudScript_140987030);
        s_bind_187.m_pAdapter = (void*)&ScriptAdapter_1409b76c0;
        ScriptVM_RegisterFunction(vm, &s_bind_187, false);
    }
    {
        static ScriptFuncBinding s_bind_188;
        s_bind_188.m_pszDescription = "Sets whether the element is enabled (can be interacted with);";
        ScriptParamVec_Clear(s_bind_188.m_ParamVec);
        s_bind_188.m_pParamTypes = nullptr;
        s_bind_188.m_pszScriptName = "Hud_SetEnabled";
        s_bind_188.m_pszFunction = "Hud_SetEnabled";
        s_bind_188.m_nParamCount = 0;
        s_bind_188.m_bIsStatic = 0;
        s_bind_188.m_pszReturnType = nullptr;
        s_bind_188.m_pszArgTypes = nullptr;
        s_bind_188.m_nFlags = 0;
        Script_DeduceFunc_1407a6be0(&s_bind_188, (void*)&HudScript_140987090);
        s_bind_188.m_pAdapter = (void*)&ScriptAdapter_1409b7630;
        ScriptVM_RegisterFunction(vm, &s_bind_188, false);
    }
    {
        static ScriptFuncBinding s_bind_189;
        s_bind_189.m_pszDescription = "Returns whether the element has focus";
        ScriptParamVec_Clear(s_bind_189.m_ParamVec);
        s_bind_189.m_pParamTypes = nullptr;
        s_bind_189.m_pszScriptName = "Hud_IsFocused";
        s_bind_189.m_pszFunction = "Hud_IsFocused";
        s_bind_189.m_nParamCount = 0;
        s_bind_189.m_bIsStatic = 0;
        s_bind_189.m_pszReturnType = nullptr;
        s_bind_189.m_pszArgTypes = nullptr;
        s_bind_189.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_189, (void*)&HudScript_1409870f0);
        s_bind_189.m_pAdapter = (void*)&ScriptAdapter_1409b7590;
        ScriptVM_RegisterFunction(vm, &s_bind_189, false);
    }
    {
        static ScriptFuncBinding s_bind_190;
        s_bind_190.m_pszDescription = "Gives the element focus";
        ScriptParamVec_Clear(s_bind_190.m_ParamVec);
        s_bind_190.m_pParamTypes = nullptr;
        s_bind_190.m_pszScriptName = "Hud_SetFocused";
        s_bind_190.m_pszFunction = "Hud_SetFocused";
        s_bind_190.m_nParamCount = 0;
        s_bind_190.m_bIsStatic = 0;
        s_bind_190.m_pszReturnType = nullptr;
        s_bind_190.m_pszArgTypes = nullptr;
        s_bind_190.m_nFlags = 0;
        Script_DeduceFunc_14069b910(&s_bind_190, (void*)&HudScript_140987150);
        s_bind_190.m_pAdapter = (void*)&ScriptAdapter_1409b7520;
        ScriptVM_RegisterFunction(vm, &s_bind_190, false);
    }
    {
        static ScriptFuncBinding s_bind_191;
        s_bind_191.m_pszDescription = "Enable spherical warp distortion.";
        ScriptParamVec_Clear(s_bind_191.m_ParamVec);
        s_bind_191.m_pParamTypes = nullptr;
        s_bind_191.m_pszScriptName = "Hud_WarpEnable";
        s_bind_191.m_pszFunction = "Hud_WarpEnable";
        s_bind_191.m_nParamCount = 0;
        s_bind_191.m_bIsStatic = 0;
        s_bind_191.m_pszReturnType = nullptr;
        s_bind_191.m_pszArgTypes = nullptr;
        s_bind_191.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_191, (void*)&HudScript_1409871f0);
        s_bind_191.m_pAdapter = (void*)&ScriptAdapter_1409b74a0;
        ScriptVM_RegisterFunction(vm, &s_bind_191, false);
    }
    {
        static ScriptFuncBinding s_bind_192;
        s_bind_192.m_pszDescription = "Disable spherical warp distortion.";
        ScriptParamVec_Clear(s_bind_192.m_ParamVec);
        s_bind_192.m_pParamTypes = nullptr;
        s_bind_192.m_pszScriptName = "Hud_WarpDisable";
        s_bind_192.m_pszFunction = "Hud_WarpDisable";
        s_bind_192.m_nParamCount = 0;
        s_bind_192.m_bIsStatic = 0;
        s_bind_192.m_pszReturnType = nullptr;
        s_bind_192.m_pszArgTypes = nullptr;
        s_bind_192.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_192, (void*)&HudScript_140987240);
        s_bind_192.m_pAdapter = (void*)&ScriptAdapter_1409b7420;
        ScriptVM_RegisterFunction(vm, &s_bind_192, false);
    }
    {
        static ScriptFuncBinding s_bind_193;
        s_bind_193.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_193.m_ParamVec);
        s_bind_193.m_pParamTypes = nullptr;
        s_bind_193.m_pszScriptName = "Hud_GetUTF8Text";
        s_bind_193.m_nParamCount = 0;
        s_bind_193.m_pszFunction = "Hud_Script_GetUTF8Text";
        s_bind_193.m_bIsStatic = 0;
        s_bind_193.m_pszReturnType = nullptr;
        s_bind_193.m_pszArgTypes = nullptr;
        s_bind_193.m_nFlags = 0;
        Script_DeduceFunc_140843530(&s_bind_193, (void*)&HudScript_140987620);
        s_bind_193.m_pAdapter = (void*)&ScriptAdapter_1409b7380;
        ScriptVM_RegisterFunction(vm, &s_bind_193, false);
    }
    {
        static ScriptFuncBinding s_bind_194;
        s_bind_194.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_194.m_ParamVec);
        s_bind_194.m_pParamTypes = nullptr;
        s_bind_194.m_pszScriptName = "Hud_SetUTF8Text";
        s_bind_194.m_nParamCount = 0;
        s_bind_194.m_pszFunction = "Hud_Script_SetUTF8Text";
        s_bind_194.m_bIsStatic = 0;
        s_bind_194.m_pszReturnType = nullptr;
        s_bind_194.m_pszArgTypes = nullptr;
        s_bind_194.m_nFlags = 0;
        Script_DeduceFunc_1407a6c80(&s_bind_194, (void*)&HudScript_140987750);
        s_bind_194.m_pAdapter = (void*)&ScriptAdapter_1409b72e0;
        ScriptVM_RegisterFunction(vm, &s_bind_194, false);
    }
    {
        static ScriptFuncBinding s_bind_195;
        s_bind_195.m_pszDescription = "";
        ScriptParamVec_Clear(s_bind_195.m_ParamVec);
        s_bind_195.m_pParamTypes = nullptr;
        s_bind_195.m_pszScriptName = "Hud_SelectAll";
        s_bind_195.m_nParamCount = 0;
        s_bind_195.m_pszFunction = "Hud_Script_SelectAll";
        s_bind_195.m_bIsStatic = 0;
        s_bind_195.m_pszReturnType = nullptr;
        s_bind_195.m_pszArgTypes = nullptr;
        s_bind_195.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_195, (void*)&HudScript_140987900);
        s_bind_195.m_pAdapter = (void*)&ScriptAdapter_1409b7270;
        ScriptVM_RegisterFunction(vm, &s_bind_195, false);
    }
    {
        static ScriptFuncBinding s_bind_196;
        s_bind_196.m_pszDescription = "Move cursor to the Start of the text buffer and resets scroll position";
        ScriptParamVec_Clear(s_bind_196.m_ParamVec);
        s_bind_196.m_pParamTypes = nullptr;
        s_bind_196.m_pszScriptName = "Hud_GotoRichTextStart";
        s_bind_196.m_pszFunction = "Hud_GotoRichTextStart";
        s_bind_196.m_nParamCount = 0;
        s_bind_196.m_bIsStatic = 0;
        s_bind_196.m_pszReturnType = nullptr;
        s_bind_196.m_pszArgTypes = nullptr;
        s_bind_196.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_196, (void*)&HudScript_1409879d0);
        s_bind_196.m_pAdapter = (void*)&ScriptAdapter_1409b7200;
        ScriptVM_RegisterFunction(vm, &s_bind_196, false);
    }
    {
        static ScriptFuncBinding s_bind_197;
        s_bind_197.m_pszDescription = "Gets the RUI instance associated with a RuiPanel.";
        s_bind_197.m_b28 = 0;
        s_bind_197.m_nFlags = 0;
        s_bind_197.m_pszReturnType = "var";
        s_bind_197.m_pszArgTypes = "var hudElem";
        s_bind_197.m_pszScriptName = "Hud_GetRui";
        s_bind_197.m_pszFunction = "Hud_Script_GetRui";
        s_bind_197.m_pAdapter = (void*)&ScriptAdapter_1409b47b0;
        ScriptVM_RegisterFunction(vm, &s_bind_197, true);
    }
    {
        static ScriptFuncBinding s_bind_198;
        s_bind_198.m_pszDescription = "Populates a GridButtonListPanel with a given number of RuiButtons.";
        ScriptParamVec_Clear(s_bind_198.m_ParamVec);
        s_bind_198.m_pParamTypes = nullptr;
        s_bind_198.m_pszScriptName = "Hud_InitGridButtons";
        s_bind_198.m_pszFunction = "Hud_InitGridButtons";
        s_bind_198.m_nParamCount = 0;
        s_bind_198.m_bIsStatic = 0;
        s_bind_198.m_pszReturnType = "void";
        s_bind_198.m_pszArgTypes = "var hudelem, int";
        s_bind_198.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_198, (void*)&HudScript_140987bf0);
        s_bind_198.m_pAdapter = (void*)&ScriptAdapter_1409b7160;
        ScriptVM_RegisterFunction(vm, &s_bind_198, false);
    }
    {
        static ScriptFuncBinding s_bind_199;
        s_bind_199.m_pszDescription = "Populates a GridButtonListPanel with a specified number of RuiButtons, rows, and columns.";
        ScriptParamVec_Clear(s_bind_199.m_ParamVec);
        s_bind_199.m_pParamTypes = nullptr;
        s_bind_199.m_pszArgTypes = "var hudelem, int, int, int";
        s_bind_199.m_nParamCount = 0;
        s_bind_199.m_pszScriptName = "Hud_InitGridButtonsDetailed";
        s_bind_199.m_pszFunction = "Hud_InitGridButtonsDetailed";
        s_bind_199.m_bIsStatic = 0;
        s_bind_199.m_pszReturnType = "void";
        s_bind_199.m_nFlags = 0;
        Script_DeduceFunc_1409b47f0(&s_bind_199, (void*)&HudScript_140987c90);
        s_bind_199.m_pAdapter = (void*)&ScriptAdapter_1409b7090;
        ScriptVM_RegisterFunction(vm, &s_bind_199, false);
    }
    {
        static ScriptFuncBinding s_bind_200;
        s_bind_200.m_pszDescription = "Sets a GridButtonListPanel's scroll bar position";
        ScriptParamVec_Clear(s_bind_200.m_ParamVec);
        s_bind_200.m_pParamTypes = nullptr;
        s_bind_200.m_pszScriptName = "Hud_ScrollToItemIndex";
        s_bind_200.m_pszFunction = "Hud_ScrollToItemIndex";
        s_bind_200.m_nParamCount = 0;
        s_bind_200.m_bIsStatic = 0;
        s_bind_200.m_pszReturnType = "void";
        s_bind_200.m_pszArgTypes = "var hudelem, int";
        s_bind_200.m_nFlags = 0;
        Script_DeduceFunc_1408436b0(&s_bind_200, (void*)&HudScript_140987d80);
        s_bind_200.m_pAdapter = (void*)&ScriptAdapter_1409b7010;
        ScriptVM_RegisterFunction(vm, &s_bind_200, false);
    }
    {
        static ScriptFuncBinding s_bind_201;
        s_bind_201.m_pszDescription = "Sets a GridButtonListPanel's scroll bar position";
        ScriptParamVec_Clear(s_bind_201.m_ParamVec);
        s_bind_201.m_pParamTypes = nullptr;
        s_bind_201.m_pszArgTypes = "var hudelem, var button";
        s_bind_201.m_nParamCount = 0;
        s_bind_201.m_pszScriptName = "Hud_ScrollToItemButton";
        s_bind_201.m_pszFunction = "Hud_ScrollToItemButton";
        s_bind_201.m_bIsStatic = 0;
        s_bind_201.m_pszReturnType = "void";
        s_bind_201.m_nFlags = 0;
        Script_DeduceFunc_1409b2920(&s_bind_201, (void*)&HudScript_140987e10);
        s_bind_201.m_pAdapter = (void*)&ScriptAdapter_1409b6f80;
        ScriptVM_RegisterFunction(vm, &s_bind_201, false);
    }
    {
        static ScriptFuncBinding s_bind_202;
        s_bind_202.m_pszDescription = "Starts message mode on a chat box";
        ScriptParamVec_Clear(s_bind_202.m_ParamVec);
        s_bind_202.m_pParamTypes = nullptr;
        s_bind_202.m_pszScriptName = "Hud_StartMessageMode";
        s_bind_202.m_pszFunction = "Hud_StartMessageMode";
        s_bind_202.m_nParamCount = 0;
        s_bind_202.m_bIsStatic = 0;
        s_bind_202.m_pszReturnType = nullptr;
        s_bind_202.m_pszArgTypes = nullptr;
        s_bind_202.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_202, (void*)&HudScript_140987f70);
        s_bind_202.m_pAdapter = (void*)&ScriptAdapter_1409b6ef0;
        ScriptVM_RegisterFunction(vm, &s_bind_202, false);
    }
    {
        static ScriptFuncBinding s_bind_203;
        s_bind_203.m_pszDescription = "Stops message mode on a chat box";
        ScriptParamVec_Clear(s_bind_203.m_ParamVec);
        s_bind_203.m_pParamTypes = nullptr;
        s_bind_203.m_pszScriptName = "Hud_StopMessageMode";
        s_bind_203.m_pszFunction = "Hud_StopMessageMode";
        s_bind_203.m_nParamCount = 0;
        s_bind_203.m_bIsStatic = 0;
        s_bind_203.m_pszReturnType = nullptr;
        s_bind_203.m_pszArgTypes = nullptr;
        s_bind_203.m_nFlags = 0;
        Script_DeduceFunc_1407a6b70(&s_bind_203, (void*)&HudScript_140987fc0);
        s_bind_203.m_pAdapter = (void*)&ScriptAdapter_1409b6e70;
        ScriptVM_RegisterFunction(vm, &s_bind_203, false);
    }
}
