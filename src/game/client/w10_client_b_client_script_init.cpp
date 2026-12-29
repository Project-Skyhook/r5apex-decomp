// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace ClientScriptRegistration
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
} // namespace

using namespace ClientScriptRegistration;

extern "C"
{
    void ScriptFuncBinding_Ctor(ScriptFuncBinding* b);
    void ScriptFuncBinding_Dtor(void* p);
    void ScriptParamVec_Clear(void* v);
    void ScriptVM_RegisterFunction(void* vm, ScriptFuncBinding* b, bool bFlag);
    void ScriptVM_RegisterConstant(void* vm, const char* name, int val);
    extern void* g_VM_14D4D9700;
    void ClientScript_sub_1408D6640(void* vm);
    void ClientScript_sub_140702D30(void* vm);
    void ClientScript_sub_1408BA710(void* vm);
    void ClientScript_sub_1407FDBC0(void* vm);
    void ClientScript_sub_140893C30(void* vm);
    void ClientScript_sub_1409D9910(void* vm);
    void ClientScript_sub_1409DD1A0(void* vm);
    void ClientScript_sub_1409F6A30(void* vm);
    void ClientScript_sub_14089EC20(void* vm);
    void ClientScript_sub_14088B690(void* vm, bool flag);
    void ClientScript_sub_1409D8DA0(void* vm);
    void ClientScript_sub_1408A2BA0(void* hVM);
    void ClientScript_sub_1408BC230(void* hVM);
    void ClientScript_extra_140874880(void* vm);
    void ClientScript_bind_1406981B0(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_140698220(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_140698D50(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_140698E30(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_140699850(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_140699C20(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_14069B800(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_14070AFD0(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1407A30F0(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1407A3AD0(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408ECA00(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EDDA0(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EDE70(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EDF70(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EE120(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EE2A0(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EE450(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EE550(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EE730(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EE7E0(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EE900(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408EEB40(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408F0560(ScriptFuncBinding* b, void* fn);
    void ClientScript_bind_1408F0710(ScriptFuncBinding* b, void* fn);
    void ClientScript_fn_140674AB0();
    void ClientScript_fn_1408AF9E0();
    void ClientScript_fn_1408AFA70();
    void ClientScript_fn_1408B19F0();
    void ClientScript_fn_1408B26A0();
    void ClientScript_fn_1408B26F0();
    void ClientScript_fn_1408B2750();
    void ClientScript_fn_1408B27A0();
    void ClientScript_fn_1408B27D0();
    void ClientScript_fn_1408B2890();
    void ClientScript_fn_1408B29C0();
    void ClientScript_fn_1408B29F0();
    void ClientScript_fn_1408B2A40();
    void ClientScript_fn_1408B2E10();
    void ClientScript_fn_1408CB500();
    void ClientScript_fn_1408CBFE0();
    void ClientScript_fn_1408CC0D0();
    void ClientScript_fn_1408CE600();
    void ClientScript_fn_1408CE710();
    void ClientScript_fn_1408CEBD0();
    void ClientScript_fn_1408CEC30();
    void ClientScript_fn_1408CECF0();
    void ClientScript_fn_1408CED10();
    void ClientScript_fn_1408CED60();
    void ClientScript_fn_1408CEDB0();
    void ClientScript_fn_1408CEDC0();
    void ClientScript_fn_1408CEE50();
    void ClientScript_fn_1408CEEF0();
    void ClientScript_fn_1408DE750();
    void ClientScript_fn_1408DF180();
    void ClientScript_fn_1408DF310();
    void ClientScript_fn_1408DF680();
    void ClientScript_fn_1409CD1A0();
    void ClientScript_fn_1409D5460();
    void ClientScript_fn_140B76950();
    void ClientScript_fn_140B769C0();
    void ScriptAdapter_0();
    void ScriptAdapter_1();
    void ScriptAdapter_2();
    void ScriptAdapter_3();
    void ScriptAdapter_4();
    void ScriptAdapter_5();
    void ScriptAdapter_6();
    void ScriptAdapter_7();
    void ScriptAdapter_8();
    void ScriptAdapter_9();
    void ScriptAdapter_10();
    void ScriptAdapter_11();
    void ScriptAdapter_12();
    void ScriptAdapter_13();
    void ScriptAdapter_14();
    void ScriptAdapter_15();
    void ScriptAdapter_16();
    void ScriptAdapter_17();
    void ScriptAdapter_18();
    void ScriptAdapter_19();
    void ScriptAdapter_20();
    void ScriptAdapter_21();
    void ScriptAdapter_22();
    void ScriptAdapter_23();
    void ScriptAdapter_24();
    void ScriptAdapter_25();
    void ScriptAdapter_26();
    void ScriptAdapter_27();
    void ScriptAdapter_28();
    void ScriptAdapter_29();
    void ScriptAdapter_30();
    void ScriptAdapter_31();
    void ScriptAdapter_32();
    void ScriptAdapter_33();
    void ScriptAdapter_35();
    void ScriptAdapter_36();
    void ScriptAdapter_37();
    void ScriptAdapter_38();
    void ScriptAdapter_43();
    void ScriptAdapter_44();
    void ScriptAdapter_45();
    void ScriptAdapter_46();
    void ScriptAdapter_47();
    void ScriptAdapter_48();
    void ScriptAdapter_49();
    void ScriptAdapter_50();
    void ScriptAdapter_51();
    void ScriptAdapter_52();
    void ScriptAdapter_53();
    void ScriptAdapter_54();
    void ScriptAdapter_55();
    void ScriptAdapter_56();
    void ScriptAdapter_57();
    void ScriptAdapter_58();
    void ScriptAdapter_59();
    void ScriptAdapter_60();
    void ScriptAdapter_61();
    void ScriptAdapter_62();
    void ScriptAdapter_63();
    void ScriptAdapter_64();
    void ScriptAdapter_65();
    void ScriptAdapter_66();
    void ScriptAdapter_67();
    void ScriptAdapter_68();
    void ScriptAdapter_69();
    void ScriptAdapter_70();
    void ScriptAdapter_71();
    void ScriptAdapter_72();
    void ScriptAdapter_73();
    void ScriptAdapter_74();
    void ScriptAdapter_75();
    void ScriptAdapter_76();
    void ScriptAdapter_77();
    void ScriptAdapter_78();
    void ScriptAdapter_79();
    void ScriptAdapter_80();
    void ScriptAdapter_81();
    void ScriptAdapter_82();
    void ScriptAdapter_83();
    void ScriptAdapter_84();
    void ScriptAdapter_85();
    void ScriptAdapter_86();
    void ScriptAdapter_87();
    void ScriptAdapter_88();
    void ScriptAdapter_89();
    void ScriptAdapter_90();
    void ScriptAdapter_91();
    void ScriptAdapter_92();
    void ScriptAdapter_93();
    void ScriptAdapter_94();
    void ScriptAdapter_95();
    void ScriptAdapter_103();
    void ScriptAdapter_104();
    void ScriptAdapter_105();
}

ScriptFuncBinding::ScriptFuncBinding() { ScriptFuncBinding_Ctor(this); }
ScriptFuncBinding::~ScriptFuncBinding() { ScriptFuncBinding_Dtor(this); }
void ParamVec::Clear() { ScriptParamVec_Clear(this); }

// @decomp va=0x1408cef60 symbol=RegisterClientScriptFuncs_1408CEF60 status=cleaned name=Client_RegisterClientScriptFunctions subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_1408CEF60()
{
    void* vm = g_VM_14D4D9700;
    ClientScript_sub_1408D6640(vm);
    ClientScript_sub_140702D30(vm);
    ClientScript_sub_1408BA710(vm);
    ClientScript_sub_1407FDBC0(vm);
    ClientScript_sub_140893C30(vm);
    ClientScript_sub_1409D9910(vm);
    ClientScript_sub_1409DD1A0(vm);
    ClientScript_sub_1409F6A30(vm);
    ClientScript_sub_14089EC20(vm);
    ClientScript_sub_14088B690(vm, false);
    ClientScript_sub_1409D8DA0(vm);
    void* hVM = *(void**)((u8*)vm + 0x08);
    ClientScript_sub_1408A2BA0(hVM);
    ClientScript_sub_1408BC230(hVM);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if currently in prediction mode";
        b.m_ParamVec.Clear();
        b.m_nReturnType = 6;
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "InPrediction";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_InPrediction";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if in prediction mode and this is the first time the command is being predicted";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsFirstTimePredicted";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_IsFirstTimePredicted";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_1;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the name of the map.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetMapName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetMapName_ScriptCmd";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_2;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the current server time";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Time";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Time";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_3;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the time spent on the last frame";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "FrameTime";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_FrameTime";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_4;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the time between each tick";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IntervalPerTick";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_IntervalPerTick";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_5;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the time since startup.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PlatformTime";
        b.m_pszFunction = "PlatformTime";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_6;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "FrameCount";
        b.m_pszFunction = "FrameCount";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_7;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Precache a weapon.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "string weaponFile";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "PrecacheWeapon";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_PrecacheWeapon";
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ClientScript_bind_140698E30(&b, (void*)&ClientScript_fn_1408B26A0);
        b.m_pAdapter = (void*)&ScriptAdapter_8;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Precache a model.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "asset modelFile";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "PrecacheModel";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_ScriptPrecacheModel";
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ClientScript_bind_140698E30(&b, (void*)&ClientScript_fn_1408B26F0);
        b.m_pAdapter = (void*)&ScriptAdapter_9;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Precache a material.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PrecacheMaterial";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptPrecacheMaterial";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "asset";
        b.m_nFlags = 0;
        ClientScript_bind_140698E30(&b, (void*)&ClientScript_fn_1408B2750);
        b.m_pAdapter = (void*)&ScriptAdapter_10;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetModelIndex";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptGetModelIndex";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1406981B0(&b, (void*)&ClientScript_fn_1408B27A0);
        b.m_pAdapter = (void*)&ScriptAdapter_11;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "True if script should send stats to devnet.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ShouldSendDevStats";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptShouldSendDevStats";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_12;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Precache an impact effect table.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "string tableName";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "PrecacheImpactEffectTable";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_ScriptPrecacheImpactEffectTable";
        b.m_pszReturnType = "int";
        b.m_nFlags = 0;
        ClientScript_bind_1406981B0(&b, (void*)&ClientScript_fn_1408B27D0);
        b.m_pAdapter = (void*)&ScriptAdapter_13;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "float posX, float posY, string text";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "DebugScreenText";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_Script_DebugScreenText";
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ClientScript_bind_1408EDDA0(&b, (void*)&ClientScript_fn_1408CEBD0);
        b.m_pAdapter = (void*)&ScriptAdapter_14;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "float posX, float posY, string text, vector rgb";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "DebugScreenTextWithColor";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_Script_DebugScreenTextWithColor";
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ClientScript_bind_1408EDE70(&b, (void*)&ClientScript_fn_1408CEC30);
        b.m_pAdapter = (void*)&ScriptAdapter_15;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the local view player";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetLocalViewPlayer";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptGetLocalViewPlayer";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_16;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the local player";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetLocalClientPlayer";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptGetLocalClientPlayer";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_17;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if a call to GetLocalViewPlayer() would be valid.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CanGetLocalPlayer";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptCanGetLocalPlayer";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_18;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Draw a debug overlay box. origin, mins, maxs, r, g, b, a, duration";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DebugDrawBox";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptDebugDrawBox";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408EDF70(&b, (void*)&ClientScript_fn_1408CED10);
        b.m_pAdapter = (void*)&ScriptAdapter_19;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Draw a debug overlay line. start, end, r, g, b, drawThroughWorld, duration";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DebugDrawLine";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptDebugDrawLine";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408EE120(&b, (void*)&ClientScript_fn_1408CED60);
        b.m_pAdapter = (void*)&ScriptAdapter_20;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Draw a debug overlay line with alpha. start, end, r, g, b, drawThroughWorld, duration";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DebugDrawLineAlpha";
        b.m_nParamCount = 0;
        b.m_pszFunction = "NDebugOverlay::AddLineOverlayAlpha";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408EE2A0(&b, (void*)&ClientScript_fn_140B76950);
        b.m_pAdapter = (void*)&ScriptAdapter_21;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Draw debug text. origin, text, depthTest, duration.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DebugDrawText";
        b.m_nParamCount = 0;
        b.m_pszFunction = "NDebugOverlay::Text";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408EE450(&b, (void*)&ClientScript_fn_140B769C0);
        b.m_pAdapter = (void*)&ScriptAdapter_22;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the given hit is a critical hit";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsCriticalHit";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_IsCriticalHit";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408EE550(&b, (void*)&ClientScript_fn_1408CEDB0);
        b.m_pAdapter = (void*)&ScriptAdapter_23;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the given hitbox is a Rodeo hit box.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsRodeoHitBox";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_IsRodeoHitBox";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408ECA00(&b, (void*)&ClientScript_fn_1408CEDC0);
        b.m_pAdapter = (void*)&ScriptAdapter_24;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the given entity is the size of a human.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsHumanSized";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_IsHumanSized";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_140699C20(&b, (void*)&ClientScript_fn_1408CEE50);
        b.m_pAdapter = (void*)&ScriptAdapter_25;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "table<string, string> kvPairs, string keyName";
        b.m_pszReturnType = "asset";
        b.m_pszScriptName = "GetKeyValueAsAsset";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetKeyValueAsAsset )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_26;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DeathField_IsActive";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_DeathField_IsActive";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_27;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "float time";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "DeathField_GetRadiusForTime";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_DeathField_GetRadiusForTime";
        b.m_pszReturnType = "float";
        b.m_nFlags = 0;
        ClientScript_bind_14069B800(&b, (void*)&ClientScript_fn_1408AF9E0);
        b.m_pAdapter = (void*)&ScriptAdapter_28;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DeathField_GetRadiusForNow";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_DeathField_GetRadiusForNow";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_29;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "vector point";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "DeathField_PointDistanceFromFrontier";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_DeathField_PointDistanceFromFrontier";
        b.m_pszReturnType = "float";
        b.m_nFlags = 0;
        ClientScript_bind_1408EE730(&b, (void*)&ClientScript_fn_1408AFA70);
        b.m_pAdapter = (void*)&ScriptAdapter_30;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Retrieves an entity (or null) based off an encoded ehandle.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszReturnType = "entity";
        b.m_nParamCount = 0;
        b.m_pszArgTypes = "int eHandle";
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "GetEntityFromEncodedEHandle";
        b.m_pszFunction = "Client_Script_GetEntityFromEncodedEHandle";
        b.m_nFlags = 0;
        ClientScript_bind_140699850(&b, (void*)&ClientScript_fn_1408B2890);
        b.m_pAdapter = (void*)&ScriptAdapter_31;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszReturnType = "ZiplineStationSpots ornull";
        b.m_b28 = 0;
        b.m_pszArgTypes = "entity ziplineProjectile, entity hitEntity, vector hitNormal, vector beginStationOrigin, vector beginStationAngles";
        b.m_nFlags = 0;
        b.m_pszScriptName = "Zipline_FindZiplineStationSpotsForProjectile";
        b.m_pszFunction = "SHARED_SCRIPT( Zipline_FindZiplineStationSpotsForProjectile_Script )";
        b.m_pAdapter = (void*)&ScriptAdapter_32;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if you are allowed to attach ziplines to the given entity";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsAllowedToAttachZiplines";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_IsAllowedToAttachZiplines";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_140699C20(&b, (void*)&ClientScript_fn_1408CEEF0);
        b.m_pAdapter = (void*)&ScriptAdapter_33;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    ClientScript_extra_140874880(vm);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Tries to put an entity into a position not in solid, given a desired 'end' position. Returns true if successful. If you don't have a safeStartingLocationForEntity, just set it the same as the end position. PutEntityInSafeSpot( entity, referenceEnt, movingGroundEnt, safeStartingLocationForEntity, positionAtEndOfAnimationForEntity )";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PutEntityInSafeSpot";
        b.m_nParamCount = 0;
        b.m_pszFunction = "PutEntityInSafeSpot_Client";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408EE7E0(&b, (void*)&ClientScript_fn_1408DE750);
        b.m_pAdapter = (void*)&ScriptAdapter_35;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Trys to put entity in a safe spot while overriding the hull size to test with";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "entity testEnt, entity referenceEnt, entity movingGroundEnt, vector safeStartingLocationForEntity, vector positionAtEndOfAnimationForEntity, vector mins, vector maxs";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "PutEntityInSafeSpot_Hullsize";
        b.m_pszFunction = "PutEntityInSafeSpot_Hullsize";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "bool";
        b.m_nFlags = 0;
        ClientScript_bind_1408EE900(&b, (void*)&ClientScript_fn_1408DF180);
        b.m_pAdapter = (void*)&ScriptAdapter_36;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Tries to put an entity into a position not in solid, given a desired 'end' position. Returns true if successful. If you don't have a safeStartingLocationForEntity, just set it the same as the end position. PutEntityInSafeSpot( entity, referenceEnt, movingGroundEnt, safeStartingLocationForEntity, positionAtEndOfAnimationForEntity )";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PutPlayerInSafeSpot";
        b.m_nParamCount = 0;
        b.m_pszFunction = "PutPlayerInSafeSpot_Script";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408EE7E0(&b, (void*)&ClientScript_fn_1408DF680);
        b.m_pAdapter = (void*)&ScriptAdapter_37;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Tries to put a player vehicle in a safe position";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "entity vehicle, entity referenceEnt, entity movingGroundEnt, vector safeStartingLocationForEntity, vector positionAtEndOfAnimationForEntity";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "PutPlayerVehicleInSafeSpot";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "PutPlayerVehicleInSafeSpot_Script";
        b.m_pszReturnType = "bool";
        b.m_nFlags = 0;
        ClientScript_bind_1408EE7E0(&b, (void*)&ClientScript_fn_1408DF310);
        b.m_pAdapter = (void*)&ScriptAdapter_38;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    ScriptVM_RegisterConstant(vm, "BS_NOT_BLEEDING_OUT", 0);
    ScriptVM_RegisterConstant(vm, "BS_ENTERING_BLEEDOUT", 1);
    ScriptVM_RegisterConstant(vm, "BS_BLEEDING_OUT", 2);
    ScriptVM_RegisterConstant(vm, "BS_EXITING_BLEEDOUT", 3);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns whether or not the last load had a detente.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetLastLoadHadDetente";
        b.m_pszFunction = "GetLastLoadHadDetente";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_43;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetViewEntity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetViewEntity";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_44;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the passed in entity is a local view player.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsLocalViewPlayer";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptIsLocalViewPlayer";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_140699C20(&b, (void*)&ClientScript_fn_140674AB0);
        b.m_pAdapter = (void*)&ScriptAdapter_45;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the passed in entity is a local client player.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsLocalClientPlayer";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptIsLocalClientPlayer";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_140699C20(&b, (void*)&ClientScript_fn_1408B29C0);
        b.m_pAdapter = (void*)&ScriptAdapter_46;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Retrieves an entity (or null) based off an encoded ehandle received from the server. Return null for lightweight entities";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetHeavyWeightEntityFromEncodedEHandle";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptGetHeavyWeightEntityFromEncodedEHandle";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_140699850(&b, (void*)&ClientScript_fn_1408B29F0);
        b.m_pAdapter = (void*)&ScriptAdapter_47;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns if ehandle is for a heavy weight entity";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsHeavyWeightEntityFromEncodedEHandle";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptIsHeavyWeightEntity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_140698220(&b, (void*)&ClientScript_fn_1408B2A40);
        b.m_pAdapter = (void*)&ScriptAdapter_48;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszDescription = "Returns array of entities along the ray";
        b.m_pszReturnType = "array< entity >";
        b.m_pszArgTypes = "vector startPos, vector endPos, float radius";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetEntsAlongRay";
        b.m_pszFunction = "ScriptGetEntsAlongRay";
        b.m_pAdapter = (void*)&ScriptAdapter_49;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get client entity that match a signifier. Error if there are more than one";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetClientEnt";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptGetClientEnt";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1407A30F0(&b, (void*)&ClientScript_fn_1408B2E10);
        b.m_pAdapter = (void*)&ScriptAdapter_50;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get client entities that match a signifier";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string signifier";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetClientEntArrayBySignifier";
        b.m_pszFunction = "ScriptGetClientEntArrayBySignifier";
        b.m_pAdapter = (void*)&ScriptAdapter_51;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get client entities that match a signifier and targetname";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string signifier, string targetname";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetEntArrayByClassAndTargetname";
        b.m_pszFunction = "ScriptGetClientEntArrayClassAndTargetname";
        b.m_pAdapter = (void*)&ScriptAdapter_52;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Return current freecam pos; local player pos if not in freecam";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetFreecamPos";
        b.m_pszFunction = "GetFreecamPos";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_53;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Return current freecam angles; local player pos if not in freecam";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetFreecamAngles";
        b.m_pszFunction = "GetFreecamAngles";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_54;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Rebinds script callbacks";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ReloadScriptCallbacks";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "ReloadClientScriptCallbacks";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_55;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "int loadoutIndex";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "IsBTLoadoutUnlocked";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_Script_IsBTLoadoutUnlocked";
        b.m_pszReturnType = "bool";
        b.m_nFlags = 0;
        ClientScript_bind_140698220(&b, (void*)&ClientScript_fn_1408CECF0);
        b.m_pAdapter = (void*)&ScriptAdapter_56;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if replays are enabled in code.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Replay_IsEnabled";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_Replay_IsEnabled";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_57;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get health/maxhealth";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetHealthFrac";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_GetHealthFrac";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408EEB40(&b, (void*)&ClientScript_fn_1408CB500);
        b.m_pAdapter = (void*)&ScriptAdapter_58;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all players";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetPlayerArray";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArray )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_59;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArrayOfTeam";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_60;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArrayOfEnemies";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_61;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArray_Alive";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArray_Alive )";
        b.m_pszArgTypes = "";
        b.m_pAdapter = (void*)&ScriptAdapter_62;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArrayOfTeam_Alive";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_Alive )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_63;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArrayOfEnemies_Alive";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_Alive )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_64;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArray_Pilots";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArray_Pilots )";
        b.m_pszArgTypes = "";
        b.m_pAdapter = (void*)&ScriptAdapter_65;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArrayOfTeam_Pilots";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_Pilots )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_66;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArrayOfEnemies_Pilots";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_Pilots )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_67;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArray_AlivePilots";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArray_AlivePilots )";
        b.m_pszArgTypes = "";
        b.m_pAdapter = (void*)&ScriptAdapter_68;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArrayOfTeam_AlivePilots";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_AlivePilots )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_69;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerArrayOfEnemies_AlivePilots";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_AlivePilots )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_70;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetPlayerDecoyArray";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerDecoyArray )";
        b.m_pszArgTypes = "";
        b.m_pAdapter = (void*)&ScriptAdapter_71;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "vector pos, float distToCheck, bool traceToPos, bool sortByDistToPos";
        b.m_pszReturnType = "array< entity >";
        b.m_pszScriptName = "GetSurvivalLootNearbyPos";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSurvivalLootNearbyPos )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_72;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "entity player, float distToCheck, bool traceToPlayer, bool sortByDistToPlayer";
        b.m_pszReturnType = "array< entity >";
        b.m_pszScriptName = "GetSurvivalLootNearbyPlayer";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSurvivalLootNearbyPlayer )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_73;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all titans";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetTitanArray";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetTitanArray )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_74;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetTitanArrayOfTeam";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetTitanArrayOfTeam )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_75;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetTitanArrayOfEnemies";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetTitanArrayOfEnemies )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_76;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all titan souls";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetTitanSoulArray";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetTitanSoulArray )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_77;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetTitanCountForTeam";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetTitanCountForTeam";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int team";
        b.m_nFlags = 0;
        ClientScript_bind_140698D50(&b, (void*)&ClientScript_fn_1408CBFE0);
        b.m_pAdapter = (void*)&ScriptAdapter_78;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all players by class, team, within dist. team -1 for any team, 'any' for any class, otherwise 'titan' or 'pilot', -1 for any dist";
        b.m_pszArgTypes = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        b.m_pszScriptName = "GetPlayerArrayEx";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayEx )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_79;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the size of a team";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetMaxTeamPlayers";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetMaxTeamPlayers";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_80;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get the number of players in a team";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetTeamPlayerCount";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_GetTeamPlayerCount";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_140698D50(&b, (void*)&ClientScript_fn_1408CC0D0);
        b.m_pAdapter = (void*)&ScriptAdapter_81;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "entity ent";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "GetSurfacePropForEntity";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_GetSurfacePropForEntity";
        b.m_pszReturnType = "int";
        b.m_nFlags = 0;
        ClientScript_bind_1407A3AD0(&b, (void*)&ClientScript_fn_1408CE710);
        b.m_pAdapter = (void*)&ScriptAdapter_82;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Find and returns the entity with the given entity index.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetEntByIndex";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptGetEntByIndex";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_140699850(&b, (void*)&ClientScript_fn_1408B19F0);
        b.m_pAdapter = (void*)&ScriptAdapter_83;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all NPCs";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetNPCArray";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArray )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_84;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetNPCArrayOfTeam";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayOfTeam )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_85;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetNPCArrayOfEnemies";
        b.m_pszReturnType = "array< entity >";
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayOfEnemies )";
        b.m_pszArgTypes = "int team";
        b.m_pAdapter = (void*)&ScriptAdapter_86;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all NPCs by class, team, within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        b.m_pszArgTypes = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        b.m_pszScriptName = "GetNPCArrayEx";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayEx )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_87;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all NPCs by class, team, and subclass (array), within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist, array< int > subclasses";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetNPCArrayWithSubclassEx";
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayWithSubclassEx )";
        b.m_pAdapter = (void*)&ScriptAdapter_88;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all NPCs of class";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string classname";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetNPCArrayByClass";
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayByClass )";
        b.m_pAdapter = (void*)&ScriptAdapter_89;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all NPCs of class and subclass";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string classname, array< int > subclasses";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetNPCArrayByClassAndSubclass";
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayByClassAndSubclass )";
        b.m_pAdapter = (void*)&ScriptAdapter_90;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all projectiles";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetProjectileArray";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetProjectileArray )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_91;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "array< entity >";
        b.m_pszDescription = "Get array of all projectiles by class, team, within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        b.m_pszArgTypes = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        b.m_pszScriptName = "GetProjectileArrayEx";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( ScriptGetProjectileArrayEx )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_92;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the best window hint. Start position, clearance radius, clearance height, direction, distance, gravity, search margin, ignore ent";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetWindowHint";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetWindowHint";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408F0560(&b, (void*)&ClientScript_fn_1409CD1A0);
        b.m_pAdapter = (void*)&ScriptAdapter_93;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if building cube maps.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "BuildingCubeMaps";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_BuildingCubeMaps";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_94;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns value of IsTestMap from the level's script list .rson file";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsTestMap";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_IsTestMap";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_95;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    ScriptVM_RegisterConstant(vm, "FFADE_IN", 1);
    ScriptVM_RegisterConstant(vm, "FFADE_OUT", 2);
    ScriptVM_RegisterConstant(vm, "FFADE_INOUT", 3);
    ScriptVM_RegisterConstant(vm, "FFADE_MODULATE", 4);
    ScriptVM_RegisterConstant(vm, "FFADE_STAYOUT", 8);
    ScriptVM_RegisterConstant(vm, "FFADE_PURGE", 16);
    ScriptVM_RegisterConstant(vm, "FFADE_NOT_IN_REPLAY", 32);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given (player, r, g, b, a, fadeTime, fadeHold, FFADE_ flags), fade the player's screen.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ScreenFade";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptScreenFade";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_1408F0710(&b, (void*)&ClientScript_fn_1408CE600);
        b.m_pAdapter = (void*)&ScriptAdapter_103;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "";
        b.m_pszDescription = "Returns list of files in scripts/model_viewer_list.txt, which is written by reRun";
        b.m_b28 = 0;
        b.m_pszReturnType = "array< asset >";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetModelViewerList";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetModelViewerList )";
        b.m_pAdapter = (void*)&ScriptAdapter_104;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Play a first-person animation with the grapple (for when it attaches to something).";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PlayGrappleAttachedAnimation";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptPlayGrappleAttachedAnimation";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ClientScript_bind_14070AFD0(&b, (void*)&ClientScript_fn_1409D5460);
        b.m_pAdapter = (void*)&ScriptAdapter_105;
        ScriptVM_RegisterFunction(g_VM_14D4D9700, &b, false);
    }
}
