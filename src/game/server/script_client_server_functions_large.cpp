// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of client/server-shared VScript functions.
#include "tier0/platform.h"
#include "vscript/script_registration.h"

namespace ClientVScript
{
using Entry = ScriptRegistration::ScriptFuncBinding;


struct SharedState
{
    byte pad[0x43a0];
    void (*callback)();
};

struct VM
{
    byte pad[0x60];
    SharedState* shared;
};

struct Context
{
    void* vtable;
    VM* vm;
};

extern "C" Context* g_Context_14D4EA680;
extern "C" void Register_140C693F0(Context*);
extern "C" void Register_140C4CC80(Context*);
extern "C" void Register_140B83010(Context*);
extern "C" void Register_140C29420(Context*);
extern "C" void Register_140FA15C0(Context*);
extern "C" void Register_140FA53D0(Context*);
extern "C" void Register_140FB9620(Context*);
extern "C" void Register_140C35460(Context*);
extern "C" void Register_140C19BB0(Context*, bool);
extern "C" void Register_140FA05C0(Context*);
extern "C" void Register_1408A2BA0(VM*);
extern "C" void Register_1408BC230(VM*);
extern "C" void RegisterConstant_1410572A0(Context*, const char*, int);
extern "C" void Register_141056040(Context*, Entry*, bool);
extern "C" void Register_140C01EE0(Context*);
extern "C" void Bind_1406981B0(Entry*, void (*)());
extern "C" void Bind_140698220(Entry*, void (*)());
extern "C" void Bind_140698290(Entry*, void (*)());
extern "C" void Bind_140698D50(Entry*, void (*)());
extern "C" void Bind_140698E30(Entry*, void (*)());
extern "C" void Bind_140699850(Entry*, void (*)());
extern "C" void Bind_140699C20(Entry*, void (*)());
extern "C" void Bind_14069B800(Entry*, void (*)());
extern "C" void Bind_14070AFD0(Entry*, void (*)());
extern "C" void Bind_1407A3AD0(Entry*, void (*)());
extern "C" void Bind_1407A6960(Entry*, void (*)());
extern "C" void Bind_1408ECA00(Entry*, void (*)());
extern "C" void Bind_1408EDDA0(Entry*, void (*)());
extern "C" void Bind_1408EDE70(Entry*, void (*)());
extern "C" void Bind_1408EDF70(Entry*, void (*)());
extern "C" void Bind_1408EE120(Entry*, void (*)());
extern "C" void Bind_1408EE2A0(Entry*, void (*)());
extern "C" void Bind_1408EE450(Entry*, void (*)());
extern "C" void Bind_1408EE550(Entry*, void (*)());
extern "C" void Bind_1408EE730(Entry*, void (*)());
extern "C" void Bind_1408EE7E0(Entry*, void (*)());
extern "C" void Bind_1408EE900(Entry*, void (*)());
extern "C" void Bind_1408EEB40(Entry*, void (*)());
extern "C" void Bind_1408F0560(Entry*, void (*)());
extern "C" void Bind_1408F0710(Entry*, void (*)());
extern "C" void Bind_140C7DDF0(Entry*, void (*)());
extern "C" void Bind_140C7DF40(Entry*, void (*)());
extern "C" void Bind_140C7E060(Entry*, void (*)());
extern "C" void Bind_140C7E1B0(Entry*, void (*)());
extern "C" void Bind_140C7E2D0(Entry*, void (*)());
extern "C" void Bind_140C7E3D0(Entry*, void (*)());
extern "C" void Bind_140C7E4F0(Entry*, void (*)());
extern "C" void Bind_140C7E640(Entry*, void (*)());
extern "C" void Bind_140C7E7C0(Entry*, void (*)());
extern "C" void Bind_140C7E9F0(Entry*, void (*)());
extern "C" void Bind_140C80440(Entry*, void (*)());
extern "C" void Function_0_1407AD660();
extern "C" void Function_1_1407AD660();
extern "C" void Function_2_140C86670();
extern "C" void Function_3_140C865D0();
extern "C" void Function_4_140C86530();
extern "C" void Function_5_140C86490();
extern "C" void Function_6_140C86400();
extern "C" void Function_7_140C86370();
extern "C" void Function_8_140C862F0();
extern "C" void Function_9_140C86230();
extern "C" void Function_10_1408F9B10();
extern "C" void Function_11_140C86150();
extern "C" void Function_12_140C860B0();
extern "C" void Function_13_140C86020();
extern "C" void Function_14_1408F96E0();
extern "C" void Function_15_1408F9610();
extern "C" void Function_16_1408F9510();
extern "C" void Function_17_1408F94A0();
extern "C" void Function_18_140C85F20();
extern "C" void Function_19_140C85E10();
extern "C" void Function_20_140C85DA0();
extern "C" void Function_21_1408EE670();
extern "C" void Function_22_140C85D40();
extern "C" void Function_23_140C85C90();
extern "C" void Function_24_140C85BF0();
extern "C" void Function_25_140C85B00();
extern "C" void Function_26_140C85A50();
extern "C" void Function_27_140C7DD70();
extern "C" void Function_28_140C859E0();
extern "C" void Function_30_140C85910();
extern "C" void Function_31_140C85820();
extern "C" void Function_32_140C85750();
extern "C" void Function_33_140C85680();
extern "C" void Function_38_140C7DDB0();
extern "C" void Function_39_140C855A0();
extern "C" void Function_40_140C854E0();
extern "C" void Function_41_140C853F0();
extern "C" void Function_42_140C852F0();
extern "C" void Function_43_140C85270();
extern "C" void Function_44_140C85210();
extern "C" void Function_45_140C85150();
extern "C" void Function_46_140C85060();
extern "C" void Function_47_140C84F70();
extern "C" void Function_48_140C84E50();
extern "C" void Function_49_140C84D50();
extern "C" void Function_50_140C84D00();
extern "C" void Function_51_140C84C90();
extern "C" void Function_52_140C7E890();
extern "C" void Function_53_140C84BF0();
extern "C" void Function_54_140C84BA0();
extern "C" void Function_55_140C84AE0();
extern "C" void Function_56_140C849A0();
extern "C" void Function_57_140C84900();
extern "C" void Function_58_140C84870();
extern "C" void Function_59_140C847D0();
extern "C" void Function_60_140C84750();
extern "C" void Function_61_140C846D0();
extern "C" void Function_62_140C84670();
extern "C" void Function_63_140C84580();
extern "C" void Function_64_140C7EB10();
extern "C" void Function_65_140C7EBF0();
extern "C" void Function_66_140C7ED20();
extern "C" void Function_67_140C7EE60();
extern "C" void Function_68_140C7EF60();
extern "C" void Function_69_140C7F0A0();
extern "C" void Function_70_140C7F1F0();
extern "C" void Function_71_140C7F310();
extern "C" void Function_72_140C7F470();
extern "C" void Function_73_140C7F5D0();
extern "C" void Function_74_140C7F6F0();
extern "C" void Function_75_140C7F860();
extern "C" void Function_76_140C7F9D0();
extern "C" void Function_77_140C7FAE0();
extern "C" void Function_78_140C7FB70();
extern "C" void Function_79_140C7FC40();
extern "C" void Function_80_140C7FD60();
extern "C" void Function_81_140C7FDD0();
extern "C" void Function_82_140C7FE40();
extern "C" void Function_83_140C844D0();
extern "C" void Function_84_140C7FF80();
extern "C" void Function_85_140C84430();
extern "C" void Function_86_140C84360();
extern "C" void Function_87_140C842B0();
extern "C" void Function_88_140C84240();
extern "C" void Function_89_140C7FFC0();
extern "C" void Function_90_140C80100();
extern "C" void Function_91_140C80160();
extern "C" void Function_92_140C801C0();
extern "C" void Function_93_140C80200();
extern "C" void Function_94_140C80240();
extern "C" void Function_95_140C80280();
extern "C" void Function_96_140C802C0();
extern "C" void Function_97_140C80400();
extern "C" void Function_98_140C841D0();
extern "C" void Function_99_140C84150();
extern "C" void Function_100_140C84040();
extern "C" void Function_101_1408F7FF0();
extern "C" void Function_102_140C83FA0();
extern "C" void Function_110_140C83E70();
extern "C" void Function_111_1408F08C0();
extern "C" void Function_112_140C83E00();
extern "C" void Function_1408CED10();
extern "C" void Function_1408CED60();
extern "C" void Function_140B76950();
extern "C" void Function_140B769C0();
extern "C" void Function_140C42E60();
extern "C" void Function_140C42EF0();
extern "C" void Function_140C45AF0();
extern "C" void Function_140C45F50();
extern "C" void Function_140C45FA0();
extern "C" void Function_140C45FF0();
extern "C" void Function_140C46040();
extern "C" void Function_140C46070();
extern "C" void Function_140C460C0();
extern "C" void Function_140C465D0();
extern "C" void Function_140C46620();
extern "C" void Function_140C46BB0();
extern "C" void Function_140C46C50();
extern "C" void Function_140C46C90();
extern "C" void Function_140C46D80();
extern "C" void Function_140C46E90();
extern "C" void Function_140C46ED0();
extern "C" void Function_140C46F10();
extern "C" void Function_140C46F50();
extern "C" void Function_140C46F90();
extern "C" void Function_140C47240();
extern "C" void Function_140C5B180();
extern "C" void Function_140C5B1E0();
extern "C" void Function_140C5B910();
extern "C" void Function_140C5B9D0();
extern "C" void Function_140C5D730();
extern "C" void Function_140C5D880();
extern "C" void Function_140C5DBC0();
extern "C" void Function_140C618A0();
extern "C" void Function_140C619A0();
extern "C" void Function_140C61A10();
extern "C" void Function_140C61A60();
extern "C" void Function_140C61C40();
extern "C" void Function_140C61C70();
extern "C" void Function_140C61D00();
extern "C" void Function_140C61D20();
extern "C" void Function_140C61D30();
extern "C" void Function_140C61DD0();
extern "C" void Function_140C61DE0();
extern "C" void Function_140C6FF30();
extern "C" void Function_140C70B80();
extern "C" void Function_140C70C50();
extern "C" void Function_140C71010();
extern "C" void Function_140F95DE0();
extern "C" void Function_140F9CB50();
}

// @decomp va=0x140c61e50 symbol=VScriptRegisterClientServerScriptFunctions_Client status=cleaned name=VScriptRegisterClientServerScriptFunctions_Client subsys=server_and_world
extern "C" void VScriptRegisterClientServerScriptFunctions_Client()
{
    using namespace ClientVScript;
    Context* vm = g_Context_14D4EA680;
    Register_140C693F0(vm);
    Register_140C4CC80(vm);
    Register_140B83010(vm);
    Register_140C29420(vm);
    Register_140FA15C0(vm);
    Register_140FA53D0(vm);
    Register_140FB9620(vm);
    Register_140C35460(vm);
    Register_140C19BB0(vm, false);
    Register_140FA05C0(vm);
    VM* instance = vm->vm;
    Register_1408A2BA0(instance);
    Register_1408BC230(instance);

    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if currently in prediction mode";
        entry.m_ParamVec.Clear();
        entry.m_nReturnType = 6;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "InPrediction";
        entry.m_pszFunction = "InPrediction";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_0_1407AD660);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if in prediction mode and this is the first time the command is being predicted";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsFirstTimePredicted";
        entry.m_pszFunction = "IsFirstTimePredicted";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_1_1407AD660);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the name of the map.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetMapName";
        entry.m_pszFunction = "Script_GetMapName_ScriptCmd";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 34;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_2_140C86670);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the current server time";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Time";
        entry.m_pszFunction = "Time";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_3_140C865D0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the time spent on the last frame";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "FrameTime";
        entry.m_pszFunction = "FrameTime";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_4_140C86530);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the time between each tick";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IntervalPerTick";
        entry.m_pszFunction = "IntervalPerTick";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_5_140C86490);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Precache a weapon.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string weaponFile";
        entry.m_pszScriptName = "PrecacheWeapon";
        entry.m_pszFunction = "PrecacheWeapon";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Function_140C45F50);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_6_140C86400);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Precache a model.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "asset modelFile";
        entry.m_pszScriptName = "PrecacheModel";
        entry.m_pszFunction = "ScriptPrecacheModel";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Function_140C45FA0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_7_140C86370);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Precache a material.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "asset";
        entry.m_pszScriptName = "PrecacheMaterial";
        entry.m_pszFunction = "ScriptPrecacheMaterial";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Function_140C45FF0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_8_140C862F0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetModelIndex";
        entry.m_pszFunction = "ScriptGetModelIndex";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Function_140C46040);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_9_140C86230);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "True if script should send stats to devnet.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ShouldSendDevStats";
        entry.m_pszFunction = "ScriptShouldSendDevStats";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_10_1408F9B10);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Precache an impact effect table.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "string tableName";
        entry.m_pszScriptName = "PrecacheImpactEffectTable";
        entry.m_pszFunction = "ScriptPrecacheImpactEffectTable";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Function_140C46070);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_11_140C86150);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "float posX, float posY, string text";
        entry.m_pszScriptName = "DebugScreenText";
        entry.m_pszFunction = "Script_DebugScreenText";
        entry.m_nFlags = 0;
        Bind_1408EDDA0(&entry, Function_140C61C40);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_12_140C860B0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "float posX, float posY, string text, vector rgb";
        entry.m_pszScriptName = "DebugScreenTextWithColor";
        entry.m_pszFunction = "Script_DebugScreenTextWithColor";
        entry.m_nFlags = 0;
        Bind_1408EDE70(&entry, Function_140C61C70);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_13_140C86020);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Draw a debug overlay box. origin, mins, maxs, r, g, b, a, duration";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DebugDrawBox";
        entry.m_pszFunction = "ScriptDebugDrawBox";
        entry.m_nFlags = 0;
        Bind_1408EDF70(&entry, Function_1408CED10);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_14_1408F96E0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Draw a debug overlay line. start, end, r, g, b, drawThroughWorld, duration";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DebugDrawLine";
        entry.m_pszFunction = "ScriptDebugDrawLine";
        entry.m_nFlags = 0;
        Bind_1408EE120(&entry, Function_1408CED60);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_15_1408F9610);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Draw a debug overlay line with alpha. start, end, r, g, b, drawThroughWorld, duration";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DebugDrawLineAlpha";
        entry.m_pszFunction = "NDebugOverlay::AddLineOverlayAlpha";
        entry.m_nFlags = 0;
        Bind_1408EE2A0(&entry, Function_140B76950);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_16_1408F9510);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Draw debug text. origin, text, depthTest, duration.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DebugDrawText";
        entry.m_pszFunction = "NDebugOverlay::Text";
        entry.m_nFlags = 0;
        Bind_1408EE450(&entry, Function_140B769C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_17_1408F94A0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if the given hit is a critical hit";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsCriticalHit";
        entry.m_pszFunction = "Script_IsCriticalHit";
        entry.m_nFlags = 0;
        Bind_1408EE550(&entry, Function_140C61D20);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_18_140C85F20);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if the given hitbox is a Rodeo hit box.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsRodeoHitBox";
        entry.m_pszFunction = "Script_IsRodeoHitBox";
        entry.m_nFlags = 0;
        Bind_1408ECA00(&entry, Function_140C61D30);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_19_140C85E10);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if the given entity is the size of a human.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsHumanSized";
        entry.m_pszFunction = "Script_IsHumanSized";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Function_140C61DD0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_20_140C85DA0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "asset";
        entry.m_pszArgTypes = "table<string, string> kvPairs, string keyName";
        entry.m_pszScriptName = "GetKeyValueAsAsset";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetKeyValueAsAsset )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_21_1408EE670);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "DeathField_IsActive";
        entry.m_pszFunction = "DeathField_IsActive";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_22_140C85D40);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "float time";
        entry.m_pszScriptName = "DeathField_GetRadiusForTime";
        entry.m_pszFunction = "DeathField_GetRadiusForTime";
        entry.m_nFlags = 0;
        Bind_14069B800(&entry, Function_140C42E60);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_23_140C85C90);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "DeathField_GetRadiusForNow";
        entry.m_pszFunction = "DeathField_GetRadiusForNow";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_24_140C85BF0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "vector point";
        entry.m_pszScriptName = "DeathField_PointDistanceFromFrontier";
        entry.m_pszFunction = "DeathField_PointDistanceFromFrontier";
        entry.m_nFlags = 0;
        Bind_1408EE730(&entry, Function_140C42EF0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_25_140C85B00);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Retrieves an entity (or null) based off an encoded ehandle.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "entity";
        entry.m_pszArgTypes = "int eHandle";
        entry.m_pszScriptName = "GetEntityFromEncodedEHandle";
        entry.m_pszFunction = "Script_GetEntityFromEncodedEHandle";
        entry.m_nFlags = 0;
        Bind_140699850(&entry, Function_140C47240);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_26_140C85A50);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "ZiplineStationSpots ornull";
        entry.m_pszArgTypes = "entity ziplineProjectile, entity hitEntity, vector hitNormal, vector beginStationOrigin, vector beginStationAngles";
        entry.m_pszScriptName = "Zipline_FindZiplineStationSpotsForProjectile";
        entry.m_pszFunction = "SHARED_SCRIPT( Zipline_FindZiplineStationSpotsForProjectile_Script )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_27_140C7DD70);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if you are allowed to attach ziplines to the given entity";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsAllowedToAttachZiplines";
        entry.m_pszFunction = "Script_IsAllowedToAttachZiplines";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Function_140C61DE0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_28_140C859E0);
        Register_141056040(vm, &entry, false);
    }
    Register_140C01EE0(vm);
    {
        static Entry entry;
        entry.m_pszDescription = "Tries to put an entity into a position not in solid, given a desired 'end' position. Returns true if successful. If you don't have a safeStartingLocationForEntity, just set it the same as the end position. PutEntityInSafeSpot( entity, referenceEnt, movingGroundEnt, safeStartingLocationForEntity, positionAtEndOfAnimationForEntity )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PutEntityInSafeSpot";
        entry.m_pszFunction = "PutEntityInSafeSpot";
        entry.m_nFlags = 0;
        Bind_1408EE7E0(&entry, Function_140C6FF30);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_30_140C85910);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Trys to put entity in a safe spot while overriding the hull size to test with";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "entity testEnt, entity referenceEnt, entity movingGroundEnt, vector safeStartingLocationForEntity, vector positionAtEndOfAnimationForEntity, vector mins, vector maxs";
        entry.m_pszScriptName = "PutEntityInSafeSpot_Hullsize";
        entry.m_pszFunction = "PutEntityInSafeSpot_Hullsize";
        entry.m_nFlags = 0;
        Bind_1408EE900(&entry, Function_140C70B80);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_31_140C85820);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Tries to put an entity into a position not in solid, given a desired 'end' position. Returns true if successful. If you don't have a safeStartingLocationForEntity, just set it the same as the end position. PutEntityInSafeSpot( entity, referenceEnt, movingGroundEnt, safeStartingLocationForEntity, positionAtEndOfAnimationForEntity )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PutPlayerInSafeSpot";
        entry.m_pszFunction = "PutPlayerInSafeSpot_Script";
        entry.m_nFlags = 0;
        Bind_1408EE7E0(&entry, Function_140C71010);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_32_140C85750);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Tries to put a player vehicle in a safe position";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "entity vehicle, entity referenceEnt, entity movingGroundEnt, vector safeStartingLocationForEntity, vector positionAtEndOfAnimationForEntity";
        entry.m_pszScriptName = "PutPlayerVehicleInSafeSpot";
        entry.m_pszFunction = "PutPlayerVehicleInSafeSpot_Script";
        entry.m_nFlags = 0;
        Bind_1408EE7E0(&entry, Function_140C70C50);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_33_140C85680);
        Register_141056040(vm, &entry, false);
    }
    RegisterConstant_1410572A0(vm, "BS_NOT_BLEEDING_OUT", 0);
    RegisterConstant_1410572A0(vm, "BS_ENTERING_BLEEDOUT", 1);
    RegisterConstant_1410572A0(vm, "BS_BLEEDING_OUT", 2);
    RegisterConstant_1410572A0(vm, "BS_EXITING_BLEEDOUT", 3);
    {
        static Entry entry;
        entry.m_pszDescription = "Tells the specified entity to spawn. Should only be called once per entity.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".e";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool success";
        entry.m_pszArgTypes = "entity";
        entry.m_pszScriptName = "DispatchSpawn";
        entry.m_pszFunction = "Script_DoDispatchSpawn";
        entry.m_nReturnType = 6;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_38_140C7DDB0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "#EntFire:Queues an entity i/o event";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DoEntFire";
        entry.m_pszFunction = "DoEntFire";
        entry.m_nFlags = 0;
        Bind_140C7DDF0(&entry, Function_140C465D0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_39_140C855A0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "@";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "EntFireNow";
        entry.m_pszFunction = "DoEntFireNow";
        entry.m_nFlags = 0;
        Bind_140C7DF40(&entry, Function_140C46620);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_40_140C854E0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Queues an entity i/o event. First parameter is an entity instance.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "EntFireByHandle";
        entry.m_pszFunction = "DoEntFireByInstanceHandle";
        entry.m_nFlags = 0;
        Bind_140C7E060(&entry, Function_140C46BB0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_41_140C853F0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "@";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "EntFireByHandleNow";
        entry.m_pszFunction = "DoEntFireByInstanceHandleNow";
        entry.m_nFlags = 0;
        Bind_140C7E1B0(&entry, Function_140C46C50);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_42_140C852F0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Create a physics prop";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CreateProp";
        entry.m_pszFunction = "CreateProp";
        entry.m_nFlags = 0;
        Bind_140C7E2D0(&entry, Function_140C46C90);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_43_140C85270);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Records achievement event or progress";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "RecordAchievementEvent";
        entry.m_pszFunction = "DoRecordAchievementEvent";
        entry.m_nFlags = 0;
        Bind_1407A6960(&entry, Function_140C46D80);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_44_140C85210);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Create a sound event that AI can respond to.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "int soundFlags, int contextFlags, vector pos, float radius, float duration";
        entry.m_pszScriptName = "EmitAISound";
        entry.m_pszFunction = "EmitAISound";
        entry.m_nFlags = 0;
        Bind_140C7E3D0(&entry, Function_140C46E90);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_45_140C85150);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Create a sound event that AI can respond to, specifying the owner of the sound.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity ownerEnt, int soundFlags, int contextFlags, vector pos, float radius, float duration";
        entry.m_pszScriptName = "EmitAISoundWithOwner";
        entry.m_pszFunction = "EmitAISoundWithOwner";
        entry.m_nFlags = 0;
        Bind_140C7E4F0(&entry, Function_140C46ED0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_46_140C85060);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Create a sound event that AI can respond to, specifying who the sound should target.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity targetEnt, int soundFlags, int contextFlags, vector pos, float radius, float duration";
        entry.m_pszScriptName = "EmitAISoundToTarget";
        entry.m_pszFunction = "EmitAISoundToTarget";
        entry.m_nFlags = 0;
        Bind_140C7E4F0(&entry, Function_140C46F10);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_47_140C84F70);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Create a sound event that AI can respond to, specifying who the sound should target, and the owner of the sound.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity ownerEnt, entity targetEnt, int soundFlags, int contextFlags, vector pos, float radius, float duration";
        entry.m_pszScriptName = "EmitAISoundWithOwnerToTarget";
        entry.m_pszFunction = "EmitAISoundWithOwnerToTarget";
        entry.m_nFlags = 0;
        Bind_140C7E640(&entry, Function_140C46F50);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_48_140C84E50);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "@";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ServiceEventQueue";
        entry.m_pszFunction = "ServiceEventQueue";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_49_140C84D50);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "True if the 'fast_iteration' convar is enabled.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsFastIterationEnabled";
        entry.m_pszFunction = "ScriptIsFastIterationEnabled";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_50_140C84D00);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Set the level of an audio ducking channel";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetDucking";
        entry.m_pszFunction = "SetDucking";
        entry.m_nFlags = 0;
        Bind_140C7E7C0(&entry, Function_140C46F90);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_51_140C84C90);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all players, even ones who are connecting";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetConnectingAndConnectedPlayerArray";
        entry.m_pszFunction = "ScriptGetConnectingAndConnectedPlayerArray";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_52_140C7E890);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets a count of the number of clients who are connecting or reserved but do not yet have an entity.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetPendingClientsCount";
        entry.m_pszFunction = "GetPendingClientsCount";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_53_140C84BF0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Print a message in center of screen for all clients";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CenterPrintAll";
        entry.m_pszFunction = "Script_CenterPrintAll";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Function_140C5B1E0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_54_140C84BA0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the index of the given impact effect table.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetImpactEffectTable";
        entry.m_pszFunction = "ScriptGetImpactEffectTable";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Function_140C460C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_55_140C84AE0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Calculate weapon damage for attacker and victim at given distance";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CalcWeaponDamage";
        entry.m_pszFunction = "ScriptCalcWeaponDamage";
        entry.m_nFlags = 0;
        Bind_140C7E9F0(&entry, Function_140C5DBC0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_56_140C849A0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "int loadoutIndex";
        entry.m_pszScriptName = "SetBTLoadoutUnlocked";
        entry.m_pszFunction = "Script_SetBTLoadoutUnlocked";
        entry.m_nFlags = 0;
        Bind_140698290(&entry, Function_140C61A10);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_57_140C84900);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "int unlockBits";
        entry.m_pszScriptName = "SetBTLoadoutsUnlockedBitfield";
        entry.m_pszFunction = "Script_SetBTLoadoutsUnlockedBitfield";
        entry.m_nFlags = 0;
        Bind_140698290(&entry, Function_140C61A60);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_58_140C84870);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetBTLoadoutsUnlockedBitfield";
        entry.m_pszFunction = "Script_GetBTLoadoutsUnlockedBitfield";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_59_140C847D0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Rebinds script callbacks";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ReloadScriptCallbacks";
        entry.m_pszFunction = "ReloadServerScriptCallbacks";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_60_140C84750);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "int loadoutIndex";
        entry.m_pszScriptName = "IsBTLoadoutUnlocked";
        entry.m_pszFunction = "Script_IsBTLoadoutUnlocked";
        entry.m_nFlags = 0;
        Bind_140698220(&entry, Function_140C61D00);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_61_140C846D0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if replays are enabled in code.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Replay_IsEnabled";
        entry.m_pszFunction = "Script_Replay_IsEnabled";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_62_140C84670);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get health/maxhealth";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetHealthFrac";
        entry.m_pszFunction = "GetHealthFrac";
        entry.m_nFlags = 0;
        Bind_1408EEB40(&entry, Function_140C5B180);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_63_140C84580);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all players";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetPlayerArray";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArray )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_64_140C7EB10);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetPlayerArrayOfTeam";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_65_140C7EBF0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetPlayerArrayOfEnemies";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_66_140C7ED20);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetPlayerArray_Alive";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArray_Alive )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_67_140C7EE60);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetPlayerArrayOfTeam_Alive";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_Alive )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_68_140C7EF60);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetPlayerArrayOfEnemies_Alive";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_Alive )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_69_140C7F0A0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetPlayerArray_Pilots";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArray_Pilots )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_70_140C7F1F0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetPlayerArrayOfTeam_Pilots";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_Pilots )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_71_140C7F310);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetPlayerArrayOfEnemies_Pilots";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_Pilots )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_72_140C7F470);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetPlayerArray_AlivePilots";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArray_AlivePilots )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_73_140C7F5D0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetPlayerArrayOfTeam_AlivePilots";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_AlivePilots )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_74_140C7F6F0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetPlayerArrayOfEnemies_AlivePilots";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_AlivePilots )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_75_140C7F860);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetPlayerDecoyArray";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerDecoyArray )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_76_140C7F9D0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "vector pos, float distToCheck, bool traceToPos, bool sortByDistToPos";
        entry.m_pszScriptName = "GetSurvivalLootNearbyPos";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSurvivalLootNearbyPos )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_77_140C7FAE0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "entity player, float distToCheck, bool traceToPlayer, bool sortByDistToPlayer";
        entry.m_pszScriptName = "GetSurvivalLootNearbyPlayer";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSurvivalLootNearbyPlayer )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_78_140C7FB70);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all titans";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetTitanArray";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetTitanArray )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_79_140C7FC40);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetTitanArrayOfTeam";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetTitanArrayOfTeam )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_80_140C7FD60);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetTitanArrayOfEnemies";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetTitanArrayOfEnemies )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_81_140C7FDD0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all titan souls";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetTitanSoulArray";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetTitanSoulArray )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_82_140C7FE40);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetTitanCountForTeam";
        entry.m_pszFunction = "Script_GetTitanCountForTeam";
        entry.m_nFlags = 0;
        Bind_140698D50(&entry, Function_140C5B910);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_83_140C844D0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all players by class, team, within dist. team -1 for any team, 'any' for any class, otherwise 'titan' or 'pilot', -1 for any dist";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        entry.m_pszScriptName = "GetPlayerArrayEx";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetPlayerArrayEx )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_84_140C7FF80);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the size of a team";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetMaxTeamPlayers";
        entry.m_pszFunction = "Script_GetMaxTeamPlayers";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_85_140C84430);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the number of players in a team";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetTeamPlayerCount";
        entry.m_pszFunction = "GetTeamPlayerCount";
        entry.m_nFlags = 0;
        Bind_140698D50(&entry, Function_140C5B9D0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_86_140C84360);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "entity ent";
        entry.m_pszScriptName = "GetSurfacePropForEntity";
        entry.m_pszFunction = "GetSurfacePropForEntity";
        entry.m_nFlags = 0;
        Bind_1407A3AD0(&entry, Function_140C619A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_87_140C842B0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Find and returns the entity with the given entity index.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetEntByIndex";
        entry.m_pszFunction = "ScriptGetEntByIndex";
        entry.m_nFlags = 0;
        Bind_140699850(&entry, Function_140C45AF0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_88_140C84240);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all NPCs";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetNPCArray";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArray )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_89_140C7FFC0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetNPCArrayOfTeam";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayOfTeam )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_90_140C80100);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_pszScriptName = "GetNPCArrayOfEnemies";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayOfEnemies )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_91_140C80160);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all NPCs by class, team, within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        entry.m_pszScriptName = "GetNPCArrayEx";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayEx )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_92_140C801C0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all NPCs by class, team, and subclass (array), within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist, array< int > subclasses";
        entry.m_pszScriptName = "GetNPCArrayWithSubclassEx";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayWithSubclassEx )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_93_140C80200);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all NPCs of class";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string classname";
        entry.m_pszScriptName = "GetNPCArrayByClass";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayByClass )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_94_140C80240);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all NPCs of class and subclass";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string classname, array< int > subclasses";
        entry.m_pszScriptName = "GetNPCArrayByClassAndSubclass";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetNPCArrayByClassAndSubclass )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_95_140C80280);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all projectiles";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetProjectileArray";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetProjectileArray )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_96_140C802C0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of all projectiles by class, team, within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        entry.m_pszScriptName = "GetProjectileArrayEx";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetProjectileArrayEx )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_97_140C80400);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Check if player is safe from NPCs";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsPlayerSafeFromNPCs";
        entry.m_pszFunction = "IsPlayerSafeFromNPCs";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Function_140C5D730);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_98_140C841D0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Check if player would safe from projectiles at a given position";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsPlayerSafeFromProjectiles";
        entry.m_pszFunction = "IsPlayerSafeFromProjectiles";
        entry.m_nFlags = 0;
        Bind_140C80440(&entry, Function_140C5D880);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_99_140C84150);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns the best window hint. Start position, clearance radius, clearance height, direction, distance, gravity, search margin, ignore ent";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetWindowHint";
        entry.m_pszFunction = "Script_GetWindowHint";
        entry.m_nFlags = 0;
        Bind_1408F0560(&entry, Function_140F95DE0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_100_140C84040);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if building cube maps.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "BuildingCubeMaps";
        entry.m_pszFunction = "Script_BuildingCubeMaps";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_101_1408F7FF0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns value of IsTestMap from the level's script list .rson file";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsTestMap";
        entry.m_pszFunction = "Script_IsTestMap";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_102_140C83FA0);
        Register_141056040(vm, &entry, false);
    }
    RegisterConstant_1410572A0(vm, "FFADE_IN", 1);
    RegisterConstant_1410572A0(vm, "FFADE_OUT", 2);
    RegisterConstant_1410572A0(vm, "FFADE_INOUT", 3);
    RegisterConstant_1410572A0(vm, "FFADE_MODULATE", 4);
    RegisterConstant_1410572A0(vm, "FFADE_STAYOUT", 8);
    RegisterConstant_1410572A0(vm, "FFADE_PURGE", 16);
    RegisterConstant_1410572A0(vm, "FFADE_NOT_IN_REPLAY", 32);
    {
        static Entry entry;
        entry.m_pszDescription = "Given (player, r, g, b, a, fadeTime, fadeHold, FFADE_ flags), fade the player's screen.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ScreenFade";
        entry.m_pszFunction = "ScriptScreenFade";
        entry.m_nFlags = 0;
        Bind_1408F0710(&entry, Function_140C618A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_110_140C83E70);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns list of files in scripts/model_viewer_list.txt, which is written by reRun";
        entry.m_pszReturnType = "array< asset >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetModelViewerList";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetModelViewerList )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_111_1408F08C0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Play a first-person animation with the grapple (for when it attaches to something).";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PlayGrappleAttachedAnimation";
        entry.m_pszFunction = "ScriptPlayGrappleAttachedAnimation";
        entry.m_nFlags = 0;
        Bind_14070AFD0(&entry, Function_140F9CB50);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_112_140C83E00);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
}
