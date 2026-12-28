// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10RegShared
{

struct ParamVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;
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
    u8          m_pad68[0x08];     // +0x68
    ScriptFuncBinding();
    ~ScriptFuncBinding();
};

struct CSquirrelVM;

} // namespace W10RegShared

using namespace W10RegShared;

extern "C"
{
    extern CSquirrelVM* g_pScriptVM;
    void w10s_vec_clear(void* v);
    void w10s_reg_func_guts(CSquirrelVM* vm, ScriptFuncBinding* b, u32 r8, bool bServerOnly, bool bFlag);
    void w10s_reg_func(CSquirrelVM* vm, ScriptFuncBinding* b, bool bFlag);
    void w10s_call_140bb97f0(CSquirrelVM* vm);
    void w10s_call_140bb9b40(CSquirrelVM* vm);
    void w10s_call_140bba250(CSquirrelVM* vm);
    void w10s_call_140c38d80(CSquirrelVM* vm);
    void w10s_deduce_140317360(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1406981b0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140698220(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140698290(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140698300(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1406983a0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140698d50(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140698dc0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140698e30(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140698ea0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140698f10(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1406997e0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_14069b910(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_14069c2c0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1407a6b70(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1407a6be0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1407a6c80(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1408433e0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140843450(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1408434c0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140843530(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1408435a0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140843640(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1408436b0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1409b2520(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_1409b30c0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140bc3710(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140bc3860(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140bc3900(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140bc39a0(ScriptFuncBinding* b, void* fn);
    void w10s_deduce_140bc3a10(ScriptFuncBinding* b, void* fn);
    void w10s_fn_1401b3280();
    void w10s_fn_140bb2bd0();
    void w10s_fn_140bb2c30();
    void w10s_fn_140bb2c90();
    void w10s_fn_140bb2cf0();
    void w10s_fn_140bb2d30();
    void w10s_fn_140bb2d70();
    void w10s_fn_140bb2db0();
    void w10s_fn_140bb2df0();
    void w10s_fn_140bb2e60();
    void w10s_fn_140bb2ea0();
    void w10s_fn_140bb2ee0();
    void w10s_fn_140bb2f20();
    void w10s_fn_140bb2f60();
    void w10s_fn_140bb2fa0();
    void w10s_fn_140bb3030();
    void w10s_fn_140bb3070();
    void w10s_fn_140bb30b0();
    void w10s_fn_140bb3120();
    void w10s_fn_140bb31a0();
    void w10s_fn_140bb31e0();
    void w10s_fn_140bb3230();
    void w10s_fn_140bb32d0();
    void w10s_fn_140bb3360();
    void w10s_fn_140bb33a0();
    void w10s_fn_140bb33f0();
    void w10s_fn_140bb34b0();
    void w10s_fn_140bb3500();
    void w10s_fn_140bb3550();
    void w10s_fn_140bb35a0();
    void w10s_fn_140bb35f0();
    void w10s_fn_140bb3660();
    void w10s_fn_140bb3770();
    void w10s_fn_140bb37c0();
    void w10s_fn_140bb38e0();
    void w10s_fn_140bb3920();
    void w10s_fn_140bb3a90();
    void w10s_fn_140bb3ae0();
    void w10s_fn_140bb3b40();
    void w10s_fn_140bb51a0();
    void w10s_fn_140bb5200();
    void w10s_fn_140bb5270();
    void w10s_fn_140bb52e0();
    void w10s_fn_140bb5400();
    void w10s_fn_140bb5590();
    void w10s_fn_140bb5660();
    void w10s_fn_140bb5670();
    void w10s_fn_140bb5690();
    void w10s_fn_140bb56e0();
    void w10s_fn_140bb5720();
    void w10s_fn_140bb5760();
    void w10s_fn_140bb57a0();
    void w10s_fn_140bb57e0();
    void w10s_fn_140bb5af0();
    void w10s_fn_140bb5b50();
    void w10s_fn_140bb5bb0();
    void w10s_fn_140bb6030();
    void w10s_fn_140bb6580();
    void w10s_fn_140bb65b0();
    void w10s_fn_140bb6600();
    void w10s_fn_140bb6760();
    void w10s_fn_140bb6810();
    void w10s_fn_140bb68c0();
    void w10s_fn_140bb68f0();
    void w10s_fn_140bba520();
    void w10s_fn_140bba530();
    void w10s_ad_10_140bc6e10();
    void w10s_ad_11_140bc6d30();
    void w10s_ad_12_140bc6c50();
    void w10s_ad_13_140bc6b70();
    void w10s_ad_14_140bc6a90();
    void w10s_ad_15_140bc69f0();
    void w10s_ad_16_140844a90();
    void w10s_ad_17_140844a40();
    void w10s_ad_18_140bc6950();
    void w10s_ad_19_140bc68b0();
    void w10s_ad_1_140bc72b0();
    void w10s_ad_20_140bc6840();
    void w10s_ad_21_140bc67d0();
    void w10s_ad_22_140bc6780();
    void w10s_ad_23_140bc6740();
    void w10s_ad_24_140bc6700();
    void w10s_ad_25_140bc6500();
    void w10s_ad_26_140bc64a0();
    void w10s_ad_27_140bc63f0();
    void w10s_ad_28_140bc6340();
    void w10s_ad_29_140bc6280();
    void w10s_ad_2_140bc71f0();
    void w10s_ad_30_140bc6240();
    void w10s_ad_31_140bc61e0();
    void w10s_ad_32_140bc6180();
    void w10s_ad_33_140bc37b0();
    void w10s_ad_34_140bc6100();
    void w10s_ad_35_140bc6060();
    void w10s_ad_36_140bc5ff0();
    void w10s_ad_37_1407aec60();
    void w10s_ad_38_140bc5f60();
    void w10s_ad_39_140bc5ef0();
    void w10s_ad_3_140bc7170();
    void w10s_ad_40_140bc5e80();
    void w10s_ad_41_140bc5e10();
    void w10s_ad_42_140bc5d80();
    void w10s_ad_43_140bc5ca0();
    void w10s_ad_44_140bc5bc0();
    void w10s_ad_45_140bc5ae0();
    void w10s_ad_46_140bc59d0();
    void w10s_ad_47_140bc58f0();
    void w10s_ad_48_140bc5810();
    void w10s_ad_49_140bc5770();
    void w10s_ad_4_140bc70f0();
    void w10s_ad_50_140bc5690();
    void w10s_ad_51_140bc55b0();
    void w10s_ad_52_140bc54d0();
    void w10s_ad_53_140bc5420();
    void w10s_ad_54_140bc5340();
    void w10s_ad_55_140bc5260();
    void w10s_ad_56_140bc5150();
    void w10s_ad_57_140bc5040();
    void w10s_ad_58_140bc4fb0();
    void w10s_ad_59_140bc4ed0();
    void w10s_ad_5_140bc7090();
    void w10s_ad_60_140bc4e20();
    void w10s_ad_61_140bc4d50();
    void w10s_ad_62_140bc4ce0();
    void w10s_ad_63_140bc4c60();
    void w10s_ad_64_140bc4c60();
    void w10s_ad_65_140bc4c60();
    void w10s_ad_66_140bc4bd0();
    void w10s_ad_67_140bc4b40();
    void w10s_ad_68_140bc4aa0();
    void w10s_ad_69_140bc4a00();
    void w10s_ad_6_140bc7030();
    void w10s_ad_70_140bc4960();
    void w10s_ad_71_140bc48c0();
    void w10s_ad_72_140bc4840();
    void w10s_ad_73_140bc47b0();
    void w10s_ad_74_140bc4730();
    void w10s_ad_75_140bc46a0();
    void w10s_ad_76_140bc4610();
    void w10s_ad_77_140bc4580();
    void w10s_ad_78_140bc44e0();
    void w10s_ad_7_140bc6fa0();
    void w10s_ad_8_140bc6f10();
    void w10s_ad_9_140bc6e70();
}

// @decomp va=0x140bba540 symbol=RegisterSharedScriptFunctions status=cleaned name=RegisterSharedScriptFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterSharedScriptFunctions()
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_pszDescription = "Is this a reloaded save game?";
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszScriptName = "IsGameFromReload";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszFunction = "ScriptIsGameFromReload";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pAdapter = (void*)&w10s_ad_1_140bc72b0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_nReturnType = 6;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_pszDescription = "Gets the CPU level for the platform this server is running on";
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszScriptName = "GetCPULevel";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszFunction = "ScriptGetCPULevel";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pAdapter = (void*)&w10s_ad_2_140bc71f0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 5;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_1, 0, false, false);
    }
    w10s_call_140bb97f0(g_pScriptVM);
    w10s_call_140bb9b40(g_pScriptVM);
    w10s_call_140bba250(g_pScriptVM);
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszScriptName = "IsEnemyTeam";
        s_bind_2.m_pszDescription = "";
        s_bind_2.m_pszFunction = "Script_IsEnemyTeam";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = "bool";
        s_bind_2.m_pszArgTypes = "int teamNumber, int otherTeam";
        s_bind_2.m_nFlags = 0;
        w10s_deduce_1406983a0(&s_bind_2, (void*)&w10s_fn_140bba520);
        s_bind_2.m_pAdapter = (void*)&w10s_ad_3_140bc7170;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_pszDescription = "";
        s_bind_3.m_pszScriptName = "IsFriendlyTeam";
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszFunction = "Script_IsFriendlyTeam";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = "bool";
        s_bind_3.m_pszArgTypes = "int teamNumber, int otherTeam";
        s_bind_3.m_nFlags = 0;
        w10s_deduce_1406983a0(&s_bind_3, (void*)&w10s_fn_140bba530);
        s_bind_3.m_pAdapter = (void*)&w10s_ad_4_140bc70f0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_pszDescription = "";
        s_bind_4.m_pszScriptName = "SetTeamIsCivil";
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszFunction = "Script_SetTeamIsCivil";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_nParamCount = 0;
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = "void";
        s_bind_4.m_pszArgTypes = "int teamNum, bool isMarked";
        s_bind_4.m_nFlags = 0;
        w10s_deduce_140698300(&s_bind_4, (void*)&w10s_fn_140bb6760);
        s_bind_4.m_pAdapter = (void*)&w10s_ad_5_140bc7090;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszDescription = "";
        s_bind_5.m_pszScriptName = "SetTeamIsRabid";
        s_bind_5.m_ParamVec.m_Size = 0;
        s_bind_5.m_pszFunction = "Script_SetTeamIsRabid";
        s_bind_5.m_pParamTypes = nullptr;
        s_bind_5.m_nParamCount = 0;
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = "void";
        s_bind_5.m_pszArgTypes = "int teamNum, bool isMarked";
        s_bind_5.m_nFlags = 0;
        w10s_deduce_140698300(&s_bind_5, (void*)&w10s_fn_140bb6810);
        s_bind_5.m_pAdapter = (void*)&w10s_ad_6_140bc7030;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_pszDescription = "";
        s_bind_6.m_pszScriptName = "IsTeamCivil";
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszFunction = "Script_IsTeamCivil";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = "bool";
        s_bind_6.m_pszArgTypes = "int teamNum";
        s_bind_6.m_nFlags = 0;
        w10s_deduce_140698220(&s_bind_6, (void*)&w10s_fn_140bb68c0);
        s_bind_6.m_pAdapter = (void*)&w10s_ad_7_140bc6fa0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_pszDescription = "";
        s_bind_7.m_pszScriptName = "IsTeamRabid";
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszFunction = "Script_IsTeamRabid";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszReturnType = "bool";
        s_bind_7.m_pszArgTypes = "int teamNum";
        s_bind_7.m_nFlags = 0;
        w10s_deduce_140698220(&s_bind_7, (void*)&w10s_fn_140bb68f0);
        s_bind_7.m_pAdapter = (void*)&w10s_ad_8_140bc6f10;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszDescription = "Sets the current playlist";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_pszScriptName = "SetCurrentPlaylist";
        s_bind_8.m_pszFunction = "SetCurrentPlaylist";
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = nullptr;
        s_bind_8.m_pszArgTypes = nullptr;
        s_bind_8.m_nFlags = 0;
        w10s_deduce_140317360(&s_bind_8, (void*)&w10s_fn_140bb6030);
        s_bind_8.m_pAdapter = (void*)&w10s_ad_9_140bc6e70;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_8, 0, false, false);
    }
    w10s_call_140c38d80(g_pScriptVM);
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_pszDescription = "Get the base, game mode name";
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszScriptName = "GameRules_GetGameMode";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszFunction = "Script_GameRules_GetGameMode";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_pAdapter = (void*)&w10s_ad_10_140bc6e10;
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_pszReturnType = nullptr;
        s_bind_9.m_pszArgTypes = nullptr;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_nReturnType = 34;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszScriptName = "GameRules_GetTeamScore";
        s_bind_10.m_pszDescription = "Get a team's score, given a team index.";
        s_bind_10.m_pszFunction = "Script_GameRules_GetTeamScore";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_pszReturnType = nullptr;
        s_bind_10.m_pszArgTypes = nullptr;
        s_bind_10.m_nFlags = 0;
        w10s_deduce_140698d50(&s_bind_10, (void*)&w10s_fn_140bb56e0);
        s_bind_10.m_pAdapter = (void*)&w10s_ad_11_140bc6d30;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_10, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Get a team's second score, given a team index.";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "GameRules_GetTeamScore2";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszFunction = "Script_GameRules_GetTeamScore2";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        w10s_deduce_140698d50(&s_bind_11, (void*)&w10s_fn_140bb5720);
        s_bind_11.m_pAdapter = (void*)&w10s_ad_12_140bc6c50;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_pszDescription = "Get a team's score, given a team index.";
        s_bind_12.m_pszScriptName = "GameRules_GetTeamKills";
        s_bind_12.m_ParamVec.m_Size = 0;
        s_bind_12.m_pszFunction = "Script_GameRules_GetTeamKills";
        s_bind_12.m_pParamTypes = nullptr;
        s_bind_12.m_nParamCount = 0;
        s_bind_12.m_bIsStatic = 0;
        s_bind_12.m_pszReturnType = nullptr;
        s_bind_12.m_pszArgTypes = nullptr;
        s_bind_12.m_nFlags = 0;
        w10s_deduce_140698d50(&s_bind_12, (void*)&w10s_fn_140bb5760);
        s_bind_12.m_pAdapter = (void*)&w10s_ad_13_140bc6b70;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_pszDescription = "Get a team's score, given a team index.";
        s_bind_13.m_pszScriptName = "GameRules_GetTeamDeaths";
        s_bind_13.m_ParamVec.m_Size = 0;
        s_bind_13.m_pszFunction = "Script_GameRules_GetTeamDeaths";
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = nullptr;
        s_bind_13.m_pszArgTypes = nullptr;
        s_bind_13.m_nFlags = 0;
        w10s_deduce_140698d50(&s_bind_13, (void*)&w10s_fn_140bb57a0);
        s_bind_13.m_pAdapter = (void*)&w10s_ad_14_140bc6a90;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_ParamVec.m_Size = 0;
        s_bind_14.m_pszDescription = "Get a team's name, given a team index.";
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_pszScriptName = "GameRules_GetTeamName";
        s_bind_14.m_nParamCount = 0;
        s_bind_14.m_pszFunction = "Script_GameRules_GetTeamName";
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = nullptr;
        s_bind_14.m_pszArgTypes = nullptr;
        s_bind_14.m_nFlags = 0;
        w10s_deduce_140698dc0(&s_bind_14, (void*)&w10s_fn_140bb5690);
        s_bind_14.m_pAdapter = (void*)&w10s_ad_15_140bc69f0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_pszDescription = "Returns true if the time limit should be enabled";
        s_bind_15.m_ParamVec.m_Size = 0;
        s_bind_15.m_pszScriptName = "GameRules_TimeLimitEnabled";
        s_bind_15.m_pParamTypes = nullptr;
        s_bind_15.m_pszFunction = "Script_GameRules_TimeLimitEnabled";
        s_bind_15.m_nParamCount = 0;
        s_bind_15.m_pAdapter = (void*)&w10s_ad_16_140844a90;
        s_bind_15.m_bIsStatic = 0;
        s_bind_15.m_pszReturnType = nullptr;
        s_bind_15.m_pszArgTypes = nullptr;
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_nReturnType = 6;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_15, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_16;
        s_bind_16.m_pszDescription = "Returns true if the match can end";
        s_bind_16.m_ParamVec.m_Size = 0;
        s_bind_16.m_pszScriptName = "GameRules_AllowMatchEnd";
        s_bind_16.m_pParamTypes = nullptr;
        s_bind_16.m_pszFunction = "Script_GameRules_AllowMatchEnd";
        s_bind_16.m_nParamCount = 0;
        s_bind_16.m_pAdapter = (void*)&w10s_ad_17_140844a40;
        s_bind_16.m_bIsStatic = 0;
        s_bind_16.m_pszReturnType = nullptr;
        s_bind_16.m_pszArgTypes = nullptr;
        s_bind_16.m_nFlags = 0;
        s_bind_16.m_nReturnType = 6;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_16, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_17;
        s_bind_17.m_ParamVec.m_Size = 0;
        s_bind_17.m_pszDescription = "Get the max players allowed for a class.";
        s_bind_17.m_pParamTypes = nullptr;
        s_bind_17.m_pszScriptName = "GameRules_GetClassMax";
        s_bind_17.m_nParamCount = 0;
        s_bind_17.m_pszFunction = "Script_GameRules_GetClassMax";
        s_bind_17.m_bIsStatic = 0;
        s_bind_17.m_pszReturnType = nullptr;
        s_bind_17.m_pszArgTypes = nullptr;
        s_bind_17.m_nFlags = 0;
        w10s_deduce_1406981b0(&s_bind_17, (void*)&w10s_fn_140bb5590);
        s_bind_17.m_pAdapter = (void*)&w10s_ad_18_140bc6950;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_17, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_18;
        s_bind_18.m_ParamVec.m_Size = 0;
        s_bind_18.m_pszDescription = "Set the game mode";
        s_bind_18.m_pParamTypes = nullptr;
        s_bind_18.m_pszScriptName = "GameRules_SetGameMode";
        s_bind_18.m_nParamCount = 0;
        s_bind_18.m_pszFunction = "Script_GameRules_SetGameMode";
        s_bind_18.m_bIsStatic = 0;
        s_bind_18.m_pszReturnType = nullptr;
        s_bind_18.m_pszArgTypes = nullptr;
        s_bind_18.m_nFlags = 0;
        w10s_deduce_140698e30(&s_bind_18, (void*)&w10s_fn_140bb51a0);
        s_bind_18.m_pAdapter = (void*)&w10s_ad_19_140bc68b0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_18, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_19;
        s_bind_19.m_ParamVec.m_Size = 0;
        s_bind_19.m_pszDescription = "Set a team's score, given a team index and new score.";
        s_bind_19.m_pParamTypes = nullptr;
        s_bind_19.m_pszScriptName = "GameRules_SetTeamScore";
        s_bind_19.m_nParamCount = 0;
        s_bind_19.m_pszFunction = "Script_GameRules_SetTeamScore";
        s_bind_19.m_bIsStatic = 0;
        s_bind_19.m_pszReturnType = nullptr;
        s_bind_19.m_pszArgTypes = nullptr;
        s_bind_19.m_nFlags = 0;
        w10s_deduce_140698f10(&s_bind_19, (void*)&w10s_fn_140bb5200);
        s_bind_19.m_pAdapter = (void*)&w10s_ad_20_140bc6840;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_19, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_20;
        s_bind_20.m_ParamVec.m_Size = 0;
        s_bind_20.m_pszDescription = "Set a team's second score, given a team index and new score.";
        s_bind_20.m_pParamTypes = nullptr;
        s_bind_20.m_pszScriptName = "GameRules_SetTeamScore2";
        s_bind_20.m_nParamCount = 0;
        s_bind_20.m_pszFunction = "Script_GameRules_SetTeamScore2";
        s_bind_20.m_bIsStatic = 0;
        s_bind_20.m_pszReturnType = nullptr;
        s_bind_20.m_pszArgTypes = nullptr;
        s_bind_20.m_nFlags = 0;
        w10s_deduce_140698f10(&s_bind_20, (void*)&w10s_fn_140bb5270);
        s_bind_20.m_pAdapter = (void*)&w10s_ad_21_140bc67d0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_20, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_21;
        s_bind_21.m_pszDescription = "Begin the match.";
        s_bind_21.m_ParamVec.m_Size = 0;
        s_bind_21.m_pszScriptName = "GameRules_BeginMatch";
        s_bind_21.m_pParamTypes = nullptr;
        s_bind_21.m_pszFunction = "Script_GameRules_BeginMatch";
        s_bind_21.m_nParamCount = 0;
        s_bind_21.m_nReturnType = 0;
        s_bind_21.m_pAdapter = (void*)&w10s_ad_22_140bc6780;
        s_bind_21.m_bIsStatic = 0;
        s_bind_21.m_pszReturnType = nullptr;
        s_bind_21.m_pszArgTypes = nullptr;
        s_bind_21.m_nFlags = 0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_21, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_22;
        s_bind_22.m_pszDescription = "End the match.";
        s_bind_22.m_ParamVec.m_Size = 0;
        s_bind_22.m_pszScriptName = "GameRules_EndMatch";
        s_bind_22.m_pParamTypes = nullptr;
        s_bind_22.m_pszFunction = "Script_GameRules_EndMatch";
        s_bind_22.m_nParamCount = 0;
        s_bind_22.m_nReturnType = 0;
        s_bind_22.m_pAdapter = (void*)&w10s_ad_23_140bc6740;
        s_bind_22.m_bIsStatic = 0;
        s_bind_22.m_pszReturnType = nullptr;
        s_bind_22.m_pszArgTypes = nullptr;
        s_bind_22.m_nFlags = 0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_22, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_23;
        s_bind_23.m_pszDescription = "Note that the game has started (end of prematch).";
        s_bind_23.m_ParamVec.m_Size = 0;
        s_bind_23.m_pszScriptName = "GameRules_MarkGameStatePrematchEnding";
        s_bind_23.m_pParamTypes = nullptr;
        s_bind_23.m_pszFunction = "Script_GameRules_MarkGameStatePrematchEnding";
        s_bind_23.m_nParamCount = 0;
        s_bind_23.m_nReturnType = 0;
        s_bind_23.m_pAdapter = (void*)&w10s_ad_24_140bc6700;
        s_bind_23.m_bIsStatic = 0;
        s_bind_23.m_pszReturnType = nullptr;
        s_bind_23.m_pszArgTypes = nullptr;
        s_bind_23.m_nFlags = 0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_23, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_24;
        s_bind_24.m_ParamVec.m_Size = 0;
        s_bind_24.m_pszDescription = "Note that a winner has been declared (start of epilogue, etc).";
        s_bind_24.m_pParamTypes = nullptr;
        s_bind_24.m_pszScriptName = "GameRules_MarkGameStateWinnerDetermined";
        s_bind_24.m_nParamCount = 0;
        s_bind_24.m_pszFunction = "Script_GameRules_MarkGameStateWinnerDetermined";
        s_bind_24.m_bIsStatic = 0;
        s_bind_24.m_pszReturnType = nullptr;
        s_bind_24.m_pszArgTypes = nullptr;
        s_bind_24.m_nFlags = 0;
        w10s_deduce_140698290(&s_bind_24, (void*)&w10s_fn_140bb5400);
        s_bind_24.m_pAdapter = (void*)&w10s_ad_25_140bc6500;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_24, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_25;
        s_bind_25.m_ParamVec.m_Size = 0;
        s_bind_25.m_pszDescription = "Change to a new map";
        s_bind_25.m_pParamTypes = nullptr;
        s_bind_25.m_pszScriptName = "GameRules_ChangeMap";
        s_bind_25.m_nParamCount = 0;
        s_bind_25.m_pszFunction = "Script_GameRules_ChangeMap";
        s_bind_25.m_bIsStatic = 0;
        s_bind_25.m_pszReturnType = nullptr;
        s_bind_25.m_pszArgTypes = nullptr;
        s_bind_25.m_nFlags = 0;
        w10s_deduce_14069c2c0(&s_bind_25, (void*)&w10s_fn_140bb57e0);
        s_bind_25.m_pAdapter = (void*)&w10s_ad_26_140bc64a0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_25, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_26;
        s_bind_26.m_ParamVec.m_Size = 0;
        s_bind_26.m_pszDescription = "Returns the most recent maps loaded";
        s_bind_26.m_pParamTypes = nullptr;
        s_bind_26.m_pszScriptName = "GameRules_GetRecentMap";
        s_bind_26.m_nParamCount = 0;
        s_bind_26.m_pszFunction = "Script_GameRules_GetRecentMap";
        s_bind_26.m_bIsStatic = 0;
        s_bind_26.m_pszReturnType = nullptr;
        s_bind_26.m_pszArgTypes = nullptr;
        s_bind_26.m_nFlags = 0;
        w10s_deduce_140698dc0(&s_bind_26, (void*)&w10s_fn_140bb5af0);
        s_bind_26.m_pAdapter = (void*)&w10s_ad_27_140bc63f0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_26, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_27;
        s_bind_27.m_ParamVec.m_Size = 0;
        s_bind_27.m_pszDescription = "Returns the most recent game modes loaded";
        s_bind_27.m_pParamTypes = nullptr;
        s_bind_27.m_pszScriptName = "GameRules_GetRecentGameMode";
        s_bind_27.m_nParamCount = 0;
        s_bind_27.m_pszFunction = "Script_GameRules_GetRecentGameMode";
        s_bind_27.m_bIsStatic = 0;
        s_bind_27.m_pszReturnType = nullptr;
        s_bind_27.m_pszArgTypes = nullptr;
        s_bind_27.m_nFlags = 0;
        w10s_deduce_140698dc0(&s_bind_27, (void*)&w10s_fn_140bb5b50);
        s_bind_27.m_pAdapter = (void*)&w10s_ad_28_140bc6340;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_27, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_28;
        s_bind_28.m_ParamVec.m_Size = 0;
        s_bind_28.m_pszDescription = "Returns the most recent team scores";
        s_bind_28.m_pParamTypes = nullptr;
        s_bind_28.m_pszScriptName = "GameRules_GetRecentTeamScore";
        s_bind_28.m_nParamCount = 0;
        s_bind_28.m_pszFunction = "Script_GameRules_GetRecentTeamScore";
        s_bind_28.m_bIsStatic = 0;
        s_bind_28.m_pszReturnType = nullptr;
        s_bind_28.m_pszArgTypes = nullptr;
        s_bind_28.m_nFlags = 0;
        w10s_deduce_140bc3710(&s_bind_28, (void*)&w10s_fn_140bb5bb0);
        s_bind_28.m_pAdapter = (void*)&w10s_ad_29_140bc6280;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_28, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_29;
        s_bind_29.m_ParamVec.m_Size = 0;
        s_bind_29.m_pszDescription = "Set whether you want everyone to hear everyone else";
        s_bind_29.m_pParamTypes = nullptr;
        s_bind_29.m_pszScriptName = "GameRules_EnableGlobalChat";
        s_bind_29.m_nParamCount = 0;
        s_bind_29.m_pszFunction = "Script_GameRules_EnableGlobalChat";
        s_bind_29.m_bIsStatic = 0;
        s_bind_29.m_pszReturnType = nullptr;
        s_bind_29.m_pszArgTypes = nullptr;
        s_bind_29.m_nFlags = 0;
        w10s_deduce_140698ea0(&s_bind_29, (void*)&w10s_fn_140bb5660);
        s_bind_29.m_pAdapter = (void*)&w10s_ad_30_140bc6240;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_29, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_30;
        s_bind_30.m_pszDescription = "Gets the unique ID for this match";
        s_bind_30.m_ParamVec.m_Size = 0;
        s_bind_30.m_pszScriptName = "GameRules_GetUniqueMatchID";
        s_bind_30.m_pParamTypes = nullptr;
        s_bind_30.m_pszFunction = "Script_GameRules_GetUniqueMatchID";
        s_bind_30.m_nParamCount = 0;
        s_bind_30.m_pAdapter = (void*)&w10s_ad_31_140bc61e0;
        s_bind_30.m_bIsStatic = 0;
        s_bind_30.m_pszReturnType = nullptr;
        s_bind_30.m_pszArgTypes = nullptr;
        s_bind_30.m_nFlags = 0;
        s_bind_30.m_nReturnType = 34;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_30, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_31;
        s_bind_31.m_ParamVec.m_Size = 0;
        s_bind_31.m_pszDescription = "Set if dead players can only text chat with other dead players";
        s_bind_31.m_pParamTypes = nullptr;
        s_bind_31.m_pszScriptName = "GameRules_SetDeadPlayersCanOnlySpeakToDeadPlayersInHudChat";
        s_bind_31.m_nParamCount = 0;
        s_bind_31.m_pszFunction = "Script_GameRules_SetDeadPlayersCanOnlySpeakToDeadPlayersInHudChat";
        s_bind_31.m_bIsStatic = 0;
        s_bind_31.m_pszReturnType = nullptr;
        s_bind_31.m_pszArgTypes = nullptr;
        s_bind_31.m_nFlags = 0;
        w10s_deduce_140698ea0(&s_bind_31, (void*)&w10s_fn_140bb5670);
        s_bind_31.m_pAdapter = (void*)&w10s_ad_32_140bc6180;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_31, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_32;
        s_bind_32.m_pszDescription = "Sends a group of players off to the party screen, possibly by allocating a server first";
        s_bind_32.m_ParamVec.m_Size = 0;
        s_bind_32.m_pParamTypes = "..";
        s_bind_32.m_nParamCount = 0;
        s_bind_32.m_nReturnType = 0;
        s_bind_32.m_pszScriptName = "SendPlayersToPartyScreen";
        s_bind_32.m_pszFunction = "SendPlayersToPartyScreen";
        s_bind_32.m_pAdapter = (void*)&w10s_ad_33_140bc37b0;
        s_bind_32.m_bIsStatic = 0;
        s_bind_32.m_pszReturnType = "void";
        s_bind_32.m_pszArgTypes = "";
        s_bind_32.m_nFlags = 0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_32, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_33;
        s_bind_33.m_pszDescription = "";
        s_bind_33.m_pszScriptName = "BeginPrivateMatchSearchForPlayer";
        s_bind_33.m_pszFunction = "BeginPrivateMatchSearchForPlayer";
        s_bind_33.m_ParamVec.m_Size = 0;
        s_bind_33.m_pParamTypes = nullptr;
        s_bind_33.m_nParamCount = 0;
        s_bind_33.m_bIsStatic = 0;
        s_bind_33.m_pszReturnType = nullptr;
        s_bind_33.m_pszArgTypes = nullptr;
        s_bind_33.m_nFlags = 0;
        w10s_deduce_1406997e0(&s_bind_33, (void*)&w10s_fn_140bb6580);
        s_bind_33.m_pAdapter = (void*)&w10s_ad_34_140bc6100;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_33, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_34;
        s_bind_34.m_ParamVec.m_Size = 0;
        s_bind_34.m_pszDescription = "Find a match for this player";
        s_bind_34.m_pParamTypes = nullptr;
        s_bind_34.m_pszScriptName = "MatchmakePlayer";
        s_bind_34.m_pszFunction = "MatchmakePlayer";
        s_bind_34.m_nParamCount = 0;
        s_bind_34.m_bIsStatic = 0;
        s_bind_34.m_pszReturnType = nullptr;
        s_bind_34.m_pszArgTypes = nullptr;
        s_bind_34.m_nFlags = 0;
        w10s_deduce_1406997e0(&s_bind_34, (void*)&w10s_fn_140bb65b0);
        s_bind_34.m_pAdapter = (void*)&w10s_ad_35_140bc6060;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_34, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_35;
        s_bind_35.m_pszDescription = "";
        s_bind_35.m_pszScriptName = "AbortMatchSearchesForPlayer";
        s_bind_35.m_pszFunction = "AbortMatchSearchesForPlayer";
        s_bind_35.m_ParamVec.m_Size = 0;
        s_bind_35.m_pParamTypes = nullptr;
        s_bind_35.m_nParamCount = 0;
        s_bind_35.m_bIsStatic = 0;
        s_bind_35.m_pszReturnType = nullptr;
        s_bind_35.m_pszArgTypes = nullptr;
        s_bind_35.m_nFlags = 0;
        w10s_deduce_140bc3860(&s_bind_35, (void*)&w10s_fn_140bb6600);
        s_bind_35.m_pAdapter = (void*)&w10s_ad_36_140bc5ff0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_35, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_36;
        s_bind_36.m_ParamVec.m_Size = 0;
        s_bind_36.m_pszDescription = "Set max activity mode on the server (0,1,2)";
        s_bind_36.m_pParamTypes = nullptr;
        s_bind_36.m_pszScriptName = "SetMaxActivityMode";
        s_bind_36.m_pszFunction = "SetMaxActivityMode";
        s_bind_36.m_nParamCount = 0;
        s_bind_36.m_bIsStatic = 0;
        s_bind_36.m_pszReturnType = nullptr;
        s_bind_36.m_pszArgTypes = nullptr;
        s_bind_36.m_nFlags = 0;
        w10s_deduce_140698290(&s_bind_36, (void*)&w10s_fn_1401b3280);
        s_bind_36.m_pAdapter = (void*)&w10s_ad_37_1407aec60;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_36, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_37;
        s_bind_37.m_ParamVec.m_Size = 0;
        s_bind_37.m_pszDescription = "Call when a player is revived. ( CBaseEntity* playerRevived, CBaseEntity* reviver )";
        s_bind_37.m_pParamTypes = nullptr;
        s_bind_37.m_pszScriptName = "GameRules_OnPlayerGotRevived";
        s_bind_37.m_nParamCount = 0;
        s_bind_37.m_pszFunction = "Script_GameRules_OnPlayerGotRevived";
        s_bind_37.m_bIsStatic = 0;
        s_bind_37.m_pszReturnType = nullptr;
        s_bind_37.m_pszArgTypes = nullptr;
        s_bind_37.m_nFlags = 0;
        w10s_deduce_140bc3900(&s_bind_37, (void*)&w10s_fn_140bb52e0);
        s_bind_37.m_pAdapter = (void*)&w10s_ad_38_140bc5f60;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_37, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_38;
        s_bind_38.m_ParamVec.m_Size = 0;
        s_bind_38.m_pszDescription = "Return the attacker that inflicted this damage";
        s_bind_38.m_pParamTypes = nullptr;
        s_bind_38.m_pszScriptName = "DamageInfo_GetAttacker";
        s_bind_38.m_nParamCount = 0;
        s_bind_38.m_pszFunction = "Script_DamageInfo_GetAttacker";
        s_bind_38.m_bIsStatic = 0;
        s_bind_38.m_pszReturnType = nullptr;
        s_bind_38.m_pszArgTypes = nullptr;
        s_bind_38.m_nFlags = 0;
        w10s_deduce_140bc39a0(&s_bind_38, (void*)&w10s_fn_140bb2bd0);
        s_bind_38.m_pAdapter = (void*)&w10s_ad_39_140bc5ef0;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_38, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_39;
        s_bind_39.m_ParamVec.m_Size = 0;
        s_bind_39.m_pszDescription = "Return the entity that inflicted this damage (projectile, etc...)";
        s_bind_39.m_pParamTypes = nullptr;
        s_bind_39.m_pszScriptName = "DamageInfo_GetInflictor";
        s_bind_39.m_nParamCount = 0;
        s_bind_39.m_pszFunction = "Script_DamageInfo_GetInflictor";
        s_bind_39.m_bIsStatic = 0;
        s_bind_39.m_pszReturnType = nullptr;
        s_bind_39.m_pszArgTypes = nullptr;
        s_bind_39.m_nFlags = 0;
        w10s_deduce_140bc39a0(&s_bind_39, (void*)&w10s_fn_140bb2c30);
        s_bind_39.m_pAdapter = (void*)&w10s_ad_40_140bc5e80;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_39, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_40;
        s_bind_40.m_ParamVec.m_Size = 0;
        s_bind_40.m_pszDescription = "Return the weapon that the attacker was using";
        s_bind_40.m_pParamTypes = nullptr;
        s_bind_40.m_pszScriptName = "DamageInfo_GetWeapon";
        s_bind_40.m_nParamCount = 0;
        s_bind_40.m_pszFunction = "Script_DamageInfo_GetWeapon";
        s_bind_40.m_bIsStatic = 0;
        s_bind_40.m_pszReturnType = nullptr;
        s_bind_40.m_pszArgTypes = nullptr;
        s_bind_40.m_nFlags = 0;
        w10s_deduce_140bc39a0(&s_bind_40, (void*)&w10s_fn_140bb2c90);
        s_bind_40.m_pAdapter = (void*)&w10s_ad_41_140bc5e10;
        w10s_reg_func_guts(g_pScriptVM, &s_bind_40, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_41;
        s_bind_41.m_ParamVec.m_Size = 0;
        s_bind_41.m_pszDescription = "Return whether this damage should force a kill";
        s_bind_41.m_pParamTypes = nullptr;
        s_bind_41.m_pszScriptName = "DamageInfo_GetForceKill";
        s_bind_41.m_nParamCount = 0;
        s_bind_41.m_pszFunction = "Script_DamageInfo_GetForceKill";
        s_bind_41.m_bIsStatic = 0;
        s_bind_41.m_pszReturnType = nullptr;
        s_bind_41.m_pszArgTypes = nullptr;
        s_bind_41.m_nFlags = 0;
        w10s_deduce_14069b910(&s_bind_41, (void*)&w10s_fn_140bb2cf0);
        s_bind_41.m_pAdapter = (void*)&w10s_ad_42_140bc5d80;
        w10s_reg_func(g_pScriptVM, &s_bind_41, false);
    }
    {
        static ScriptFuncBinding s_bind_42;
        s_bind_42.m_pszDescription = "Return the amount of damage";
        w10s_vec_clear(&s_bind_42.m_ParamVec);
        s_bind_42.m_pParamTypes = nullptr;
        s_bind_42.m_pszScriptName = "DamageInfo_GetDamage";
        s_bind_42.m_nParamCount = 0;
        s_bind_42.m_pszFunction = "Script_DamageInfo_GetDamage";
        s_bind_42.m_bIsStatic = 0;
        s_bind_42.m_pszReturnType = nullptr;
        s_bind_42.m_pszArgTypes = nullptr;
        s_bind_42.m_nFlags = 0;
        w10s_deduce_1408433e0(&s_bind_42, (void*)&w10s_fn_140bb2d30);
        s_bind_42.m_pAdapter = (void*)&w10s_ad_43_140bc5ca0;
        w10s_reg_func(g_pScriptVM, &s_bind_42, false);
    }
    {
        static ScriptFuncBinding s_bind_43;
        s_bind_43.m_pszDescription = "Gets the scale that critical hit damage should be multiplied by.";
        w10s_vec_clear(&s_bind_43.m_ParamVec);
        s_bind_43.m_pParamTypes = nullptr;
        s_bind_43.m_pszScriptName = "DamageInfo_GetDamageCriticalHitScale";
        s_bind_43.m_nParamCount = 0;
        s_bind_43.m_pszFunction = "Script_DamageInfo_GetDamageCriticalHitScale";
        s_bind_43.m_bIsStatic = 0;
        s_bind_43.m_pszReturnType = nullptr;
        s_bind_43.m_pszArgTypes = nullptr;
        s_bind_43.m_nFlags = 0;
        w10s_deduce_1408433e0(&s_bind_43, (void*)&w10s_fn_140bb2d70);
        s_bind_43.m_pAdapter = (void*)&w10s_ad_44_140bc5bc0;
        w10s_reg_func(g_pScriptVM, &s_bind_43, false);
    }
    {
        static ScriptFuncBinding s_bind_44;
        s_bind_44.m_pszDescription = "Gets the scale that damage to shields should be multiplied by";
        w10s_vec_clear(&s_bind_44.m_ParamVec);
        s_bind_44.m_pParamTypes = nullptr;
        s_bind_44.m_pszScriptName = "DamageInfo_GetDamageShieldScale";
        s_bind_44.m_nParamCount = 0;
        s_bind_44.m_pszFunction = "Script_DamageInfo_GetDamageShieldScale";
        s_bind_44.m_bIsStatic = 0;
        s_bind_44.m_pszReturnType = nullptr;
        s_bind_44.m_pszArgTypes = nullptr;
        s_bind_44.m_nFlags = 0;
        w10s_deduce_1408433e0(&s_bind_44, (void*)&w10s_fn_140bb2db0);
        s_bind_44.m_pAdapter = (void*)&w10s_ad_45_140bc5ae0;
        w10s_reg_func(g_pScriptVM, &s_bind_44, false);
    }
    {
        static ScriptFuncBinding s_bind_45;
        s_bind_45.m_pszDescription = "Gets the world position where the damage was dealt";
        w10s_vec_clear(&s_bind_45.m_ParamVec);
        s_bind_45.m_pParamTypes = nullptr;
        s_bind_45.m_pszScriptName = "DamageInfo_GetDamagePosition";
        s_bind_45.m_nParamCount = 0;
        s_bind_45.m_pszFunction = "Script_DamageInfo_GetDamagePosition";
        s_bind_45.m_bIsStatic = 0;
        s_bind_45.m_pszReturnType = nullptr;
        s_bind_45.m_pszArgTypes = nullptr;
        s_bind_45.m_nFlags = 0;
        w10s_deduce_140843450(&s_bind_45, (void*)&w10s_fn_140bb2df0);
        s_bind_45.m_pAdapter = (void*)&w10s_ad_46_140bc59d0;
        w10s_reg_func(g_pScriptVM, &s_bind_45, false);
    }
    {
        static ScriptFuncBinding s_bind_46;
        s_bind_46.m_pszDescription = "Get the section group being damaged";
        w10s_vec_clear(&s_bind_46.m_ParamVec);
        s_bind_46.m_pParamTypes = nullptr;
        s_bind_46.m_pszScriptName = "DamageInfo_GetHitGroup";
        s_bind_46.m_nParamCount = 0;
        s_bind_46.m_pszFunction = "Script_DamageInfo_GetHitGroup";
        s_bind_46.m_bIsStatic = 0;
        s_bind_46.m_pszReturnType = nullptr;
        s_bind_46.m_pszArgTypes = nullptr;
        s_bind_46.m_nFlags = 0;
        w10s_deduce_1408434c0(&s_bind_46, (void*)&w10s_fn_140bb2e60);
        s_bind_46.m_pAdapter = (void*)&w10s_ad_47_140bc58f0;
        w10s_reg_func(g_pScriptVM, &s_bind_46, false);
    }
    {
        static ScriptFuncBinding s_bind_47;
        s_bind_47.m_pszDescription = "Get the section being damaged";
        w10s_vec_clear(&s_bind_47.m_ParamVec);
        s_bind_47.m_pParamTypes = nullptr;
        s_bind_47.m_pszScriptName = "DamageInfo_GetHitBox";
        s_bind_47.m_nParamCount = 0;
        s_bind_47.m_pszFunction = "Script_DamageInfo_GetHitBox";
        s_bind_47.m_bIsStatic = 0;
        s_bind_47.m_pszReturnType = nullptr;
        s_bind_47.m_pszArgTypes = nullptr;
        s_bind_47.m_nFlags = 0;
        w10s_deduce_1408434c0(&s_bind_47, (void*)&w10s_fn_140bb2ea0);
        s_bind_47.m_pAdapter = (void*)&w10s_ad_48_140bc5810;
        w10s_reg_func(g_pScriptVM, &s_bind_47, false);
    }
    {
        static ScriptFuncBinding s_bind_48;
        s_bind_48.m_pszDescription = "Returns what death package you have set, if any.";
        w10s_vec_clear(&s_bind_48.m_ParamVec);
        s_bind_48.m_pParamTypes = nullptr;
        s_bind_48.m_pszScriptName = "DamageInfo_GetDeathPackage";
        s_bind_48.m_nParamCount = 0;
        s_bind_48.m_pszFunction = "Script_DamageInfo_GetDeathPackage";
        s_bind_48.m_bIsStatic = 0;
        s_bind_48.m_pszReturnType = nullptr;
        s_bind_48.m_pszArgTypes = nullptr;
        s_bind_48.m_nFlags = 0;
        w10s_deduce_140843530(&s_bind_48, (void*)&w10s_fn_140bb3a90);
        s_bind_48.m_pAdapter = (void*)&w10s_ad_49_140bc5770;
        w10s_reg_func(g_pScriptVM, &s_bind_48, false);
    }
    {
        static ScriptFuncBinding s_bind_49;
        s_bind_49.m_pszDescription = "Gets the code damage type";
        w10s_vec_clear(&s_bind_49.m_ParamVec);
        s_bind_49.m_pParamTypes = nullptr;
        s_bind_49.m_pszScriptName = "DamageInfo_GetDamageType";
        s_bind_49.m_nParamCount = 0;
        s_bind_49.m_pszFunction = "Script_DamageInfo_GetDamageType";
        s_bind_49.m_bIsStatic = 0;
        s_bind_49.m_pszReturnType = nullptr;
        s_bind_49.m_pszArgTypes = nullptr;
        s_bind_49.m_nFlags = 0;
        w10s_deduce_1408434c0(&s_bind_49, (void*)&w10s_fn_140bb2ee0);
        s_bind_49.m_pAdapter = (void*)&w10s_ad_50_140bc5690;
        w10s_reg_func(g_pScriptVM, &s_bind_49, false);
    }
    {
        static ScriptFuncBinding s_bind_50;
        s_bind_50.m_pszDescription = "Gets the damage type that was set by script when firing the weapon.";
        w10s_vec_clear(&s_bind_50.m_ParamVec);
        s_bind_50.m_pParamTypes = nullptr;
        s_bind_50.m_pszScriptName = "DamageInfo_GetCustomDamageType";
        s_bind_50.m_nParamCount = 0;
        s_bind_50.m_pszFunction = "Script_DamageInfo_GetCustomDamageType";
        s_bind_50.m_bIsStatic = 0;
        s_bind_50.m_pszReturnType = nullptr;
        s_bind_50.m_pszArgTypes = nullptr;
        s_bind_50.m_nFlags = 0;
        w10s_deduce_1408434c0(&s_bind_50, (void*)&w10s_fn_140bb2f20);
        s_bind_50.m_pAdapter = (void*)&w10s_ad_51_140bc55b0;
        w10s_reg_func(g_pScriptVM, &s_bind_50, false);
    }
    {
        static ScriptFuncBinding s_bind_51;
        s_bind_51.m_pszDescription = "Gets the damage source identifier that was set by script when this damage mechanism was created.";
        w10s_vec_clear(&s_bind_51.m_ParamVec);
        s_bind_51.m_pParamTypes = nullptr;
        s_bind_51.m_pszScriptName = "DamageInfo_GetDamageSourceIdentifier";
        s_bind_51.m_nParamCount = 0;
        s_bind_51.m_pszFunction = "Script_DamageInfo_GetDamageSourceIdentifier";
        s_bind_51.m_bIsStatic = 0;
        s_bind_51.m_pszReturnType = nullptr;
        s_bind_51.m_pszArgTypes = nullptr;
        s_bind_51.m_nFlags = 0;
        w10s_deduce_1408434c0(&s_bind_51, (void*)&w10s_fn_140bb2f60);
        s_bind_51.m_pAdapter = (void*)&w10s_ad_52_140bc54d0;
        w10s_reg_func(g_pScriptVM, &s_bind_51, false);
    }
    {
        static ScriptFuncBinding s_bind_52;
        s_bind_52.m_pszDescription = "Gets the view punch multiplier";
        w10s_vec_clear(&s_bind_52.m_ParamVec);
        s_bind_52.m_pParamTypes = nullptr;
        s_bind_52.m_pszScriptName = "DamageInfo_GetViewPunchMultiplier";
        s_bind_52.m_nParamCount = 0;
        s_bind_52.m_pszFunction = "Script_DamageInfo_GetViewPunchMultiplier";
        s_bind_52.m_bIsStatic = 0;
        s_bind_52.m_pszReturnType = nullptr;
        s_bind_52.m_pszArgTypes = nullptr;
        s_bind_52.m_nFlags = 0;
        w10s_deduce_1408433e0(&s_bind_52, (void*)&w10s_fn_140bb2fa0);
        s_bind_52.m_pAdapter = (void*)&w10s_ad_53_140bc5420;
        w10s_reg_func(g_pScriptVM, &s_bind_52, false);
    }
    {
        static ScriptFuncBinding s_bind_53;
        s_bind_53.m_pszDescription = "Get the distance from where the bullet/projectile was fired.";
        w10s_vec_clear(&s_bind_53.m_ParamVec);
        s_bind_53.m_pParamTypes = nullptr;
        s_bind_53.m_pszScriptName = "DamageInfo_GetDistFromAttackOrigin";
        s_bind_53.m_nParamCount = 0;
        s_bind_53.m_pszFunction = "Script_DamageInfo_GetDistFromAttackOrigin";
        s_bind_53.m_bIsStatic = 0;
        s_bind_53.m_pszReturnType = nullptr;
        s_bind_53.m_pszArgTypes = nullptr;
        s_bind_53.m_nFlags = 0;
        w10s_deduce_1408433e0(&s_bind_53, (void*)&w10s_fn_140bb3030);
        s_bind_53.m_pAdapter = (void*)&w10s_ad_54_140bc5340;
        w10s_reg_func(g_pScriptVM, &s_bind_53, false);
    }
    {
        static ScriptFuncBinding s_bind_54;
        s_bind_54.m_pszDescription = "If it's a radius damage, gives the distance from the center of the blast. Otherwise defaults to zero.";
        w10s_vec_clear(&s_bind_54.m_ParamVec);
        s_bind_54.m_pParamTypes = nullptr;
        s_bind_54.m_pszScriptName = "DamageInfo_GetDistFromExplosionCenter";
        s_bind_54.m_nParamCount = 0;
        s_bind_54.m_pszFunction = "Script_DamageInfo_GetDistFromExplosionCenter";
        s_bind_54.m_bIsStatic = 0;
        s_bind_54.m_pszReturnType = nullptr;
        s_bind_54.m_pszArgTypes = nullptr;
        s_bind_54.m_nFlags = 0;
        w10s_deduce_1408433e0(&s_bind_54, (void*)&w10s_fn_140bb3070);
        s_bind_54.m_pAdapter = (void*)&w10s_ad_55_140bc5260;
        w10s_reg_func(g_pScriptVM, &s_bind_54, false);
    }
    {
        static ScriptFuncBinding s_bind_55;
        s_bind_55.m_pszDescription = "Get damage force vector.";
        w10s_vec_clear(&s_bind_55.m_ParamVec);
        s_bind_55.m_pParamTypes = nullptr;
        s_bind_55.m_pszScriptName = "DamageInfo_GetDamageForce";
        s_bind_55.m_nParamCount = 0;
        s_bind_55.m_pszFunction = "Script_DamageInfo_GetDamageForce";
        s_bind_55.m_bIsStatic = 0;
        s_bind_55.m_pszReturnType = nullptr;
        s_bind_55.m_pszArgTypes = nullptr;
        s_bind_55.m_nFlags = 0;
        w10s_deduce_140843450(&s_bind_55, (void*)&w10s_fn_140bb3120);
        s_bind_55.m_pAdapter = (void*)&w10s_ad_56_140bc5150;
        w10s_reg_func(g_pScriptVM, &s_bind_55, false);
    }
    {
        static ScriptFuncBinding s_bind_56;
        s_bind_56.m_pszDescription = "Get damage direction vector.";
        w10s_vec_clear(&s_bind_56.m_ParamVec);
        s_bind_56.m_pParamTypes = nullptr;
        s_bind_56.m_pszScriptName = "DamageInfo_GetDamageForceDirection";
        s_bind_56.m_nParamCount = 0;
        s_bind_56.m_pszFunction = "Script_DamageInfo_GetDamageForceDirection";
        s_bind_56.m_bIsStatic = 0;
        s_bind_56.m_pszReturnType = nullptr;
        s_bind_56.m_pszArgTypes = nullptr;
        s_bind_56.m_nFlags = 0;
        w10s_deduce_140843450(&s_bind_56, (void*)&w10s_fn_140bb30b0);
        s_bind_56.m_pAdapter = (void*)&w10s_ad_57_140bc5040;
        w10s_reg_func(g_pScriptVM, &s_bind_56, false);
    }
    {
        static ScriptFuncBinding s_bind_57;
        s_bind_57.m_pszDescription = "Checks if code is allowing this entity to ragdoll on death";
        w10s_vec_clear(&s_bind_57.m_ParamVec);
        s_bind_57.m_pParamTypes = nullptr;
        s_bind_57.m_pszScriptName = "DamageInfo_IsRagdollAllowed";
        s_bind_57.m_nParamCount = 0;
        s_bind_57.m_pszFunction = "Script_DamageInfo_IsRagdollAllowed";
        s_bind_57.m_bIsStatic = 0;
        s_bind_57.m_pszReturnType = nullptr;
        s_bind_57.m_pszArgTypes = nullptr;
        s_bind_57.m_nFlags = 0;
        w10s_deduce_14069b910(&s_bind_57, (void*)&w10s_fn_140bb3b40);
        s_bind_57.m_pAdapter = (void*)&w10s_ad_58_140bc4fb0;
        w10s_reg_func(g_pScriptVM, &s_bind_57, false);
    }
    {
        static ScriptFuncBinding s_bind_58;
        s_bind_58.m_pszDescription = "Get all DAMAGEFLAG_* flags.";
        w10s_vec_clear(&s_bind_58.m_ParamVec);
        s_bind_58.m_pParamTypes = nullptr;
        s_bind_58.m_pszScriptName = "DamageInfo_GetDamageFlags";
        s_bind_58.m_nParamCount = 0;
        s_bind_58.m_pszFunction = "Script_DamageInfo_GetDamageFlags";
        s_bind_58.m_bIsStatic = 0;
        s_bind_58.m_pszReturnType = nullptr;
        s_bind_58.m_pszArgTypes = nullptr;
        s_bind_58.m_nFlags = 0;
        w10s_deduce_1408434c0(&s_bind_58, (void*)&w10s_fn_140bb31a0);
        s_bind_58.m_pAdapter = (void*)&w10s_ad_59_140bc4ed0;
        w10s_reg_func(g_pScriptVM, &s_bind_58, false);
    }
    {
        static ScriptFuncBinding s_bind_59;
        s_bind_59.m_pszDescription = "Returns true if contains all given DAMAGEFLAG_* flags.";
        w10s_vec_clear(&s_bind_59.m_ParamVec);
        s_bind_59.m_pParamTypes = nullptr;
        s_bind_59.m_pszScriptName = "DamageInfo_HasDamageFlags";
        s_bind_59.m_nParamCount = 0;
        s_bind_59.m_pszFunction = "Script_DamageInfo_HasDamageFlags";
        s_bind_59.m_bIsStatic = 0;
        s_bind_59.m_pszReturnType = nullptr;
        s_bind_59.m_pszArgTypes = nullptr;
        s_bind_59.m_nFlags = 0;
        w10s_deduce_1408435a0(&s_bind_59, (void*)&w10s_fn_140bb31e0);
        s_bind_59.m_pAdapter = (void*)&w10s_ad_60_140bc4e20;
        w10s_reg_func(g_pScriptVM, &s_bind_59, false);
    }
    {
        static ScriptFuncBinding s_bind_60;
        s_bind_60.m_pszDescription = "Returns weapon name, even if weapon entity is gone";
        w10s_vec_clear(&s_bind_60.m_ParamVec);
        s_bind_60.m_pParamTypes = nullptr;
        s_bind_60.m_pszScriptName = "DamageInfo_GetDamageWeaponName";
        s_bind_60.m_nParamCount = 0;
        s_bind_60.m_pszFunction = "Script_DamageInfo_GetDamageWeaponName";
        s_bind_60.m_bIsStatic = 0;
        s_bind_60.m_pszReturnType = nullptr;
        s_bind_60.m_pszArgTypes = nullptr;
        s_bind_60.m_nFlags = 0;
        w10s_deduce_140843640(&s_bind_60, (void*)&w10s_fn_140bb3230);
        s_bind_60.m_pAdapter = (void*)&w10s_ad_61_140bc4d50;
        w10s_reg_func(g_pScriptVM, &s_bind_60, false);
    }
    {
        static ScriptFuncBinding s_bind_61;
        s_bind_61.m_pszDescription = "Returns if stats should be recorded for damage weapon";
        w10s_vec_clear(&s_bind_61.m_ParamVec);
        s_bind_61.m_pParamTypes = nullptr;
        s_bind_61.m_pszScriptName = "DamageInfo_ShouldRecordStatsForWeapon";
        s_bind_61.m_nParamCount = 0;
        s_bind_61.m_pszFunction = "Script_DamageInfo_ShouldRecordStatsForWeapon";
        s_bind_61.m_bIsStatic = 0;
        s_bind_61.m_pszReturnType = nullptr;
        s_bind_61.m_pszArgTypes = nullptr;
        s_bind_61.m_nFlags = 0;
        w10s_deduce_14069b910(&s_bind_61, (void*)&w10s_fn_140bb32d0);
        s_bind_61.m_pAdapter = (void*)&w10s_ad_62_140bc4ce0;
        w10s_reg_func(g_pScriptVM, &s_bind_61, false);
    }
    {
        static ScriptFuncBinding s_bind_62;
        s_bind_62.m_pszDescription = "Stores text for damage diagnostics";
        w10s_vec_clear(&s_bind_62.m_ParamVec);
        s_bind_62.m_pParamTypes = nullptr;
        s_bind_62.m_pszScriptName = "DamageInfo_Print";
        s_bind_62.m_nParamCount = 0;
        s_bind_62.m_pszFunction = "Script_DamageInfo_Print";
        s_bind_62.m_bIsStatic = 0;
        s_bind_62.m_pszReturnType = nullptr;
        s_bind_62.m_pszArgTypes = nullptr;
        s_bind_62.m_nFlags = 0;
        w10s_deduce_1407a6c80(&s_bind_62, (void*)&w10s_fn_140bb3360);
        s_bind_62.m_pAdapter = (void*)&w10s_ad_63_140bc4c60;
        w10s_reg_func(g_pScriptVM, &s_bind_62, false);
    }
    {
        static ScriptFuncBinding s_bind_63;
        s_bind_63.m_pszDescription = "Sets that damage was done for damage diagnostics";
        w10s_vec_clear(&s_bind_63.m_ParamVec);
        s_bind_63.m_pParamTypes = nullptr;
        s_bind_63.m_pszScriptName = "DamageInfo_SetDidDamage";
        s_bind_63.m_nParamCount = 0;
        s_bind_63.m_pszFunction = "Script_DamageInfo_SetDidDamage";
        s_bind_63.m_bIsStatic = 0;
        s_bind_63.m_pszReturnType = nullptr;
        s_bind_63.m_pszArgTypes = nullptr;
        s_bind_63.m_nFlags = 0;
        w10s_deduce_1408436b0(&s_bind_63, (void*)&w10s_fn_140bb3360);
        s_bind_63.m_pAdapter = (void*)&w10s_ad_64_140bc4c60;
        w10s_reg_func(g_pScriptVM, &s_bind_63, false);
    }
    {
        static ScriptFuncBinding s_bind_64;
        s_bind_64.m_pszDescription = "Sets that damage was done for damage diagnostics";
        w10s_vec_clear(&s_bind_64.m_ParamVec);
        s_bind_64.m_pParamTypes = nullptr;
        s_bind_64.m_pszScriptName = "DamageInfo_FlagTypicalCase";
        s_bind_64.m_nParamCount = 0;
        s_bind_64.m_pszFunction = "Script_DamageInfo_FlagTypicalCase";
        s_bind_64.m_bIsStatic = 0;
        s_bind_64.m_pszReturnType = nullptr;
        s_bind_64.m_pszArgTypes = nullptr;
        s_bind_64.m_nFlags = 0;
        w10s_deduce_1407a6b70(&s_bind_64, (void*)&w10s_fn_140bb3360);
        s_bind_64.m_pAdapter = (void*)&w10s_ad_65_140bc4c60;
        w10s_reg_func(g_pScriptVM, &s_bind_64, false);
    }
    {
        static ScriptFuncBinding s_bind_65;
        s_bind_65.m_pszDescription = "Sets whether this damage should force a kill";
        w10s_vec_clear(&s_bind_65.m_ParamVec);
        s_bind_65.m_pParamTypes = nullptr;
        s_bind_65.m_pszScriptName = "DamageInfo_SetForceKill";
        s_bind_65.m_pszFunction = "DamageInfo_SetForceKill";
        s_bind_65.m_nParamCount = 0;
        s_bind_65.m_bIsStatic = 0;
        s_bind_65.m_pszReturnType = nullptr;
        s_bind_65.m_pszArgTypes = nullptr;
        s_bind_65.m_nFlags = 0;
        w10s_deduce_1407a6be0(&s_bind_65, (void*)&w10s_fn_140bb33a0);
        s_bind_65.m_pAdapter = (void*)&w10s_ad_66_140bc4bd0;
        w10s_reg_func(g_pScriptVM, &s_bind_65, false);
    }
    {
        static ScriptFuncBinding s_bind_66;
        s_bind_66.m_pszDescription = "Set the amount of damage";
        w10s_vec_clear(&s_bind_66.m_ParamVec);
        s_bind_66.m_pParamTypes = nullptr;
        s_bind_66.m_pszScriptName = "DamageInfo_SetDamage";
        s_bind_66.m_pszFunction = "DamageInfo_SetDamage";
        s_bind_66.m_nParamCount = 0;
        s_bind_66.m_bIsStatic = 0;
        s_bind_66.m_pszReturnType = nullptr;
        s_bind_66.m_pszArgTypes = nullptr;
        s_bind_66.m_nFlags = 0;
        w10s_deduce_1409b2520(&s_bind_66, (void*)&w10s_fn_140bb33f0);
        s_bind_66.m_pAdapter = (void*)&w10s_ad_67_140bc4b40;
        w10s_reg_func(g_pScriptVM, &s_bind_66, false);
    }
    {
        static ScriptFuncBinding s_bind_67;
        s_bind_67.m_pszDescription = "Overrides the damage type that was set by script when firing the weapon.";
        w10s_vec_clear(&s_bind_67.m_ParamVec);
        s_bind_67.m_pParamTypes = nullptr;
        s_bind_67.m_pszScriptName = "DamageInfo_SetCustomDamageType";
        s_bind_67.m_pszFunction = "DamageInfo_SetCustomDamageType";
        s_bind_67.m_nParamCount = 0;
        s_bind_67.m_bIsStatic = 0;
        s_bind_67.m_pszReturnType = nullptr;
        s_bind_67.m_pszArgTypes = nullptr;
        s_bind_67.m_nFlags = 0;
        w10s_deduce_1408436b0(&s_bind_67, (void*)&w10s_fn_140bb34b0);
        s_bind_67.m_pAdapter = (void*)&w10s_ad_68_140bc4aa0;
        w10s_reg_func(g_pScriptVM, &s_bind_67, false);
    }
    {
        static ScriptFuncBinding s_bind_68;
        s_bind_68.m_pszDescription = "Add damage flag.";
        w10s_vec_clear(&s_bind_68.m_ParamVec);
        s_bind_68.m_pParamTypes = nullptr;
        s_bind_68.m_pszScriptName = "DamageInfo_AddCustomDamageType";
        s_bind_68.m_pszFunction = "DamageInfo_AddCustomDamageType";
        s_bind_68.m_nParamCount = 0;
        s_bind_68.m_bIsStatic = 0;
        s_bind_68.m_pszReturnType = nullptr;
        s_bind_68.m_pszArgTypes = nullptr;
        s_bind_68.m_nFlags = 0;
        w10s_deduce_1408436b0(&s_bind_68, (void*)&w10s_fn_140bb3500);
        s_bind_68.m_pAdapter = (void*)&w10s_ad_69_140bc4a00;
        w10s_reg_func(g_pScriptVM, &s_bind_68, false);
    }
    {
        static ScriptFuncBinding s_bind_69;
        s_bind_69.m_pszDescription = "Remove damage flag.";
        w10s_vec_clear(&s_bind_69.m_ParamVec);
        s_bind_69.m_pParamTypes = nullptr;
        s_bind_69.m_pszScriptName = "DamageInfo_RemoveCustomDamageType";
        s_bind_69.m_pszFunction = "DamageInfo_RemoveCustomDamageType";
        s_bind_69.m_nParamCount = 0;
        s_bind_69.m_bIsStatic = 0;
        s_bind_69.m_pszReturnType = nullptr;
        s_bind_69.m_pszArgTypes = nullptr;
        s_bind_69.m_nFlags = 0;
        w10s_deduce_1408436b0(&s_bind_69, (void*)&w10s_fn_140bb3550);
        s_bind_69.m_pAdapter = (void*)&w10s_ad_70_140bc4960;
        w10s_reg_func(g_pScriptVM, &s_bind_69, false);
    }
    {
        static ScriptFuncBinding s_bind_70;
        s_bind_70.m_pszDescription = "Sets the damage source identifier.";
        w10s_vec_clear(&s_bind_70.m_ParamVec);
        s_bind_70.m_pParamTypes = nullptr;
        s_bind_70.m_pszScriptName = "DamageInfo_SetDamageSourceIdentifier";
        s_bind_70.m_pszFunction = "DamageInfo_SetDamageSourceIdentifier";
        s_bind_70.m_nParamCount = 0;
        s_bind_70.m_bIsStatic = 0;
        s_bind_70.m_pszReturnType = nullptr;
        s_bind_70.m_pszArgTypes = nullptr;
        s_bind_70.m_nFlags = 0;
        w10s_deduce_1408436b0(&s_bind_70, (void*)&w10s_fn_140bb35a0);
        s_bind_70.m_pAdapter = (void*)&w10s_ad_71_140bc48c0;
        w10s_reg_func(g_pScriptVM, &s_bind_70, false);
    }
    {
        static ScriptFuncBinding s_bind_71;
        s_bind_71.m_pszDescription = "Set what death (anim) package to use if this damage kills the guy.";
        w10s_vec_clear(&s_bind_71.m_ParamVec);
        s_bind_71.m_pParamTypes = nullptr;
        s_bind_71.m_pszScriptName = "DamageInfo_SetDeathPackage";
        s_bind_71.m_pszFunction = "DamageInfo_SetDeathPackage";
        s_bind_71.m_nParamCount = 0;
        s_bind_71.m_bIsStatic = 0;
        s_bind_71.m_pszReturnType = nullptr;
        s_bind_71.m_pszArgTypes = nullptr;
        s_bind_71.m_nFlags = 0;
        w10s_deduce_1407a6c80(&s_bind_71, (void*)&w10s_fn_140bb3920);
        s_bind_71.m_pAdapter = (void*)&w10s_ad_72_140bc4840;
        w10s_reg_func(g_pScriptVM, &s_bind_71, false);
    }
    {
        static ScriptFuncBinding s_bind_72;
        s_bind_72.m_pszDescription = "Set damage force magnitude.";
        w10s_vec_clear(&s_bind_72.m_ParamVec);
        s_bind_72.m_pParamTypes = nullptr;
        s_bind_72.m_pszScriptName = "DamageInfo_SetDamageForceMagnitude";
        s_bind_72.m_pszFunction = "DamageInfo_SetDamageForceMagnitude";
        s_bind_72.m_nParamCount = 0;
        s_bind_72.m_bIsStatic = 0;
        s_bind_72.m_pszReturnType = nullptr;
        s_bind_72.m_pszArgTypes = nullptr;
        s_bind_72.m_nFlags = 0;
        w10s_deduce_1409b2520(&s_bind_72, (void*)&w10s_fn_140bb35f0);
        s_bind_72.m_pAdapter = (void*)&w10s_ad_73_140bc47b0;
        w10s_reg_func(g_pScriptVM, &s_bind_72, false);
    }
    {
        static ScriptFuncBinding s_bind_73;
        s_bind_73.m_pszDescription = "Set damage force direction.";
        w10s_vec_clear(&s_bind_73.m_ParamVec);
        s_bind_73.m_pParamTypes = nullptr;
        s_bind_73.m_pszScriptName = "DamageInfo_SetDamageForceDirection";
        s_bind_73.m_pszFunction = "DamageInfo_SetDamageForceDirection";
        s_bind_73.m_nParamCount = 0;
        s_bind_73.m_bIsStatic = 0;
        s_bind_73.m_pszReturnType = nullptr;
        s_bind_73.m_pszArgTypes = nullptr;
        s_bind_73.m_nFlags = 0;
        w10s_deduce_1409b30c0(&s_bind_73, (void*)&w10s_fn_140bb3660);
        s_bind_73.m_pAdapter = (void*)&w10s_ad_74_140bc4730;
        w10s_reg_func(g_pScriptVM, &s_bind_73, false);
    }
    {
        static ScriptFuncBinding s_bind_74;
        s_bind_74.m_pszDescription = "Set damage force vector.";
        w10s_vec_clear(&s_bind_74.m_ParamVec);
        s_bind_74.m_pParamTypes = nullptr;
        s_bind_74.m_pszScriptName = "DamageInfo_SetDamageForce";
        s_bind_74.m_pszFunction = "DamageInfo_SetDamageForce";
        s_bind_74.m_nParamCount = 0;
        s_bind_74.m_bIsStatic = 0;
        s_bind_74.m_pszReturnType = nullptr;
        s_bind_74.m_pszArgTypes = nullptr;
        s_bind_74.m_nFlags = 0;
        w10s_deduce_1409b30c0(&s_bind_74, (void*)&w10s_fn_140bb3770);
        s_bind_74.m_pAdapter = (void*)&w10s_ad_75_140bc46a0;
        w10s_reg_func(g_pScriptVM, &s_bind_74, false);
    }
    {
        static ScriptFuncBinding s_bind_75;
        s_bind_75.m_pszDescription = "Set damage force magnitude and direction.";
        w10s_vec_clear(&s_bind_75.m_ParamVec);
        s_bind_75.m_pParamTypes = nullptr;
        s_bind_75.m_pszScriptName = "DamageInfo_SetDamageForce2";
        s_bind_75.m_pszFunction = "DamageInfo_SetDamageForce2";
        s_bind_75.m_nParamCount = 0;
        s_bind_75.m_bIsStatic = 0;
        s_bind_75.m_pszReturnType = nullptr;
        s_bind_75.m_pszArgTypes = nullptr;
        s_bind_75.m_nFlags = 0;
        w10s_deduce_140bc3a10(&s_bind_75, (void*)&w10s_fn_140bb37c0);
        s_bind_75.m_pAdapter = (void*)&w10s_ad_76_140bc4610;
        w10s_reg_func(g_pScriptVM, &s_bind_75, false);
    }
    {
        static ScriptFuncBinding s_bind_76;
        s_bind_76.m_pszDescription = "Set which direction the target should flinch in.";
        w10s_vec_clear(&s_bind_76.m_ParamVec);
        s_bind_76.m_pParamTypes = nullptr;
        s_bind_76.m_pszScriptName = "DamageInfo_SetFlinchDirection";
        s_bind_76.m_pszFunction = "DamageInfo_SetFlinchDirection";
        s_bind_76.m_nParamCount = 0;
        s_bind_76.m_bIsStatic = 0;
        s_bind_76.m_pszReturnType = nullptr;
        s_bind_76.m_pszArgTypes = nullptr;
        s_bind_76.m_nFlags = 0;
        w10s_deduce_1408436b0(&s_bind_76, (void*)&w10s_fn_140bb38e0);
        s_bind_76.m_pAdapter = (void*)&w10s_ad_77_140bc4580;
        w10s_reg_func(g_pScriptVM, &s_bind_76, false);
    }
    {
        static ScriptFuncBinding s_bind_77;
        s_bind_77.m_pszDescription = "Add a DAMAGEFLAG_* flag.";
        w10s_vec_clear(&s_bind_77.m_ParamVec);
        s_bind_77.m_pParamTypes = nullptr;
        s_bind_77.m_pszScriptName = "DamageInfo_AddDamageFlags";
        s_bind_77.m_nParamCount = 0;
        s_bind_77.m_pszFunction = "Script_DamageInfo_AddDamageFlags";
        s_bind_77.m_bIsStatic = 0;
        s_bind_77.m_pszReturnType = nullptr;
        s_bind_77.m_pszArgTypes = nullptr;
        s_bind_77.m_nFlags = 0;
        w10s_deduce_1408436b0(&s_bind_77, (void*)&w10s_fn_140bb3ae0);
        s_bind_77.m_pAdapter = (void*)&w10s_ad_78_140bc44e0;
        w10s_reg_func(g_pScriptVM, &s_bind_77, false);
    }
}
