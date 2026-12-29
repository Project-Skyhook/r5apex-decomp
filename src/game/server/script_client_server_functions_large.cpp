// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of client/server-shared VScript functions.
#include "tier0/platform.h"

namespace ClientVScript
{
struct Arguments
{
    byte data[0x20];
    void Clear();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags;
    byte optional;
    int paramCount;
    const char* signature;
    int code;
    int type;
    Arguments args;
    void (*callback)();
    Entry();
    ~Entry();
};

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
        entry.help = "Returns true if currently in prediction mode";
        entry.args.Clear();
        entry.type = 6;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "InPrediction";
        entry.native = "InPrediction";
        entry.paramCount = 0;
        entry.callback = Function_0_1407AD660;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if in prediction mode and this is the first time the command is being predicted";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsFirstTimePredicted";
        entry.native = "IsFirstTimePredicted";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_1_1407AD660;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get the name of the map.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetMapName";
        entry.native = "Script_GetMapName_ScriptCmd";
        entry.paramCount = 0;
        entry.type = 34;
        entry.callback = Function_2_140C86670;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get the current server time";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Time";
        entry.native = "Time";
        entry.paramCount = 0;
        entry.type = 1;
        entry.callback = Function_3_140C865D0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get the time spent on the last frame";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "FrameTime";
        entry.native = "FrameTime";
        entry.paramCount = 0;
        entry.type = 1;
        entry.callback = Function_4_140C86530;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get the time between each tick";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IntervalPerTick";
        entry.native = "IntervalPerTick";
        entry.paramCount = 0;
        entry.type = 1;
        entry.callback = Function_5_140C86490;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Precache a weapon.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "string weaponFile";
        entry.name = "PrecacheWeapon";
        entry.native = "PrecacheWeapon";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Function_140C45F50);
        entry.callback = Function_6_140C86400;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Precache a model.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "asset modelFile";
        entry.name = "PrecacheModel";
        entry.native = "ScriptPrecacheModel";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Function_140C45FA0);
        entry.callback = Function_7_140C86370;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Precache a material.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "asset";
        entry.name = "PrecacheMaterial";
        entry.native = "ScriptPrecacheMaterial";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Function_140C45FF0);
        entry.callback = Function_8_140C862F0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetModelIndex";
        entry.native = "ScriptGetModelIndex";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Function_140C46040);
        entry.callback = Function_9_140C86230;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "True if script should send stats to devnet.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ShouldSendDevStats";
        entry.native = "ScriptShouldSendDevStats";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_10_1408F9B10;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Precache an impact effect table.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "string tableName";
        entry.name = "PrecacheImpactEffectTable";
        entry.native = "ScriptPrecacheImpactEffectTable";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Function_140C46070);
        entry.callback = Function_11_140C86150;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "float posX, float posY, string text";
        entry.name = "DebugScreenText";
        entry.native = "Script_DebugScreenText";
        entry.paramCount = 0;
        Bind_1408EDDA0(&entry, Function_140C61C40);
        entry.callback = Function_12_140C860B0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "float posX, float posY, string text, vector rgb";
        entry.name = "DebugScreenTextWithColor";
        entry.native = "Script_DebugScreenTextWithColor";
        entry.paramCount = 0;
        Bind_1408EDE70(&entry, Function_140C61C70);
        entry.callback = Function_13_140C86020;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Draw a debug overlay box. origin, mins, maxs, r, g, b, a, duration";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DebugDrawBox";
        entry.native = "ScriptDebugDrawBox";
        entry.paramCount = 0;
        Bind_1408EDF70(&entry, Function_1408CED10);
        entry.callback = Function_14_1408F96E0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Draw a debug overlay line. start, end, r, g, b, drawThroughWorld, duration";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DebugDrawLine";
        entry.native = "ScriptDebugDrawLine";
        entry.paramCount = 0;
        Bind_1408EE120(&entry, Function_1408CED60);
        entry.callback = Function_15_1408F9610;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Draw a debug overlay line with alpha. start, end, r, g, b, drawThroughWorld, duration";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DebugDrawLineAlpha";
        entry.native = "NDebugOverlay::AddLineOverlayAlpha";
        entry.paramCount = 0;
        Bind_1408EE2A0(&entry, Function_140B76950);
        entry.callback = Function_16_1408F9510;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Draw debug text. origin, text, depthTest, duration.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DebugDrawText";
        entry.native = "NDebugOverlay::Text";
        entry.paramCount = 0;
        Bind_1408EE450(&entry, Function_140B769C0);
        entry.callback = Function_17_1408F94A0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if the given hit is a critical hit";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsCriticalHit";
        entry.native = "Script_IsCriticalHit";
        entry.paramCount = 0;
        Bind_1408EE550(&entry, Function_140C61D20);
        entry.callback = Function_18_140C85F20;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if the given hitbox is a Rodeo hit box.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsRodeoHitBox";
        entry.native = "Script_IsRodeoHitBox";
        entry.paramCount = 0;
        Bind_1408ECA00(&entry, Function_140C61D30);
        entry.callback = Function_19_140C85E10;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if the given entity is the size of a human.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsHumanSized";
        entry.native = "Script_IsHumanSized";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Function_140C61DD0);
        entry.callback = Function_20_140C85DA0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "asset";
        entry.params = "table<string, string> kvPairs, string keyName";
        entry.name = "GetKeyValueAsAsset";
        entry.native = "SHARED_SCRIPT( Script_GetKeyValueAsAsset )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_21_1408EE670;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "";
        entry.name = "DeathField_IsActive";
        entry.native = "DeathField_IsActive";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_22_140C85D40;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "float time";
        entry.name = "DeathField_GetRadiusForTime";
        entry.native = "DeathField_GetRadiusForTime";
        entry.paramCount = 0;
        Bind_14069B800(&entry, Function_140C42E60);
        entry.callback = Function_23_140C85C90;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "";
        entry.name = "DeathField_GetRadiusForNow";
        entry.native = "DeathField_GetRadiusForNow";
        entry.paramCount = 0;
        entry.type = 1;
        entry.callback = Function_24_140C85BF0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "vector point";
        entry.name = "DeathField_PointDistanceFromFrontier";
        entry.native = "DeathField_PointDistanceFromFrontier";
        entry.paramCount = 0;
        Bind_1408EE730(&entry, Function_140C42EF0);
        entry.callback = Function_25_140C85B00;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Retrieves an entity (or null) based off an encoded ehandle.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "entity";
        entry.params = "int eHandle";
        entry.name = "GetEntityFromEncodedEHandle";
        entry.native = "Script_GetEntityFromEncodedEHandle";
        entry.paramCount = 0;
        Bind_140699850(&entry, Function_140C47240);
        entry.callback = Function_26_140C85A50;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "ZiplineStationSpots ornull";
        entry.params = "entity ziplineProjectile, entity hitEntity, vector hitNormal, vector beginStationOrigin, vector beginStationAngles";
        entry.name = "Zipline_FindZiplineStationSpotsForProjectile";
        entry.native = "SHARED_SCRIPT( Zipline_FindZiplineStationSpotsForProjectile_Script )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_27_140C7DD70;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Returns true if you are allowed to attach ziplines to the given entity";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsAllowedToAttachZiplines";
        entry.native = "Script_IsAllowedToAttachZiplines";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Function_140C61DE0);
        entry.callback = Function_28_140C859E0;
        Register_141056040(vm, &entry, false);
    }
    Register_140C01EE0(vm);
    {
        static Entry entry;
        entry.help = "Tries to put an entity into a position not in solid, given a desired 'end' position. Returns true if successful. If you don't have a safeStartingLocationForEntity, just set it the same as the end position. PutEntityInSafeSpot( entity, referenceEnt, movingGroundEnt, safeStartingLocationForEntity, positionAtEndOfAnimationForEntity )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PutEntityInSafeSpot";
        entry.native = "PutEntityInSafeSpot";
        entry.paramCount = 0;
        Bind_1408EE7E0(&entry, Function_140C6FF30);
        entry.callback = Function_30_140C85910;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Trys to put entity in a safe spot while overriding the hull size to test with";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "entity testEnt, entity referenceEnt, entity movingGroundEnt, vector safeStartingLocationForEntity, vector positionAtEndOfAnimationForEntity, vector mins, vector maxs";
        entry.name = "PutEntityInSafeSpot_Hullsize";
        entry.native = "PutEntityInSafeSpot_Hullsize";
        entry.paramCount = 0;
        Bind_1408EE900(&entry, Function_140C70B80);
        entry.callback = Function_31_140C85820;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Tries to put an entity into a position not in solid, given a desired 'end' position. Returns true if successful. If you don't have a safeStartingLocationForEntity, just set it the same as the end position. PutEntityInSafeSpot( entity, referenceEnt, movingGroundEnt, safeStartingLocationForEntity, positionAtEndOfAnimationForEntity )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PutPlayerInSafeSpot";
        entry.native = "PutPlayerInSafeSpot_Script";
        entry.paramCount = 0;
        Bind_1408EE7E0(&entry, Function_140C71010);
        entry.callback = Function_32_140C85750;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Tries to put a player vehicle in a safe position";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "entity vehicle, entity referenceEnt, entity movingGroundEnt, vector safeStartingLocationForEntity, vector positionAtEndOfAnimationForEntity";
        entry.name = "PutPlayerVehicleInSafeSpot";
        entry.native = "PutPlayerVehicleInSafeSpot_Script";
        entry.paramCount = 0;
        Bind_1408EE7E0(&entry, Function_140C70C50);
        entry.callback = Function_33_140C85680;
        Register_141056040(vm, &entry, false);
    }
    RegisterConstant_1410572A0(vm, "BS_NOT_BLEEDING_OUT", 0);
    RegisterConstant_1410572A0(vm, "BS_ENTERING_BLEEDOUT", 1);
    RegisterConstant_1410572A0(vm, "BS_BLEEDING_OUT", 2);
    RegisterConstant_1410572A0(vm, "BS_EXITING_BLEEDOUT", 3);
    {
        static Entry entry;
        entry.help = "Tells the specified entity to spawn. Should only be called once per entity.";
        entry.args.Clear();
        entry.signature = ".e";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool success";
        entry.params = "entity";
        entry.name = "DispatchSpawn";
        entry.native = "Script_DoDispatchSpawn";
        entry.type = 6;
        entry.paramCount = 0;
        entry.callback = Function_38_140C7DDB0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "#EntFire:Queues an entity i/o event";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DoEntFire";
        entry.native = "DoEntFire";
        entry.paramCount = 0;
        Bind_140C7DDF0(&entry, Function_140C465D0);
        entry.callback = Function_39_140C855A0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "@";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "EntFireNow";
        entry.native = "DoEntFireNow";
        entry.paramCount = 0;
        Bind_140C7DF40(&entry, Function_140C46620);
        entry.callback = Function_40_140C854E0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Queues an entity i/o event. First parameter is an entity instance.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "EntFireByHandle";
        entry.native = "DoEntFireByInstanceHandle";
        entry.paramCount = 0;
        Bind_140C7E060(&entry, Function_140C46BB0);
        entry.callback = Function_41_140C853F0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "@";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "EntFireByHandleNow";
        entry.native = "DoEntFireByInstanceHandleNow";
        entry.paramCount = 0;
        Bind_140C7E1B0(&entry, Function_140C46C50);
        entry.callback = Function_42_140C852F0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Create a physics prop";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CreateProp";
        entry.native = "CreateProp";
        entry.paramCount = 0;
        Bind_140C7E2D0(&entry, Function_140C46C90);
        entry.callback = Function_43_140C85270;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Records achievement event or progress";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "RecordAchievementEvent";
        entry.native = "DoRecordAchievementEvent";
        entry.paramCount = 0;
        Bind_1407A6960(&entry, Function_140C46D80);
        entry.callback = Function_44_140C85210;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Create a sound event that AI can respond to.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "int soundFlags, int contextFlags, vector pos, float radius, float duration";
        entry.name = "EmitAISound";
        entry.native = "EmitAISound";
        entry.paramCount = 0;
        Bind_140C7E3D0(&entry, Function_140C46E90);
        entry.callback = Function_45_140C85150;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Create a sound event that AI can respond to, specifying the owner of the sound.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity ownerEnt, int soundFlags, int contextFlags, vector pos, float radius, float duration";
        entry.name = "EmitAISoundWithOwner";
        entry.native = "EmitAISoundWithOwner";
        entry.paramCount = 0;
        Bind_140C7E4F0(&entry, Function_140C46ED0);
        entry.callback = Function_46_140C85060;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Create a sound event that AI can respond to, specifying who the sound should target.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity targetEnt, int soundFlags, int contextFlags, vector pos, float radius, float duration";
        entry.name = "EmitAISoundToTarget";
        entry.native = "EmitAISoundToTarget";
        entry.paramCount = 0;
        Bind_140C7E4F0(&entry, Function_140C46F10);
        entry.callback = Function_47_140C84F70;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Create a sound event that AI can respond to, specifying who the sound should target, and the owner of the sound.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity ownerEnt, entity targetEnt, int soundFlags, int contextFlags, vector pos, float radius, float duration";
        entry.name = "EmitAISoundWithOwnerToTarget";
        entry.native = "EmitAISoundWithOwnerToTarget";
        entry.paramCount = 0;
        Bind_140C7E640(&entry, Function_140C46F50);
        entry.callback = Function_48_140C84E50;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "@";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ServiceEventQueue";
        entry.native = "ServiceEventQueue";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_49_140C84D50;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "True if the 'fast_iteration' convar is enabled.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsFastIterationEnabled";
        entry.native = "ScriptIsFastIterationEnabled";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_50_140C84D00;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Set the level of an audio ducking channel";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetDucking";
        entry.native = "SetDucking";
        entry.paramCount = 0;
        Bind_140C7E7C0(&entry, Function_140C46F90);
        entry.callback = Function_51_140C84C90;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get array of all players, even ones who are connecting";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetConnectingAndConnectedPlayerArray";
        entry.native = "ScriptGetConnectingAndConnectedPlayerArray";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_52_140C7E890;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Gets a count of the number of clients who are connecting or reserved but do not yet have an entity.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetPendingClientsCount";
        entry.native = "GetPendingClientsCount";
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Function_53_140C84BF0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Print a message in center of screen for all clients";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CenterPrintAll";
        entry.native = "Script_CenterPrintAll";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Function_140C5B1E0);
        entry.callback = Function_54_140C84BA0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get the index of the given impact effect table.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetImpactEffectTable";
        entry.native = "ScriptGetImpactEffectTable";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Function_140C460C0);
        entry.callback = Function_55_140C84AE0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Calculate weapon damage for attacker and victim at given distance";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CalcWeaponDamage";
        entry.native = "ScriptCalcWeaponDamage";
        entry.paramCount = 0;
        Bind_140C7E9F0(&entry, Function_140C5DBC0);
        entry.callback = Function_56_140C849A0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "int loadoutIndex";
        entry.name = "SetBTLoadoutUnlocked";
        entry.native = "Script_SetBTLoadoutUnlocked";
        entry.paramCount = 0;
        Bind_140698290(&entry, Function_140C61A10);
        entry.callback = Function_57_140C84900;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "int unlockBits";
        entry.name = "SetBTLoadoutsUnlockedBitfield";
        entry.native = "Script_SetBTLoadoutsUnlockedBitfield";
        entry.paramCount = 0;
        Bind_140698290(&entry, Function_140C61A60);
        entry.callback = Function_58_140C84870;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "";
        entry.name = "GetBTLoadoutsUnlockedBitfield";
        entry.native = "Script_GetBTLoadoutsUnlockedBitfield";
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Function_59_140C847D0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Rebinds script callbacks";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ReloadScriptCallbacks";
        entry.native = "ReloadServerScriptCallbacks";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_60_140C84750;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "int loadoutIndex";
        entry.name = "IsBTLoadoutUnlocked";
        entry.native = "Script_IsBTLoadoutUnlocked";
        entry.paramCount = 0;
        Bind_140698220(&entry, Function_140C61D00);
        entry.callback = Function_61_140C846D0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if replays are enabled in code.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Replay_IsEnabled";
        entry.native = "Script_Replay_IsEnabled";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_62_140C84670;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get health/maxhealth";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetHealthFrac";
        entry.native = "GetHealthFrac";
        entry.paramCount = 0;
        Bind_1408EEB40(&entry, Function_140C5B180);
        entry.callback = Function_63_140C84580;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get array of all players";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetPlayerArray";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArray )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_64_140C7EB10;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetPlayerArrayOfTeam";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_65_140C7EBF0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetPlayerArrayOfEnemies";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_66_140C7ED20;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetPlayerArray_Alive";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArray_Alive )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_67_140C7EE60;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetPlayerArrayOfTeam_Alive";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_Alive )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_68_140C7EF60;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetPlayerArrayOfEnemies_Alive";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_Alive )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_69_140C7F0A0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetPlayerArray_Pilots";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArray_Pilots )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_70_140C7F1F0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetPlayerArrayOfTeam_Pilots";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_Pilots )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_71_140C7F310;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetPlayerArrayOfEnemies_Pilots";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_Pilots )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_72_140C7F470;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetPlayerArray_AlivePilots";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArray_AlivePilots )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_73_140C7F5D0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetPlayerArrayOfTeam_AlivePilots";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayOfTeam_AlivePilots )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_74_140C7F6F0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetPlayerArrayOfEnemies_AlivePilots";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayOfEnemies_AlivePilots )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_75_140C7F860;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetPlayerDecoyArray";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerDecoyArray )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_76_140C7F9D0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "vector pos, float distToCheck, bool traceToPos, bool sortByDistToPos";
        entry.name = "GetSurvivalLootNearbyPos";
        entry.native = "SHARED_SCRIPT( Script_GetSurvivalLootNearbyPos )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_77_140C7FAE0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "entity player, float distToCheck, bool traceToPlayer, bool sortByDistToPlayer";
        entry.name = "GetSurvivalLootNearbyPlayer";
        entry.native = "SHARED_SCRIPT( Script_GetSurvivalLootNearbyPlayer )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_78_140C7FB70;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of all titans";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetTitanArray";
        entry.native = "SHARED_SCRIPT( Script_GetTitanArray )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_79_140C7FC40;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetTitanArrayOfTeam";
        entry.native = "SHARED_SCRIPT( Script_GetTitanArrayOfTeam )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_80_140C7FD60;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetTitanArrayOfEnemies";
        entry.native = "SHARED_SCRIPT( Script_GetTitanArrayOfEnemies )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_81_140C7FDD0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of all titan souls";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetTitanSoulArray";
        entry.native = "SHARED_SCRIPT( ScriptGetTitanSoulArray )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_82_140C7FE40;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "int team";
        entry.name = "GetTitanCountForTeam";
        entry.native = "Script_GetTitanCountForTeam";
        entry.paramCount = 0;
        Bind_140698D50(&entry, Function_140C5B910);
        entry.callback = Function_83_140C844D0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get array of all players by class, team, within dist. team -1 for any team, 'any' for any class, otherwise 'titan' or 'pilot', -1 for any dist";
        entry.returnType = "array< entity >";
        entry.params = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        entry.name = "GetPlayerArrayEx";
        entry.native = "SHARED_SCRIPT( Script_GetPlayerArrayEx )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_84_140C7FF80;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get the size of a team";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetMaxTeamPlayers";
        entry.native = "Script_GetMaxTeamPlayers";
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Function_85_140C84430;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get the number of players in a team";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetTeamPlayerCount";
        entry.native = "GetTeamPlayerCount";
        entry.paramCount = 0;
        Bind_140698D50(&entry, Function_140C5B9D0);
        entry.callback = Function_86_140C84360;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent";
        entry.name = "GetSurfacePropForEntity";
        entry.native = "GetSurfacePropForEntity";
        entry.paramCount = 0;
        Bind_1407A3AD0(&entry, Function_140C619A0);
        entry.callback = Function_87_140C842B0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Find and returns the entity with the given entity index.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetEntByIndex";
        entry.native = "ScriptGetEntByIndex";
        entry.paramCount = 0;
        Bind_140699850(&entry, Function_140C45AF0);
        entry.callback = Function_88_140C84240;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get array of all NPCs";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetNPCArray";
        entry.native = "SHARED_SCRIPT( ScriptGetNPCArray )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_89_140C7FFC0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetNPCArrayOfTeam";
        entry.native = "SHARED_SCRIPT( ScriptGetNPCArrayOfTeam )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_90_140C80100;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.name = "GetNPCArrayOfEnemies";
        entry.native = "SHARED_SCRIPT( ScriptGetNPCArrayOfEnemies )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_91_140C80160;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of all NPCs by class, team, within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        entry.returnType = "array< entity >";
        entry.params = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        entry.name = "GetNPCArrayEx";
        entry.native = "SHARED_SCRIPT( ScriptGetNPCArrayEx )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_92_140C801C0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of all NPCs by class, team, and subclass (array), within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        entry.returnType = "array< entity >";
        entry.params = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist, array< int > subclasses";
        entry.name = "GetNPCArrayWithSubclassEx";
        entry.native = "SHARED_SCRIPT( ScriptGetNPCArrayWithSubclassEx )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_93_140C80200;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of all NPCs of class";
        entry.returnType = "array< entity >";
        entry.params = "string classname";
        entry.name = "GetNPCArrayByClass";
        entry.native = "SHARED_SCRIPT( ScriptGetNPCArrayByClass )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_94_140C80240;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of all NPCs of class and subclass";
        entry.returnType = "array< entity >";
        entry.params = "string classname, array< int > subclasses";
        entry.name = "GetNPCArrayByClassAndSubclass";
        entry.native = "SHARED_SCRIPT( ScriptGetNPCArrayByClassAndSubclass )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_95_140C80280;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of all projectiles";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetProjectileArray";
        entry.native = "SHARED_SCRIPT( ScriptGetProjectileArray )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_96_140C802C0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of all projectiles by class, team, within dist. team -1 for any team, 'any' for any class, -1 for any dist";
        entry.returnType = "array< entity >";
        entry.params = "string classname, int onSameTeamAsNum, int enemiesOfTeamNum, vector origin, float maxdist";
        entry.name = "GetProjectileArrayEx";
        entry.native = "SHARED_SCRIPT( ScriptGetProjectileArrayEx )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_97_140C80400;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Check if player is safe from NPCs";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsPlayerSafeFromNPCs";
        entry.native = "IsPlayerSafeFromNPCs";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Function_140C5D730);
        entry.callback = Function_98_140C841D0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Check if player would safe from projectiles at a given position";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsPlayerSafeFromProjectiles";
        entry.native = "IsPlayerSafeFromProjectiles";
        entry.paramCount = 0;
        Bind_140C80440(&entry, Function_140C5D880);
        entry.callback = Function_99_140C84150;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns the best window hint. Start position, clearance radius, clearance height, direction, distance, gravity, search margin, ignore ent";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetWindowHint";
        entry.native = "Script_GetWindowHint";
        entry.paramCount = 0;
        Bind_1408F0560(&entry, Function_140F95DE0);
        entry.callback = Function_100_140C84040;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if building cube maps.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "BuildingCubeMaps";
        entry.native = "Script_BuildingCubeMaps";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_101_1408F7FF0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns value of IsTestMap from the level's script list .rson file";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsTestMap";
        entry.native = "Script_IsTestMap";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_102_140C83FA0;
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
        entry.help = "Given (player, r, g, b, a, fadeTime, fadeHold, FFADE_ flags), fade the player's screen.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ScreenFade";
        entry.native = "ScriptScreenFade";
        entry.paramCount = 0;
        Bind_1408F0710(&entry, Function_140C618A0);
        entry.callback = Function_110_140C83E70;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns list of files in scripts/model_viewer_list.txt, which is written by reRun";
        entry.returnType = "array< asset >";
        entry.params = "";
        entry.name = "GetModelViewerList";
        entry.native = "SHARED_SCRIPT( Script_GetModelViewerList )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_111_1408F08C0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Play a first-person animation with the grapple (for when it attaches to something).";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PlayGrappleAttachedAnimation";
        entry.native = "ScriptPlayGrappleAttachedAnimation";
        entry.paramCount = 0;
        Bind_14070AFD0(&entry, Function_140F9CB50);
        entry.callback = Function_112_140C83E00;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
}
