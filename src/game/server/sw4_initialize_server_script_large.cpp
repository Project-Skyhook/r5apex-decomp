// Server initialize server v script.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace ServerVScript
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

struct VM;
struct Context
{
    void* methods;
    VM* vm;
    byte pad[0x60];
    void* entity;
    byte reserved[0x2b8];
    void (*start)();
    void (*end)();
};
struct ServerState
{
    byte reserved[0x10];
    float time;
    byte pad[0x5c];
    int mode;
};
struct Settings
{
    byte reserved[0x6c];
    int enabled;
};

extern "C" bool g_Started_1427B69E4;
extern "C" bool g_Ready_1427B69E6;
extern "C" bool g_Loaded_168590E82;
extern "C" byte g_Data_165C56A00[];
extern "C" void Clear_140E5DE60(void*);
extern "C" int g_Count_14D4ECBA8;
extern "C" int g_Total_14D4ECAEC;
extern "C" int g_Index_14D4ECBAC;
extern "C" ServerState* g_Server_14D4EC368;
extern "C" Settings* g_Settings_142327D88;
extern "C" Context* g_Context_14D4EA680;
extern "C" Context* Create_14105A820();
extern "C" void Initialize_141053D30(Context*, int, float);
extern "C" void Register_140C459F0(Context*);
extern "C" void Configure_14104D850(Context*, VM*);
extern "C" void SetMode_140716360(Context*, int);
extern "C" void AddStruct_141062CB0(VM*, const char*, const char*, void*, void*);
extern "C" void RegisterHash_1410987F0(u64, void(*)());
extern "C" void Destroy_140CBE9B0();
extern "C" void Register_140C44BC0(VM*, int);
extern "C" void Register_141056040(Context*, Entry*, bool);
extern "C" void Constant_1410572A0(Context*, const char*, int);
extern "C" void Start_140D0EB40();
extern "C" void End_140D0EC00();
extern "C" void* g_System_141724338;
extern "C" byte g_Scripts_1427B28E0[];
extern "C" void Load_140E42300(void*, Context*);
extern "C" void FinalizeVM_1410656A0(VM*);
extern "C" void Finalize_141055290(Context*);
extern "C" void Precompile_1410559F0(Context*, const char*);
extern "C" byte Descriptor_1423A29D0[];
extern "C" byte Descriptor_1427BC400[];
extern "C" byte Descriptor_1427C3F70[];
extern "C" byte Descriptor_1427D4840[];
extern "C" byte Descriptor_1427D11C0[];
extern "C" byte Descriptor_1427D6790[];
extern "C" byte Descriptor_142392920[];
extern "C" byte Descriptor_1427BC380[];
extern "C" byte Descriptor_1427D1340[];
extern "C" void Register_140E48370(Context*);
extern "C" void Register_140C713E0();
extern "C" void Register_140C61E50(Context*);
extern "C" void Register_140C671C0(Context*);
extern "C" void Register_140E40530(Context*);
extern "C" void Register_141042340(Context*);
extern "C" void Register_140B71370(Context*);
extern "C" void Register_140C0BB80(Context*);
extern "C" void Register_140C06B20(Context*);
extern "C" void Register_140D0BAF0(Context*);
extern "C" void Register_140E43BD0(VM*);
extern "C" void Register_140E44A80(VM*);
extern "C" void Register_140E45150(VM*);
extern "C" void Bind_1406981B0(Entry*, void(*)());
extern "C" void Method_140E48FF0();
extern "C" void Callback_0_140E645C0();
extern "C" void Bind_140E5DFA0(Entry*, void(*)());
extern "C" void Method_140E45D30();
extern "C" void Callback_1_140E644B0();
extern "C" void Callback_2_140E5E070();
extern "C" void Callback_3_140E5E140();
extern "C" void Callback_4_140E5E180();
extern "C" void Callback_5_140E5E1C0();
extern "C" void Callback_6_140E5E200();
extern "C" void Callback_7_140E5E240();
extern "C" void Callback_8_140E5E280();
extern "C" void Callback_9_140E5E2C0();
extern "C" void Bind_14069A750(Entry*, void(*)());
extern "C" void Method_140E469D0();
extern "C" void Callback_10_140E64450();
extern "C" void Bind_1407A30F0(Entry*, void(*)());
extern "C" void Method_140E46B90();
extern "C" void Callback_11_140E643F0();
extern "C" void Callback_12_140E5E300();
extern "C" void Bind_140E5E490(Entry*, void(*)());
extern "C" void Method_140E47290();
extern "C" void Callback_13_140E64390();
extern "C" void Method_140E47310();
extern "C" void Callback_14_140E64330();
extern "C" void Method_140E47390();
extern "C" void Callback_15_140E642D0();
extern "C" void Callback_16_140E64240();
extern "C" void Bind_140698290(Entry*, void(*)());
extern "C" void Method_140E475B0();
extern "C" void Callback_17_140E641E0();
extern "C" void Bind_140699960(Entry*, void(*)());
extern "C" void Method_140E47630();
extern "C" void Callback_18_140E64160();
extern "C" void Method_140E476F0();
extern "C" void Callback_19_140E640E0();
extern "C" void Bind_140698D50(Entry*, void(*)());
extern "C" void Method_140E47860();
extern "C" void Callback_20_140E64030();
extern "C" void Callback_21_140E5E560();
extern "C" void Callback_22_140E5E6F0();
extern "C" void Bind_140E5E730(Entry*, void(*)());
extern "C" void Method_140E13CA0();
extern "C" void Callback_23_140E63F80();
extern "C" void Method_140E13CD0();
extern "C" void Callback_24_140E63ED0();
extern "C" void Bind_1406993D0(Entry*, void(*)());
extern "C" void Method_140E13CF0();
extern "C" void Callback_25_140E63E70();
extern "C" void Callback_26_140E5E830();
extern "C" void Callback_27_140E5E870();
extern "C" void Callback_28_140E5E8B0();
extern "C" void Callback_29_140E5E8F0();
extern "C" void Callback_30_140E5E930();
extern "C" void Callback_31_140E5E970();
extern "C" void Callback_32_140E63DE0();
extern "C" void Callback_33_140E63D50();
extern "C" void Callback_34_140E63CC0();
extern "C" void Callback_35_140E63C30();
extern "C" void Callback_36_140E63BA0();
extern "C" void Callback_37_140E63B10();
extern "C" void Bind_140A61C80(Entry*, void(*)());
extern "C" void Method_140E19F60();
extern "C" void Callback_38_140E63990();
extern "C" void Callback_39_140E63920();
extern "C" void Bind_140E5E9B0(Entry*, void(*)());
extern "C" void Method_140E1A080();
extern "C" void Callback_40_140E638B0();
extern "C" void Bind_1406997E0(Entry*, void(*)());
extern "C" void Method_140E48510();
extern "C" void Callback_41_140E63850();
extern "C" void Method_140E487B0();
extern "C" void Callback_42_140E637E0();
extern "C" void Method_140E48860();
extern "C" void Callback_43_140E63710();
extern "C" void Bind_140699C20(Entry*, void(*)());
extern "C" void Method_140E487C0();
extern "C" void Callback_44_140E63650();
extern "C" void Method_140E48810();
extern "C" void Callback_45_140E63590();
extern "C" void Callback_46_1407AD660();
extern "C" void Bind_1407A2C40(Entry*, void(*)());
extern "C" void Method_140E46160();
extern "C" void Callback_50_140E63520();
extern "C" void Method_140E46170();
extern "C" void Callback_51_140E634B0();
extern "C" void Method_140E46180();
extern "C" void Callback_52_140E63440();
extern "C" void Method_140E46190();
extern "C" void Callback_53_140E633D0();
extern "C" void Method_140E461A0();
extern "C" void Callback_54_140E63360();
extern "C" void Method_140E46320();
extern "C" void Callback_55_140E632E0();
extern "C" void Method_140E46340();
extern "C" void Callback_56_140E63260();
extern "C" void Method_140E46360();
extern "C" void Callback_57_140E631E0();
extern "C" void Method_140E46380();
extern "C" void Callback_58_140E63160();
extern "C" void Method_140E463A0();
extern "C" void Callback_59_140E630E0();
extern "C" void Method_140E463C0();
extern "C" void Callback_60_140E63060();
extern "C" void Bind_14070AFD0(Entry*, void(*)());
extern "C" void Method_140E49040();
extern "C" void Callback_61_140E62FF0();
extern "C" void Callback_65_1407AEC60();
extern "C" void Callback_70_1407AEC60();
extern "C" void Callback_71_1407AEC60();
extern "C" void Callback_72_1407AEC60();
extern "C" void Bind_140E5EAD0(Entry*, void(*)());
extern "C" void Method_140E48070();
extern "C" void Callback_73_140E62EB0();
extern "C" void Bind_140698FB0(Entry*, void(*)());
extern "C" void Method_140E48140();
extern "C" void Callback_74_140E62E40();
extern "C" void Callback_80_140E62DF0();
extern "C" void Bind_1407A6960(Entry*, void(*)());
extern "C" void Method_140E48160();
extern "C" void Callback_81_140E62D80();
extern "C" void Method_140E48180();
extern "C" void Callback_82_140E62CE0();
extern "C" void Method_140E481D0();
extern "C" void Callback_83_140E62C40();
extern "C" void Bind_140D114F0(Entry*, void(*)());
extern "C" void Method_140E48220();
extern "C" void Callback_84_140E62B80();
extern "C" void Method_140E48280();
extern "C" void Callback_85_140E62AC0();
extern "C" void Method_140E482E0();
extern "C" void Callback_86_140E62A00();
extern "C" void Method_140E48340();
extern "C" void Callback_87_140E62960();
extern "C" void Bind_140698E30(Entry*, void(*)());
extern "C" void Method_140E49290();
extern "C" void Callback_88_140E628F0();
extern "C" void Method_1401B3280();
extern "C" void Callback_89_1407AEC60();
extern "C" void Callback_90_1407AEC60();
extern "C" void Callback_91_140E62890();
extern "C" void Callback_92_1407AEC60();
extern "C" void Callback_93_140E62820();
extern "C" void Bind_140E5ECB0(Entry*, void(*)());
extern "C" void Method_140D49AE0();
extern "C" void Callback_94_140E62630();
extern "C" void Bind_140E5EF50(Entry*, void(*)());
extern "C" void Method_140D49DB0();
extern "C" void Callback_95_140E62580();
extern "C" void Bind_140E5F070(Entry*, void(*)());
extern "C" void Method_140D49C40();
extern "C" void Callback_96_140E62440();
extern "C" void Bind_140E5F250(Entry*, void(*)());
extern "C" void Method_140D49F00();
extern "C" void Callback_97_140E62270();
extern "C" void Bind_140E5F4C0(Entry*, void(*)());
extern "C" void Method_140D4A2F0();
extern "C" void Callback_98_140E621B0();
extern "C" void Bind_140E5F5E0(Entry*, void(*)());
extern "C" void Method_140D4A0E0();
extern "C" void Callback_99_140E62060();
extern "C" void Bind_140699850(Entry*, void(*)());
extern "C" void Method_140E488A0();
extern "C" void Callback_100_140E61FE0();
extern "C" void Callback_101_140E61F70();
extern "C" void Callback_102_140E61EF0();
extern "C" void Method_140E43B20();
extern "C" void Callback_103_140E61E10();
extern "C" void Callback_104_140E5F7C0();
extern "C" void Callback_105_140E5F7C0();
extern "C" void Callback_106_140E5F800();
extern "C" void Callback_107_140E5F800();
extern "C" void Callback_108_140E61D80();
extern "C" void Callback_109_140E61CF0();
extern "C" void Callback_110_140E5F840();
extern "C" void Callback_111_140E5F880();
extern "C" void Callback_112_140E5F8C0();
extern "C" void Callback_113_140E5F900();
extern "C" void Callback_114_140E5FA70();
extern "C" void Callback_115_140E5FAF0();
extern "C" void Bind_140E5FB30(Entry*, void(*)());
extern "C" void Callback_116_1407AEC60();
extern "C" void Bind_140E5FC00(Entry*, void(*)());
extern "C" void Callback_117_1407AEC60();
extern "C" void Callback_118_1407AEC60();
extern "C" void Callback_119_1407AEC60();
extern "C" void Callback_120_1407AEC60();
extern "C" void Bind_140317360(Entry*, void(*)());
extern "C" void Method_1401F9930();
extern "C" void Callback_121_1407AD660();
extern "C" void Callback_122_1407AD660();
extern "C" void Method_1403B4850();
extern "C" void Callback_123_1407AD5D0();
extern "C" void Callback_124_1407AD5D0();
extern "C" void Bind_140699E40(Entry*, void(*)());
extern "C" void Method_1401FF240();
extern "C" void Callback_125_1407AD4F0();
extern "C" void Callback_126_140E5FD20();
extern "C" void Callback_127_140E5FD60();
extern "C" void Callback_128_140E61C70();
extern "C" void Callback_129_140E61BF0();
extern "C" void Method_140E488C0();
extern "C" void Callback_130_140E61B60();
extern "C" void Bind_140E5FDA0(Entry*, void(*)());
extern "C" void Method_140E48910();
extern "C" void Callback_131_140E61AB0();
extern "C" void Callback_132_140E61A20();
extern "C" void Method_140E48AC0();
extern "C" void Callback_133_140E619B0();
extern "C" void Method_140E48AE0();
extern "C" void Callback_134_140E61950();
extern "C" void Callback_135_140E5FEC0();
extern "C" void Bind_14069A050(Entry*, void(*)());
extern "C" void Method_140E48FA0();
extern "C" void Callback_136_140E61870();
extern "C" void Callback_137_140E61810();
extern "C" void Method_140E492C0();
extern "C" void Callback_138_140E61790();
extern "C" void Bind_140E5FF00(Entry*, void(*)());
extern "C" void Method_140D56A80();
extern "C" void Callback_139_140E61730();
extern "C" void Bind_140E5FFD0(Entry*, void(*)());
extern "C" void Method_140E49300();
extern "C" void Callback_140_140E616A0();
extern "C" void Callback_141_1407AEC60();
extern "C" void Method_140B598F0();
extern "C" void Callback_142_140E61640();
extern "C" void Method_140E49250();
extern "C" void Callback_143_140E615D0();
extern "C" void Method_140E49270();
extern "C" void Callback_144_140E61560();
extern "C" void Bind_14069C0E0(Entry*, void(*)());
extern "C" void Method_140FB0380();
extern "C" void Callback_145_140E61500();
extern "C" void Bind_140699C90(Entry*, void(*)());
extern "C" void Callback_146_1407AEC60();
extern "C" void Register_140BBA540(void*);
extern "C" void Register_140CB8EF0();
extern "C" void Register_140FEA950();
extern "C" void Register_1410464A0(Context*);
extern "C" void Register_140BFEAB0();
extern "C" void Register_140FBD4F0(Context*);
extern "C" void Register_140E0BDE0(Context*);
extern "C" void Register_140E23AF0(Context*);
extern "C" void Method_140DDB740();
extern "C" void Callback_170_140E61490();
extern "C" void Method_140BFD220();
extern "C" void Callback_171_140E613D0();
extern "C" void Method_140DDB7B0();
extern "C" void Callback_172_140E61360();
extern "C" void Method_140BFD2E0();
extern "C" void Callback_173_140E612F0();
extern "C" void Bind_140E60070(Entry*, void(*)());
extern "C" void Method_140DDBD40();
extern "C" void Callback_174_140E61280();
extern "C" void Method_140BFD340();
extern "C" void Callback_175_140E611C0();
extern "C" void Bind_140E60140(Entry*, void(*)());
extern "C" void Method_140DDC1A0();
extern "C" void Callback_176_140E61100();
extern "C" void Method_140BFD400();
extern "C" void Callback_177_140E61040();
extern "C" void Method_140DDC7A0();
extern "C" void Callback_178_140E60FE0();
extern "C" void Method_140DDD040();
extern "C" void Callback_179_140E60F20();
extern "C" void Method_140DDD0A0();
extern "C" void Callback_180_140E60E80();
}

// @decomp va=0x140e496c0 symbol=InitializeServerVScript_140E496C0 status=cleaned name=VScriptRegisterClientServerScriptFunctions_Client subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InitializeServerVScript_140E496C0()
{
    using namespace ServerVScript;
    g_Started_1427B69E4 = false;
    g_Ready_1427B69E6 = false;
    Clear_140E5DE60(g_Data_165C56A00);
    g_Count_14D4ECBA8 = 0;
    g_Total_14D4ECAEC = 0;
    g_Index_14D4ECBAC = 0;
    float time = g_Server_14D4EC368->time;
    Context* context = Create_14105A820();
    if (context)
        Initialize_141053D30(context, 0, time);
    g_Context_14D4EA680 = context;
    if (!context)
        return false;

    Register_140C459F0(context);
    g_Loaded_168590E82 = false;
    Context* active = g_Context_14D4EA680;
    active->entity = Descriptor_1423A29D0;
    Configure_14104D850(active, active->vm);
    SetMode_140716360(g_Context_14D4EA680, 1);
    VM* vm = g_Context_14D4EA680->vm;
    AddStruct_141062CB0(vm, "ServerEntityStruct", "e", Descriptor_1423A29D0, nullptr);
    AddStruct_141062CB0(vm, "ServerPlayerStruct", "p", Descriptor_1427BC400, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerAIStruct", "ai", Descriptor_1427C3F70, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerWeaponStruct", "w", Descriptor_1427D4840, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerProjectileStruct", "proj", Descriptor_1427D11C0, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerTitanSoulStruct", "soul", Descriptor_1427D6790, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerPlayerDecoyStruct", "decoy", Descriptor_142392920, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerSpawnpointStruct", "sp", Descriptor_1427BC380, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerFirstPersonProxyStruct", "firstpersonproxy", Descriptor_1427D1340, Descriptor_1423A29D0);

    u64 hash = 0;
    for (const char* p = "Script_DestroyRecordedAnimation"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterHash_1410987F0(hash, Destroy_140CBE9B0);
    Register_140C44BC0(vm, 0);
    Register_140E48370(g_Context_14D4EA680);
    Register_140C713E0();
    Register_140C61E50(g_Context_14D4EA680);
    Register_140C671C0(g_Context_14D4EA680);
    Register_140E40530(g_Context_14D4EA680);
    Register_141042340(g_Context_14D4EA680);
    Register_140B71370(g_Context_14D4EA680);
    Register_140C0BB80(g_Context_14D4EA680);
    Register_140C06B20(g_Context_14D4EA680);
    Register_140D0BAF0(g_Context_14D4EA680);
    Register_140E43BD0(vm);
    Register_140E44A80(vm);
    Register_140E45150(vm);
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "string aiSettingsName";
        entry.name = "GetAISettingHullType";
        entry.native = "Script_GetAISettingHullType";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Method_140E48FF0);
        entry.callback = Callback_0_140E645C0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given (ent, rayStart, rayDir), return an approximate point closest to the ray, based on hitbox centers.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetApproxClosestHitboxToRay";
        entry.native = "ScriptGetApproxClosestHitboxToRay";
        entry.paramCount = 0;
        Bind_140E5DFA0(&entry, Method_140E45D30);
        entry.callback = Callback_1_140E644B0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Send a HUD message to the given player.";
        entry.args.Clear();
        entry.signature = "..snniiiinnn";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "";
        entry.params = "player, text, xPos, yPos, r1, g1, b1, a1, r2, g2, b2, a2, fadeTimeIn, holdTime, fadeTimeOut";
        entry.name = "SendHudMessage";
        entry.native = "ScriptSendHudMessage";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_2_140E5E070;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Send a HUD message to the given player.";
        entry.args.Clear();
        entry.signature = ".snniiiinnn";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "";
        entry.params = "player, text, xPos, yPos, r1, g1, b1, a1, r2, g2, b2, a2, fadeTimeIn, holdTime, fadeTimeOut";
        entry.name = "SendHudMessageToAll";
        entry.native = "ScriptSendHudMessageToAll";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_3_140E5E140;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of entities matching a name";
        entry.returnType = "array< entity >";
        entry.params = "string name";
        entry.flags = 0;
        entry.name = "GetEntArrayByName_Expensive";
        entry.native = "ScriptGetEntArrayByName";
        entry.paramCount = 0;
        entry.callback = Callback_4_140E5E180;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of entities matching a name with support for *";
        entry.returnType = "array< entity >";
        entry.params = "string name";
        entry.flags = 0;
        entry.name = "GetEntArrayByNameWildCard_Expensive";
        entry.native = "ScriptGetEntArrayByNameWildCard";
        entry.paramCount = 0;
        entry.callback = Callback_5_140E5E1C0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of entities matching a class";
        entry.returnType = "array< entity >";
        entry.params = "string classname";
        entry.flags = 0;
        entry.name = "GetEntArrayByClass_Expensive";
        entry.native = "ScriptGetEntArrayByClass";
        entry.paramCount = 0;
        entry.callback = Callback_6_140E5E200;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of entities matching a class with support for *";
        entry.returnType = "array< entity >";
        entry.params = "string classname";
        entry.flags = 0;
        entry.name = "GetEntArrayByClassWildCard_Expensive";
        entry.native = "ScriptGetEntArrayByClassWildCard";
        entry.paramCount = 0;
        entry.callback = Callback_7_140E5E240;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of entities matching a script name";
        entry.returnType = "array< entity >";
        entry.params = "string name";
        entry.flags = 0;
        entry.name = "GetEntArrayByScriptName";
        entry.native = "ScriptServerGetEntArrayByScriptName";
        entry.paramCount = 0;
        entry.callback = Callback_8_140E5E280;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get array of entities matching a script name and instance";
        entry.returnType = "array< entity >";
        entry.params = "string scriptName, string instanceName";
        entry.flags = 0;
        entry.name = "GetEntArrayByScriptNameInInstance";
        entry.native = "ScriptServerGetEntArrayByScriptNameInInstance";
        entry.paramCount = 0;
        entry.callback = Callback_9_140E5E2C0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get entity matching the given script name. It will script error if no entity is found or more than one entity is found.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetEntByScriptName";
        entry.native = "ScriptServerGetEntByScriptName";
        entry.paramCount = 0;
        Bind_14069A750(&entry, Method_140E469D0);
        entry.callback = Callback_10_140E64450;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get entity matching the given script name and instance. It will script error if no entity is found or more than one entity is found.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetEntByScriptNameInInstance";
        entry.native = "ScriptServerGetEntByScriptNameInInstance";
        entry.paramCount = 0;
        Bind_1407A30F0(&entry, Method_140E46B90);
        entry.callback = Callback_11_140E643F0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get weapons in the world";
        entry.returnType = "array< entity >";
        entry.params = "bool onlyNotOwned";
        entry.flags = 0;
        entry.name = "GetWeaponArray";
        entry.native = "ScriptGetWeaponArray";
        entry.paramCount = 0;
        entry.callback = Callback_12_140E5E300;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Create a weapon entity.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CreateWeaponEntityByName";
        entry.native = "Script_CreateWeaponEntByName";
        entry.paramCount = 0;
        Bind_140E5E490(&entry, Method_140E47290);
        entry.callback = Callback_13_140E64390;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Create a constrained weapon entity that will stay in place at spawn.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CreateWeaponEntityByNameConstrained";
        entry.native = "Script_CreateWeaponEntByNameConstrained";
        entry.paramCount = 0;
        Bind_140E5E490(&entry, Method_140E47310);
        entry.callback = Callback_14_140E64330;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Create a constrained weapon entity that will move at spawn.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CreateWeaponEntityByNameWithPhysics";
        entry.native = "Script_CreateWeaponEntByNameWithPhysics";
        entry.paramCount = 0;
        Bind_140E5E490(&entry, Method_140E47390);
        entry.callback = Callback_15_140E642D0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Return array ID index";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CreateScriptManagedEntArray";
        entry.native = "CreateScriptManagedEntArray";
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Callback_16_140E64240;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Destroys the given array";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DestroyScriptManagedEntArray";
        entry.native = "DestroyScriptManagedEntArray";
        entry.paramCount = 0;
        Bind_140698290(&entry, Method_140E475B0);
        entry.callback = Callback_17_140E641E0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Add an entity to script managed array";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "AddToScriptManagedEntArray";
        entry.native = "AddToScriptManagedEntArray";
        entry.paramCount = 0;
        Bind_140699960(&entry, Method_140E47630);
        entry.callback = Callback_18_140E64160;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Remove entity from script managed array";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "RemoveFromScriptManagedEntArray";
        entry.native = "RemoveFromScriptManagedEntArray";
        entry.paramCount = 0;
        Bind_140699960(&entry, Method_140E476F0);
        entry.callback = Callback_19_140E640E0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get the size of the script managed ent array";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetScriptManagedEntArrayLen";
        entry.native = "GetScriptManagedEntArrayLen";
        entry.paramCount = 0;
        Bind_140698D50(&entry, Method_140E47860);
        entry.callback = Callback_20_140E64030;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get the script managed ent array for the given index";
        entry.returnType = "array< entity >";
        entry.params = "int index";
        entry.flags = 0;
        entry.name = "GetScriptManagedEntArray";
        entry.native = "GetScriptManagedEntArray";
        entry.paramCount = 0;
        entry.callback = Callback_21_140E5E560;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get the script managed ent array for the given index within distance of a point";
        entry.returnType = "array< entity >";
        entry.params = "int index, int notTeam, vector origin, float dist";
        entry.flags = 0;
        entry.name = "GetScriptManagedEntArrayWithinCenter";
        entry.native = "GetScriptManagedEntArrayWithinCenter";
        entry.paramCount = 0;
        entry.callback = Callback_22_140E5E6F0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "For a class, set enemy rating multipliers for titan, pilot, ai";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SetRatingMultipliers_Enemy";
        entry.native = "SpawnPoints_SetRatingMultipliers_Enemy";
        entry.paramCount = 0;
        Bind_140E5E730(&entry, Method_140E13CA0);
        entry.callback = Callback_23_140E63F80;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "For a class, set friendly rating multipliers for titan, pilot, ai";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SetRatingMultipliers_Friendly";
        entry.native = "SpawnPoints_SetRatingMultipliers_Friendly";
        entry.paramCount = 0;
        Bind_140E5E730(&entry, Method_140E13CD0);
        entry.callback = Callback_24_140E63ED0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Set pet Titan rating multiplier";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SetRatingMultiplier_PetTitan";
        entry.native = "SpawnPoints_SetRatingMultiplier_PetTitan";
        entry.paramCount = 0;
        Bind_1406993D0(&entry, Method_140E13CF0);
        entry.callback = Callback_25_140E63E70;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get pilot spawn points";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.flags = 0;
        entry.name = "SpawnPoints_GetPilot";
        entry.native = "SpawnPoints_GetPilot";
        entry.paramCount = 0;
        entry.callback = Callback_26_140E5E830;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get titan spawn points";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.flags = 0;
        entry.name = "SpawnPoints_GetTitan";
        entry.native = "SpawnPoints_GetTitan";
        entry.paramCount = 0;
        entry.callback = Callback_27_140E5E870;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get droppod spawn points";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.flags = 0;
        entry.name = "SpawnPoints_GetDropPod";
        entry.native = "SpawnPoints_GetDropPod";
        entry.paramCount = 0;
        entry.callback = Callback_28_140E5E8B0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get pilot start spawn points for a team";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.flags = 0;
        entry.name = "SpawnPoints_GetPilotStart";
        entry.native = "SpawnPoints_GetPilotStart";
        entry.paramCount = 0;
        entry.callback = Callback_29_140E5E8F0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get titan start spawn points for a team";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.flags = 0;
        entry.name = "SpawnPoints_GetTitanStart";
        entry.native = "SpawnPoints_GetTitanStart";
        entry.paramCount = 0;
        entry.callback = Callback_30_140E5E930;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get droppod start spawn points for a team";
        entry.returnType = "array< entity >";
        entry.params = "int team";
        entry.flags = 0;
        entry.name = "SpawnPoints_GetDropPodStart";
        entry.native = "SpawnPoints_GetDropPodStart";
        entry.paramCount = 0;
        entry.callback = Callback_31_140E5E970;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Sort spawn points for pilot";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SortPilot";
        entry.native = "SpawnPoints_SortPilot";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_32_140E63DE0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sort spawn points for titan";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SortTitan";
        entry.native = "SpawnPoints_SortTitan";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_33_140E63D50;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sort spawn points for droppod";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SortDropPod";
        entry.native = "SpawnPoints_SortDropPod";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_34_140E63CC0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sort start spawn points for pilot";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SortPilotStart";
        entry.native = "SpawnPoints_SortPilotStart";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_35_140E63C30;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sort start spawn points for titan";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SortTitanStart";
        entry.native = "SpawnPoints_SortTitanStart";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_36_140E63BA0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sort start spawn points for droppod";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_SortDropPodStart";
        entry.native = "SpawnPoints_SortDropPodStart";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_37_140E63B10;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Initialize rating spawn points";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_InitRatings";
        entry.native = "SpawnPoints_InitRatings";
        entry.paramCount = 0;
        Bind_140A61C80(&entry, Method_140E19F60);
        entry.callback = Callback_38_140E63990;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "End rating spawn points without sorting";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_DiscardRatings";
        entry.native = "SpawnPoints_DiscardRatings";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_39_140E63920;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Initialize rating spawn points for frontlines";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SpawnPoints_InitFrontlineData";
        entry.native = "SpawnPoints_InitFrontlineData";
        entry.paramCount = 0;
        Bind_140E5E9B0(&entry, Method_140E1A080);
        entry.callback = Callback_40_140E638B0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Check the given entity has no player children's attached. If so, it will raise a script error.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "AssertNoPlayerChildren";
        entry.native = "AssertNoPlayerChildren";
        entry.paramCount = 0;
        Bind_1406997E0(&entry, Method_140E48510);
        entry.callback = Callback_41_140E63850;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Tell code to try clear the move parent for the given entity, even if the entity is currently marked for deletion. This is a hack for shipping only and should not be used.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "TryClearParent";
        entry.native = "TryClearParent";
        entry.paramCount = 0;
        Bind_1406997E0(&entry, Method_140E487B0);
        entry.callback = Callback_42_140E637E0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "CalculateHashForString";
        entry.native = "Script_CalculateHashForString";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Method_140E48860);
        entry.callback = Callback_43_140E63710;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "IsEAAccessMember";
        entry.native = "Script_IsEAAccessMember";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140E487C0);
        entry.callback = Callback_44_140E63650;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "IsEAAccessPremiumMember";
        entry.native = "Script_IsEAAccessPremiumMember";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140E48810);
        entry.callback = Callback_45_140E63590;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns the value of tweak var 'replay_forced'.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ShouldDoReplayIsForcedByCode";
        entry.native = "Script_ShouldDoReplayIsForcedByCode";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_46_1407AD660;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    Constant_1410572A0(g_Context_14D4EA680, "TD_TITAN", 0);
    Constant_1410572A0(g_Context_14D4EA680, "TD_PILOT", 1);
    Constant_1410572A0(g_Context_14D4EA680, "TD_AI", 2);
    {
        static Entry entry;
        entry.help = "Given (entity, enabled) should this entity be a candidate to be returned from FindVisibleEntitiesInCone";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetVisibleEntitiesInConeQueriableEnabled";
        entry.native = "ScriptSetVisibleEntitiesInConeQueriableEnabled";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E46160);
        entry.callback = Callback_50_140E63520;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given (entity, disabled) should this entity be disabled from doing team color crosshair logic";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetCrosshairTeamColoringDisabled";
        entry.native = "ScriptSetCrosshairTeamColoringDisabled";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E46170);
        entry.callback = Callback_51_140E634B0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Force entity to be drawn even while parented to an invisible entity (such as the first person player)";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetForceDrawWhileParented";
        entry.native = "ScriptForceDrawWhileParented";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E46180);
        entry.callback = Callback_52_140E63440;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Fully hide when cloaked";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetHideOnCloak";
        entry.native = "ScriptSetHideOnCloak";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E46190);
        entry.callback = Callback_53_140E633D0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sets an entity to be a smart ammo target.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetCustomSmartAmmoTarget";
        entry.native = "ScriptSetCustomSmartAmmoTarget";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E461A0);
        entry.callback = Callback_54_140E63360;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Whether an entity is immune to smart ammo lock or not";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetPreventSmartAmmoLock";
        entry.native = "ScriptSetPreventSmartAmmoLock";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E46320);
        entry.callback = Callback_55_140E632E0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Whether an entity is immune to smart ammo lock from humans";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetSmartAmmoLockFromTitansOnly";
        entry.native = "ScriptSetSmartAmmoLockFromTitansOnly";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E46340);
        entry.callback = Callback_56_140E63260;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Whether a script mover is a hover tank one";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetHoverTankMover";
        entry.native = "ScriptSetHoverTankMover";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E46360);
        entry.callback = Callback_57_140E631E0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Whether a script mover is a hover tank one";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsHoverTankMover";
        entry.native = "ScriptIsHoverTankMover";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140E46380);
        entry.callback = Callback_58_140E63160;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Whether a script mover is a leviathan one";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetLeviathanMover";
        entry.native = "ScriptSetLeviathanMover";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140E463A0);
        entry.callback = Callback_59_140E630E0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Whether a script mover is a leviathan one";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsLeviathanMover";
        entry.native = "ScriptIsLeviathanMover";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140E463C0);
        entry.callback = Callback_60_140E63060;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Validates that a data table is the same on server and client";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ValidateDataTable";
        entry.native = "Script_ValidateDataTable";
        entry.paramCount = 0;
        Bind_14070AFD0(&entry, Method_140E49040);
        entry.callback = Callback_61_140E62FF0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    Constant_1410572A0(g_Context_14D4EA680, "MATCHRANKEDMODE_NONE", 0);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHRANKEDMODE_ELITE", 1);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHRANKEDMODE_RANKED", 2);
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "int MATCHRANKEDMODE_";
        entry.flags = 0;
        entry.name = "SetMatchRankedMode";
        entry.native = "Script_SetMatchRankedMode";
        entry.paramCount = 0;
        entry.callback = Callback_65_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    Constant_1410572A0(g_Context_14D4EA680, "MATCHBANREASON_NONE", 0);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHBANREASON_AFK", 1);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHBANREASON_ABANDONED", 2);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHBANREASON_OTHER", 3);
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "entity player, int MATCHBANREASON_, int banSeconds";
        entry.flags = 0;
        entry.name = "SetPlayerBan";
        entry.native = "Script_SetPlayerBan";
        entry.paramCount = 0;
        entry.callback = Callback_70_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "entity player, int rankScoreDiff, int rankScore, int killScore, int placementScore";
        entry.flags = 0;
        entry.name = "SetPlayerRankScoreDiff";
        entry.native = "Script_SetPlayerRankScoreDiff";
        entry.paramCount = 0;
        entry.callback = Callback_71_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "entity player, int lossForgiveness, int rank, int kills";
        entry.flags = 0;
        entry.name = "SetPlayerMatchResult";
        entry.native = "Script_SetPlayerMatchResult";
        entry.paramCount = 0;
        entry.callback = Callback_72_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "( MATCHPHASE_?, maxRounds, roundsIMC, roundsMilitia, timeLimit, timePassed, maxScore, scoreIMC, scoreMilitia )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "NoteMatchState";
        entry.native = "NoteMatchState";
        entry.paramCount = 0;
        Bind_140E5EAD0(&entry, Method_140E48070);
        entry.callback = Callback_73_140E62EB0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "( countdownRemaining [< 0 if no countdown] )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "NoteLobbyState";
        entry.native = "NoteLobbyState";
        entry.paramCount = 0;
        Bind_140698FB0(&entry, Method_140E48140);
        entry.callback = Callback_74_140E62E40;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_UNSPECIFIED", 0);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_LOBBY", 1);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_PREMATCH", 2);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_MATCH", 3);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_EPILOGUE", 4);
    {
        static Entry entry;
        entry.help = "Is high performance dev server";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsHighPerfDevServer";
        entry.native = "IsHighPerfDevServer";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_80_140E62DF0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Send a telemetry event to stryder - please talk to MikeK/Slothy before you add a new one or call it more often";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "TelemetryEvent";
        entry.native = "TelemetryEvent";
        entry.paramCount = 0;
        Bind_1407A6960(&entry, Method_140E48160);
        entry.callback = Callback_81_140E62D80;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "LogPlayerMatchStat_KilledAPilot";
        entry.native = "LogPlayerMatchStat_KilledAPilot";
        entry.paramCount = 0;
        Bind_1406997E0(&entry, Method_140E48180);
        entry.callback = Callback_82_140E62CE0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "LogPlayerMatchStat_Death";
        entry.native = "LogPlayerMatchStat_Death";
        entry.paramCount = 0;
        Bind_1406997E0(&entry, Method_140E481D0);
        entry.callback = Callback_83_140E62C40;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "LogPlayerMatchStat_EarnedXP";
        entry.native = "LogPlayerMatchStat_EarnedXP";
        entry.paramCount = 0;
        Bind_140D114F0(&entry, Method_140E48220);
        entry.callback = Callback_84_140E62B80;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "LogPlayerMatchStat_UsedBurncard";
        entry.native = "LogPlayerMatchStat_UsedBurncard";
        entry.paramCount = 0;
        Bind_140D114F0(&entry, Method_140E48280);
        entry.callback = Callback_85_140E62AC0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "LogPlayerMatchStat_HappyHourMeritsGiven";
        entry.native = "LogPlayerMatchStat_HappyHourMeritsGiven";
        entry.paramCount = 0;
        Bind_140D114F0(&entry, Method_140E482E0);
        entry.callback = Callback_86_140E62A00;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "ShouldAwardHappyHourBonus";
        entry.native = "ShouldAwardHappyHourBonus";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140E48340);
        entry.callback = Callback_87_140E62960;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "SvDemo_ConsistencyCheckString";
        entry.native = "Script_SvDemo_ConsistencyCheckString";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Method_140E49290);
        entry.callback = Callback_88_140E628F0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "SvDemo_ConsistencyCheckInt";
        entry.native = "Script_SvDemo_ConsistencyCheckInt";
        entry.paramCount = 0;
        Bind_140698290(&entry, Method_1401B3280);
        entry.callback = Callback_89_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "SvDemo_ConsistencyCheckFloat";
        entry.native = "Script_SvDemo_ConsistencyCheckFloat";
        entry.paramCount = 0;
        Bind_1406993D0(&entry, Method_1401B3280);
        entry.callback = Callback_90_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "SvDemo_ConsistencyCheckEnt";
        entry.native = "SvDemo_ConsistencyCheckEntIndex";
        entry.paramCount = 0;
        Bind_1406997E0(&entry, Method_1401B3280);
        entry.callback = Callback_91_140E62890;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Look up a list of players in the specified ranked period name";
        entry.returnType = "void";
        entry.params = "string rankedPeriodName, array<entity>";
        entry.flags = 0;
        entry.name = "LookupRankedPosForPlayers";
        entry.native = "Script_LookupRankPosForPlayers";
        entry.paramCount = 0;
        entry.callback = Callback_92_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Send all players on the server back to the party server / screen";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SendAllPlayersBackToPartyScreen";
        entry.native = "Script_SendAllPlayersBackToPartyScreen";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_93_140E62820;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Creates an explosion. Does damage in an area, moves physics objects, plays effects. Explosion( center, attacker, inflictor, damage, damageHeavyArmor, innerRadius, outerRadius, flags, projectileLaunchOrigin, explosionForce, scriptDamageFlags, scriptDamageSourceIdentifier, impactEffectTableName )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Explosion";
        entry.native = "Script_Explosion";
        entry.paramCount = 0;
        Bind_140E5ECB0(&entry, Method_140D49AE0);
        entry.callback = Callback_94_140E62630;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Creates an explosion. Does damage in an area, moves physics objects, plays effects. Explosion_DamageDefSimple( damageDefID, center, attacker, inflictor, projectileLaunchOrigin )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Explosion_DamageDefSimple";
        entry.native = "Script_Explosion_DamageDefSimple";
        entry.paramCount = 0;
        Bind_140E5EF50(&entry, Method_140D49DB0);
        entry.callback = Callback_95_140E62580;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Same as Explosion_DamageDefSimple but specify damage and radius. Explosion_DamageDef( damageDefID, center, attacker, inflictor, damage, damageHeavyArmor, innerRadius, outerRadius, projectileLaunchOrigin )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Explosion_DamageDef";
        entry.native = "Script_Explosion_DamageDef";
        entry.paramCount = 0;
        Bind_140E5F070(&entry, Method_140D49C40);
        entry.callback = Callback_96_140E62440;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Does silent, invisible damage in a spherical area. RadiusDamage( center, attacker, inflictor, damage, damageHeavyArmor, innerRadius, outerRadius, flags, distanceFromAttacker, explosionForce, scriptDamageFlags, scriptDamageSourceIdentifier )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "RadiusDamage";
        entry.native = "Script_RadiusDamage";
        entry.paramCount = 0;
        Bind_140E5F250(&entry, Method_140D49F00);
        entry.callback = Callback_97_140E62270;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Does silent, invisible damage in a spherical area. RadiusDamage_DamageDefSimple( damagedefID, center, attacker, inflictor, distanceFromAttacker )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "RadiusDamage_DamageDefSimple";
        entry.native = "RadiusDamage_DamageDefSimple";
        entry.paramCount = 0;
        Bind_140E5F4C0(&entry, Method_140D4A2F0);
        entry.callback = Callback_98_140E621B0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Same as RadiusDamage_DamageDefSimple but specify damage and radius. RadiusDamage_DamageDef( damagedefID, center, attacker, inflictor, damage, damageHeavyArmor, innerRadius, outerRadius, distanceFromAttacker )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "RadiusDamage_DamageDef";
        entry.native = "RadiusDamage_DamageDef";
        entry.paramCount = 0;
        Bind_140E5F5E0(&entry, Method_140D4A0E0);
        entry.callback = Callback_99_140E62060;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns an entity representing the specified team";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetTeamEnt";
        entry.native = "Script_GetTeamEnt";
        entry.paramCount = 0;
        Bind_140699850(&entry, Method_140E488A0);
        entry.callback = Callback_100_140E61FE0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Begin registration of remote functions and script network vars.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Remote_BeginRegisteringFunctions";
        entry.native = "Script_Remote_BeginRegisteringFunctions_Server";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_101_140E61F70;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Begin registration of remote functions and script network vars for the level script.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Remote_BeginRegisteringLevelFunctions";
        entry.native = "Script_Remote_BeginRegisteringLevelFunctions_Server";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_102_140E61EF0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Register a function name to be used in remote calls.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Remote_RegisterUntypedFunction_deprecated";
        entry.native = "Script_Remote_RegisterUntypedFunction_Server";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Method_140E43B20);
        entry.callback = Callback_103_140E61E10;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Register a function name to be used in remote calls. Specify argument types with \"bool\", \"int\", \"float\", \"vector\", and \"entity\". \"int\" must be followed by min, max + 1. \"float\" and \"vector\" must be followed by min, max, bit count. The value will be rounded to the nearest 1/2^(bit count) fraction of the specified range. Use 32 to send perfectly precise values.";
        entry.returnType = "void";
        entry.params = "string functionName, ...";
        entry.flags = 0;
        entry.name = "Remote_RegisterUIFunction";
        entry.native = "Script_Remote_RegisterUIFunction_Server";
        entry.paramCount = 0;
        entry.callback = Callback_104_140E5F7C0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Same as Remote_RegisterUIFunction, but the function is not required to exist. Useful for dev-only functions.";
        entry.returnType = "void";
        entry.params = "string functionName, ...";
        entry.flags = 0;
        entry.name = "Remote_RegisterUIFunction_Optional";
        entry.native = "Script_Remote_RegisterUIFunction_Optional_Server";
        entry.paramCount = 0;
        entry.callback = Callback_105_140E5F7C0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Register a function name to be used in remote calls. Specify argument types with \"bool\", \"int\", \"float\", \"vector\", and \"entity\". \"int\" must be followed by min, max + 1. \"float\" and \"vector\" must be followed by min, max, bit count. The value will be rounded to the nearest 1/2^(bit count) fraction of the specified range. Use 32 to send perfectly precise values.";
        entry.returnType = "void";
        entry.params = "string functionName, ...";
        entry.flags = 0;
        entry.name = "Remote_RegisterClientFunction";
        entry.native = "Script_Remote_RegisterClientFunction_Server";
        entry.paramCount = 0;
        entry.callback = Callback_106_140E5F800;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Same as Remote_RegisterClientFunction, but the function is not required to exist. Useful for dev-only functions.";
        entry.returnType = "void";
        entry.params = "string functionName, ...";
        entry.flags = 0;
        entry.name = "Remote_RegisterClientFunction_Optional";
        entry.native = "Script_Remote_RegisterClientFunction_Optional_Server";
        entry.paramCount = 0;
        entry.callback = Callback_107_140E5F800;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Finish registration of remote functions and script network vars.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Remote_EndRegisteringFunctions";
        entry.native = "Script_Remote_EndRegisteringFunctions_Server";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_108_140E61D80;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Finish registration of remote functions and script network vars for the level script.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Remote_EndRegisteringLevelFunctions";
        entry.native = "Script_Remote_EndRegisteringLevelFunctions_Server";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_109_140E61CF0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a player, function name, and optional parameters, call function in client script. Then call it again if we rewind and play a kill replay. The command will not reach the client at all if called during a span of time the player skips because they were watching a replay. Allowed var types are null, bool, int, and float.";
        entry.args.Clear();
        entry.signature = ".es";
        entry.code = 0;
        entry.optional = 1;
        entry.returnType = "void";
        entry.params = "player, functionName, [param1], [param2], [param3], ...";
        entry.name = "Remote_CallFunction_Replay";
        entry.native = "Script_Remote_CallFunction_Replay";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_110_140E5F840;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a player, function name, and optional parameters, call function in client script. Does not get called again in replays. Allowed var types are null, bool, int, and float.";
        entry.args.Clear();
        entry.signature = ".es";
        entry.code = 0;
        entry.optional = 1;
        entry.returnType = "void";
        entry.params = "player, functionName, [param1], [param2], [param3], ...";
        entry.name = "Remote_CallFunction_NonReplay";
        entry.native = "Script_Remote_CallFunction_NonReplay";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_111_140E5F880;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a player, function name, and optional parameters, call function in UI script. Allowed var types are null, bool, int, and float.";
        entry.args.Clear();
        entry.signature = ".es";
        entry.code = 0;
        entry.optional = 1;
        entry.returnType = "void";
        entry.params = "player, functionName, [param1], [param2], [param3], ...";
        entry.name = "Remote_CallFunction_UI";
        entry.native = "Script_Remote_CallFunction_UI";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_112_140E5F8C0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Loads an anim_recording asset generated by bakery.";
        entry.returnType = "var";
        entry.params = "asset recordedAnimPath";
        entry.flags = 0;
        entry.name = "LoadRecordedAnimation";
        entry.native = "Script_LoadRecordedAnimation";
        entry.paramCount = 0;
        entry.callback = Callback_113_140E5F900;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Returns the duration in seconds of the recorded anim.";
        entry.returnType = "float";
        entry.params = "var recordedAnim";
        entry.flags = 0;
        entry.name = "GetRecordedAnimationDuration";
        entry.native = "Script_GetRecordedAnimationDuration";
        entry.paramCount = 0;
        entry.callback = Callback_114_140E5FA70;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Calculates the position of the first frame of the recorded animation if it were played so that its reference origin/angles line up with the given origin/angles.";
        entry.returnType = "vector";
        entry.params = "var recordedAnim, vector refOrg, vector refAng";
        entry.flags = 0;
        entry.name = "GetRecordedAnimationStartForRefPoint";
        entry.native = "Script_GetRecordedAnimationStartForRefPoint";
        entry.paramCount = 0;
        entry.callback = Callback_115_140E5FAF0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Do a save,  SaveGame_Create( string saveName, int saveVersion, int start_point ) ";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_Create";
        entry.native = "Script_SaveGame_Create";
        entry.paramCount = 0;
        Bind_140E5FB30(&entry, Method_1401B3280);
        entry.callback = Callback_116_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Do a save,  SaveGame_Create( string saveName, int saveVersion, float delay, int trycount ) , will call back  'bool CodeCallback_SaveGameIsSafeToCommit()' to validate it is ok to commit the save file.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_CreateWithCommitDelay";
        entry.native = "Script_SaveGame_CreateWithCommitDelay";
        entry.paramCount = 0;
        Bind_140E5FC00(&entry, Method_1401B3280);
        entry.callback = Callback_117_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "If their is an outstanding save commit, accept it asap.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_Commit";
        entry.native = "Script_SaveGame_Commit";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_118_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "If their is an outstanding save commit, reject it asap.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_Reject";
        entry.native = "Script_SaveGame_Reject";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_119_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Do a restore,  SaveGame_Load( string saveName )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_Load";
        entry.native = "Script_SaveGame_Load";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Method_1401B3280);
        entry.callback = Callback_120_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Checks if a file is ok to use. SaveGame_IsValid( string saveName )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_IsLoadable";
        entry.native = "Script_SaveGame_IsLoadable";
        entry.paramCount = 0;
        Bind_140317360(&entry, Method_1401F9930);
        entry.callback = Callback_121_1407AD660;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Checks if a file is ok to get map/version/.. from . SaveGame_IsReadable( string saveName )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_IsReadable";
        entry.native = "Script_SaveGame_IsReadable";
        entry.paramCount = 0;
        Bind_140317360(&entry, Method_1401F9930);
        entry.callback = Callback_122_1407AD660;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Return the script version of a save load. SaveGame_GetVersion( string saveName ) ";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_GetVersion";
        entry.native = "Script_SaveGame_GetVersion";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Method_1403B4850);
        entry.callback = Callback_123_1407AD5D0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Return the script start point of a save load. SaveGame_GetStartPoint( string saveName )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_GetStartPoint";
        entry.native = "Script_SaveGame_GetStartPoint";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Method_1403B4850);
        entry.callback = Callback_124_1407AD5D0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Return the map name of a save load. SaveGame_GetMapName( string saveName ) ";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SaveGame_GetMapName";
        entry.native = "Script_SaveGame_GetMapName";
        entry.paramCount = 0;
        Bind_140699E40(&entry, Method_1401FF240);
        entry.callback = Callback_125_1407AD4F0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Loads a new level. The data in transitionStruct can be read in the next level with GetLevelTransitionStruct().";
        entry.returnType = "void";
        entry.params = "string mapname, LevelTransitionStruct transitionStruct";
        entry.flags = 0;
        entry.name = "ChangeLevel";
        entry.native = "Script_ChangeLevel";
        entry.paramCount = 0;
        entry.callback = Callback_126_140E5FD20;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Reads the transition data set by ChangeLevel() on the previous map. Returns null if this is the first map or the previous map didn't supply any data.";
        entry.returnType = "LevelTransitionStruct ornull";
        entry.params = "";
        entry.flags = 0;
        entry.name = "GetLevelTransitionStruct";
        entry.native = "Script_GetLevelTransitionStruct";
        entry.paramCount = 0;
        entry.callback = Callback_127_140E5FD60;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "";
        entry.name = "SetTimeshiftTimeOfDay_Night";
        entry.native = "Script_SetTimeshiftTimeOfDay_Night";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_128_140E61C70;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "";
        entry.name = "SetTimeshiftTimeOfDay_Day";
        entry.native = "Script_SetTimeshiftTimeOfDay_Day";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_129_140E61BF0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "int skinIndex";
        entry.name = "SetTimeshiftArmDeviceSkin";
        entry.native = "Script_SetTimeshiftArmDeviceSkin";
        entry.paramCount = 0;
        Bind_140698290(&entry, Method_140E488C0);
        entry.callback = Callback_130_140E61B60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "vector center, float radiusStart, float radiusEnd, float timeStart, float timeEnd";
        entry.name = "SetDeathFieldParams";
        entry.native = "Script_SetDeathFieldParams";
        entry.paramCount = 0;
        Bind_140E5FDA0(&entry, Method_140E48910);
        entry.callback = Callback_131_140E61AB0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "";
        entry.name = "SetTeamRelationshipRulesForPVE";
        entry.native = "Script_SetTeamRelationshipRulesForPVE";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_132_140E61A20;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "string weaponName";
        entry.name = "WeaponIsPrecached";
        entry.native = "Script_WeaponIsPrecached";
        entry.paramCount = 0;
        Bind_140317360(&entry, Method_140E48AC0);
        entry.callback = Callback_133_140E619B0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "asset modelAssetName";
        entry.name = "ModelIsPrecached";
        entry.native = "Script_ModelIsPrecached";
        entry.paramCount = 0;
        Bind_140317360(&entry, Method_140E48AE0);
        entry.callback = Callback_134_140E61950;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Creates a rope between two points or entities.";
        entry.returnType = "entity";
        entry.params = "vector start, vector end, float length = 0, entity startEnt = null, entity endEnt = null, int startAttachment = 0, int endAttachment = 0, int width = 2, string material = \"\", int segmentCount = 0";
        entry.flags = 0;
        entry.name = "CreateRope";
        entry.native = "Script_CreateRope";
        entry.paramCount = 0;
        entry.callback = Callback_135_140E5FEC0;
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Gets the overall skill of the given team";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetTeamSkill";
        entry.native = "Script_GetTeamSkill";
        entry.paramCount = 0;
        Bind_14069A050(&entry, Method_140E48FA0);
        entry.callback = Callback_136_140E61870;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the name of this server's datacenter";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetDatacenterName";
        entry.native = "Script_GetDatacenterName";
        entry.paramCount = 0;
        entry.type = 34;
        entry.callback = Callback_137_140E61810;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Executes a server console cmd.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ServerCommand";
        entry.native = "Script_ServerCommand";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Method_140E492C0);
        entry.callback = Callback_138_140E61790;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "string className, string scriptName, string editorClass";
        entry.name = "BlockMapEntityParseCreationOf";
        entry.native = "Script_BlockMapEntityParseCreationOf";
        entry.paramCount = 0;
        Bind_140E5FF00(&entry, Method_140D56A80);
        entry.callback = Callback_139_140E61730;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "entity player, entity target";
        entry.name = "ValidateSpottedEnemyForPlayer";
        entry.native = "Script_ValidateSpottedEnemyForPlayer";
        entry.paramCount = 0;
        Bind_140E5FFD0(&entry, Method_140E49300);
        entry.callback = Callback_140_140E616A0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "";
        entry.name = "PersistenceRequestGlobalSave";
        entry.native = "Script_PersistenceRequestGlobalSave";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_141_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "entity";
        entry.params = "string guid";
        entry.name = "GetEntityForGUID";
        entry.native = "Script_GetEntityForGUID";
        entry.paramCount = 0;
        Bind_14069A750(&entry, Method_140B598F0);
        entry.callback = Callback_142_140E61640;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "One player reports cheater to anti-cheat system. ReportCheater( string reportedGUID, string reportingGUID, string descr )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ReportCheater";
        entry.native = "Script_ReportCheater";
        entry.paramCount = 0;
        Bind_140E5FF00(&entry, Method_140E49250);
        entry.callback = Callback_143_140E615D0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "One player reports another player for text chat abuse. ReportCheater( string targetUid, string petitionerUid, string category )";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ReportAbusiveChat";
        entry.native = "Script_ReportAbusiveChat";
        entry.paramCount = 0;
        Bind_140E5FF00(&entry, Method_140E49270);
        entry.callback = Callback_144_140E61560;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "MayAttachZiplineAtPoint";
        entry.native = "MayAttachZiplineAtPoint";
        entry.paramCount = 0;
        Bind_14069C0E0(&entry, Method_140FB0380);
        entry.callback = Callback_145_140E61500;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "vector targetPos";
        entry.name = "BotsSetSkydiveTargetPos";
        entry.native = "Script_BotsSetSkydiveTargetPos";
        entry.paramCount = 0;
        Bind_140699C90(&entry, Method_1401B3280);
        entry.callback = Callback_146_1407AEC60;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NO_DAMAGEOWNER", 1);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_MASK_BRUSHONLY", 2);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_INCLUDE_ENTITIES", 4);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOSOUND_FOR_ALLIES", 8);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NO_NPC_SOUND_EVENT", 16);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_SKEW_FORCE_UPWARD", 32);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NODAMAGE", 64);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_REPEATABLE", 128);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOFIREBALL", 256);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOCLAMPMIN", 512);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOCLAMPMAX", 1024);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_GENERIC_DAMAGE", 2048);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOWEAPONS", 4096);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_ALIVE_ONLY", 8192);
    Constant_1410572A0(g_Context_14D4EA680, "IEF_SERVER_SIDE_EFFECT", 512);
    Context* callbacks = g_Context_14D4EA680;
    callbacks->start = Start_140D0EB40;
    callbacks->end = End_140D0EC00;
    Register_140BBA540(g_System_141724338);
    Register_140CB8EF0();
    Register_140FEA950();
    Register_1410464A0(g_Context_14D4EA680);
    Register_140BFEAB0();
    Register_140FBD4F0(g_Context_14D4EA680);
    Register_140E0BDE0(g_Context_14D4EA680);
    Register_140E23AF0(g_Context_14D4EA680);
    {
        static Entry entry;
        entry.help = "Play a first-person animation.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PlayFirstPersonAnimation";
        entry.native = "ScriptPlayFirstPersonAnimation";
        entry.paramCount = 0;
        Bind_14070AFD0(&entry, Method_140DDB740);
        entry.callback = Callback_170_140E61490;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if given player is playing a first-person animation only.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsPlayingFirstPersonAnimation";
        entry.native = "ScriptIsPlayingFirstPersonAnimation";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140BFD220);
        entry.callback = Callback_171_140E613D0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Play a first-person animation.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PlayThirdPersonAnimation";
        entry.native = "ScriptPlayThirdPersonAnimation";
        entry.paramCount = 0;
        Bind_14070AFD0(&entry, Method_140DDB7B0);
        entry.callback = Callback_172_140E61360;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if given player is playing a third-person animation only.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsPlayingThirdPersonAnimation";
        entry.native = "ScriptIsPlayingThirdPersonAnimation";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140BFD2E0);
        entry.callback = Callback_173_140E612F0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Play a first-person and third-person animation.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PlayFirstAndThirdPersonAnimation";
        entry.native = "ScriptPlayFirstAndThirdPersonAnimation";
        entry.paramCount = 0;
        Bind_140E60070(&entry, Method_140DDBD40);
        entry.callback = Callback_174_140E61280;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if given player is playing a first-person and third-person animation.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsPlayingFirstAndThirdPersonAnimation";
        entry.native = "ScriptIsPlayingFirstAndThirdPersonAnimation";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140BFD340);
        entry.callback = Callback_175_140E611C0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Play a first-person and third-person animation while parented to something.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PlayParentedFirstAndThirdPersonAnimation";
        entry.native = "ScriptPlayParentedFirstAndThirdPersonAnimation";
        entry.paramCount = 0;
        Bind_140E60140(&entry, Method_140DDC1A0);
        entry.callback = Callback_176_140E61100;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if given player is playing a first-person and third-person animation while parented to something.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsPlayingParentedFirstAndThirdPersonAnimation";
        entry.native = "ScriptIsPlayingParentedFirstAndThirdPersonAnimation";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Method_140BFD400);
        entry.callback = Callback_177_140E61040;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Stop playing scripted first-person and/or third-person animation on the player.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "StopPlayingAnimation";
        entry.native = "ScriptStopPlayingAnimation";
        entry.paramCount = 0;
        Bind_1406997E0(&entry, Method_140DDC7A0);
        entry.callback = Callback_178_140E60FE0;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "CreatePlayAnimationEntityBlocker";
        entry.native = "ScriptCreatePlayAnimationEntityBlocker";
        entry.paramCount = 0;
        Bind_1407A2C40(&entry, Method_140DDD040);
        entry.callback = Callback_179_140E60F20;
        Register_141056040(g_Context_14D4EA680, &entry, false);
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
        entry.name = "DestroyPlayAnimationEntityBlocker";
        entry.native = "ScriptDestroyPlayAnimationEntityBlocker";
        entry.paramCount = 0;
        Bind_1406997E0(&entry, Method_140DDD0A0);
        entry.callback = Callback_180_140E60E80;
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }

    if (g_Server_14D4EC368->mode == 1 && g_Settings_142327D88->enabled)
    {
        Load_140E42300(g_Scripts_1427B28E0, g_Context_14D4EA680);
        FinalizeVM_1410656A0(g_Context_14D4EA680->vm);
        Finalize_141055290(g_Context_14D4EA680);
    }
    else
        Precompile_1410559F0(g_Context_14D4EA680, "CodeCallback_Precompile");
    return true;
}
