// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of shared server/client gameplay script functions.
#include "tier0/platform.h"

namespace SharedVScript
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

extern "C" int g_Count_169509718;
extern "C" void RegisterConstants_140C4E270(Context*);
extern "C" void Register_140B71110(Context*);
extern "C" void Callback_140C68300();
extern "C" void Register_140BB9ED0(Context*);
extern "C" void RegisterConstant_1410572A0(Context*, const char*, int);
extern "C" void Register_141056040(Context*, Entry*, bool);
extern "C" void Register_1408D5070(Context*);
extern "C" void Register_140B75920(Context*);
extern "C" void Bind_140317360(Entry*, void (*)());
extern "C" void Bind_1406981B0(Entry*, void (*)());
extern "C" void Bind_140698290(Entry*, void (*)());
extern "C" void Bind_140698C40(Entry*, void (*)());
extern "C" void Bind_140698D50(Entry*, void (*)());
extern "C" void Bind_140698E30(Entry*, void (*)());
extern "C" void Bind_140698F10(Entry*, void (*)());
extern "C" void Bind_140698FB0(Entry*, void (*)());
extern "C" void Bind_140699440(Entry*, void (*)());
extern "C" void Bind_140699A50(Entry*, void (*)());
extern "C" void Bind_140699C20(Entry*, void (*)());
extern "C" void Bind_140699E40(Entry*, void (*)());
extern "C" void Bind_14069B800(Entry*, void (*)());
extern "C" void Bind_14069BDA0(Entry*, void (*)());
extern "C" void Bind_14069C2C0(Entry*, void (*)());
extern "C" void Bind_1407A6960(Entry*, void (*)());
extern "C" void Bind_140843220(Entry*, void (*)());
extern "C" void Bind_1408F19A0(Entry*, void (*)());
extern "C" void Bind_1408F1A70(Entry*, void (*)());
extern "C" void Bind_1408F1B10(Entry*, void (*)());
extern "C" void Bind_1408F1BE0(Entry*, void (*)());
extern "C" void Bind_1408F1CB0(Entry*, void (*)());
extern "C" void Bind_1408F1DB0(Entry*, void (*)());
extern "C" void Bind_1408F2260(Entry*, void (*)());
extern "C" void Bind_1408F2380(Entry*, void (*)());
extern "C" void Bind_1408F24A0(Entry*, void (*)());
extern "C" void Bind_1408F25C0(Entry*, void (*)());
extern "C" void Bind_1408F26E0(Entry*, void (*)());
extern "C" void Bind_1408F3420(Entry*, void (*)());
extern "C" void Bind_1408F3490(Entry*, void (*)());
extern "C" void Bind_1408F3530(Entry*, void (*)());
extern "C" void Bind_1408F35D0(Entry*, void (*)());
extern "C" void Bind_1408F3670(Entry*, void (*)());
extern "C" void Bind_1408F3710(Entry*, void (*)());
extern "C" void Bind_1408F37B0(Entry*, void (*)());
extern "C" void Bind_1408F3850(Entry*, void (*)());
extern "C" void Bind_1408F38F0(Entry*, void (*)());
extern "C" void Bind_1408F3990(Entry*, void (*)());
extern "C" void Bind_1408F3A60(Entry*, void (*)());
extern "C" void Bind_1408F3AD0(Entry*, void (*)());
extern "C" void Bind_1408F3BA0(Entry*, void (*)());
extern "C" void Bind_1408F3C70(Entry*, void (*)());
extern "C" void Bind_1408F3D10(Entry*, void (*)());
extern "C" void Bind_1408F3DB0(Entry*, void (*)());
extern "C" void Bind_1408F4120(Entry*, void (*)());
extern "C" void Function_0_140C80BA0();
extern "C" void Function_1_140C80C70();
extern "C" void Function_2_140C80D70();
extern "C" void Function_3_140C80E20();
extern "C" void Function_4_140C80F00();
extern "C" void Function_5_140C83DB0();
extern "C" void Function_6_1407AD660();
extern "C" void Function_7_1407AD660();
extern "C" void Function_8_140C83D60();
extern "C" void Function_9_140C83D10();
extern "C" void Function_10_140C83CC0();
extern "C" void Function_11_1408F7AF0();
extern "C" void Function_12_1408F7A70();
extern "C" void Function_13_1408F7A00();
extern "C" void Function_14_1408F7980();
extern "C" void Function_15_1408F78F0();
extern "C" void Function_16_1408F7850();
extern "C" void Function_17_1408F77B0();
extern "C" void Function_18_1407AD660();
extern "C" void Function_19_1408F76D0();
extern "C" void Function_20_1408F7610();
extern "C" void Function_21_1408F7540();
extern "C" void Function_22_140C83BE0();
extern "C" void Function_23_140C83B00();
extern "C" void Function_24_1408F72B0();
extern "C" void Function_25_1408F71E0();
extern "C" void Function_26_1408F7100();
extern "C" void Function_27_1408F7020();
extern "C" void Function_28_1408F6F90();
extern "C" void Function_29_1407AEC60();
extern "C" void Function_30_1407AEC60();
extern "C" void Function_31_1407AEC60();
extern "C" void Function_32_1407AEC60();
extern "C" void Function_33_1407AEC60();
extern "C" void Function_34_1407AEC60();
extern "C" void Function_35_1407AEC60();
extern "C" void Function_36_1407AEC60();
extern "C" void Function_37_1407AEC60();
extern "C" void Function_38_1407AEC60();
extern "C" void Function_39_140C83A90();
extern "C" void Function_40_140C839F0();
extern "C" void Function_41_1408F6D80();
extern "C" void Function_42_140C80FE0();
extern "C" void Function_43_1408F1EC0();
extern "C" void Function_44_1408F1FF0();
extern "C" void Function_45_140C81020();
extern "C" void Function_46_1408F6C60();
extern "C" void Function_47_1408F6B10();
extern "C" void Function_48_1408F6A00();
extern "C" void Function_49_1408F6860();
extern "C" void Function_50_140C838B0();
extern "C" void Function_51_140C837B0();
extern "C" void Function_52_1408F6500();
extern "C" void Function_53_1408F6400();
extern "C" void Function_54_1407AEC60();
extern "C" void Function_55_1407AEC60();
extern "C" void Function_56_1408F27E0();
extern "C" void Function_57_140C81160();
extern "C" void Function_58_140C81250();
extern "C" void Function_59_140C81390();
extern "C" void Function_60_140C814D0();
extern "C" void Function_61_140C81600();
extern "C" void Function_62_140C81710();
extern "C" void Function_63_140C81830();
extern "C" void Function_64_1408F30D0();
extern "C" void Function_65_1408F3240();
extern "C" void Function_66_1408F32A0();
extern "C" void Function_67_1408F6360();
extern "C" void Function_68_140C83740();
extern "C" void Function_69_140C836E0();
extern "C" void Function_70_140C83630();
extern "C" void Function_71_140C83580();
extern "C" void Function_72_140C834A0();
extern "C" void Function_73_140C83310();
extern "C" void Function_74_140C832A0();
extern "C" void Function_75_140C83230();
extern "C" void Function_76_140C83170();
extern "C" void Function_77_140C83100();
extern "C" void Function_78_140C83030();
extern "C" void Function_79_140C82F50();
extern "C" void Function_80_140C82E90();
extern "C" void Function_81_140C82E00();
extern "C" void Function_82_140C82D30();
extern "C" void Function_83_140C82C50();
extern "C" void Function_84_140C82B90();
extern "C" void Function_85_1407AEC60();
extern "C" void Function_86_1407AEC60();
extern "C" void Function_87_140C82B40();
extern "C" void Function_88_140C82A70();
extern "C" void Function_89_140C82A10();
extern "C" void Function_90_140C82940();
extern "C" void Function_91_140C828A0();
extern "C" void Function_92_140C827F0();
extern "C" void Function_93_140C82780();
extern "C" void Function_94_140C82720();
extern "C" void Function_95_140C82680();
extern "C" void Function_96_1408F5110();
extern "C" void Function_97_1408F5060();
extern "C" void Function_98_1408F5000();
extern "C" void Function_99_1408F4F60();
extern "C" void Function_100_1408F4EC0();
extern "C" void Function_101_1408F4E60();
extern "C" void Function_102_140C82620();
extern "C" void Function_103_140C825C0();
extern "C" void Function_104_140C82550();
extern "C" void Function_105_140C82500();
extern "C" void Function_106_140C824B0();
extern "C" void Function_107_140C82440();
extern "C" void Function_108_140C82380();
extern "C" void Function_109_140C82330();
extern "C" void Function_110_140C822A0();
extern "C" void Function_112_1408F3E50();
extern "C" void Function_114_140C81940();
extern "C" void Function_115_140C81980();
extern "C" void Function_116_140C82240();
extern "C" void Function_117_140C821E0();
extern "C" void Function_118_140C82170();
extern "C" void Function_119_140C819C0();
extern "C" void Function_164_1408F4260();
extern "C" void Function_1401B3280();
extern "C" void Function_1401F9930();
extern "C" void Function_14021DED0();
extern "C" void Function_14042FFB0();
extern "C" void Function_1407AD660();
extern "C" void Function_1407AEC60();
extern "C" void Function_1408B1C50();
extern "C" void Function_1408B1DD0();
extern "C" void Function_1408B2110();
extern "C" void Function_1408B2230();
extern "C" void Function_1408B23E0();
extern "C" void Function_1408B25E0();
extern "C" void Function_1408B37E0();
extern "C" void Function_1408CC1A0();
extern "C" void Function_1408CC580();
extern "C" void Function_1408CC590();
extern "C" void Function_1408CC5F0();
extern "C" void Function_1408CC620();
extern "C" void Function_1408CCEB0();
extern "C" void Function_1408CCF00();
extern "C" void Function_1408D4630();
extern "C" void Function_1408D46D0();
extern "C" void Function_1408D4770();
extern "C" void Function_1408D4810();
extern "C" void Function_1408D4FC0();
extern "C" void Function_1408D4FF0();
extern "C" void Function_1408D5020();
extern "C" void Function_1408D5040();
extern "C" void Function_1408D53C0();
extern "C" void Function_1408F1EC0();
extern "C" void Function_1408F1FF0();
extern "C" void Function_1408F27E0();
extern "C" void Function_1408F30D0();
extern "C" void Function_1408F3240();
extern "C" void Function_1408F32A0();
extern "C" void Function_1408F3E50();
extern "C" void Function_1408F4260();
extern "C" void Function_1408F4E60();
extern "C" void Function_1408F4EC0();
extern "C" void Function_1408F4F60();
extern "C" void Function_1408F5000();
extern "C" void Function_1408F5060();
extern "C" void Function_1408F5110();
extern "C" void Function_1408F6360();
extern "C" void Function_1408F6400();
extern "C" void Function_1408F6500();
extern "C" void Function_1408F6860();
extern "C" void Function_1408F6A00();
extern "C" void Function_1408F6B10();
extern "C" void Function_1408F6C60();
extern "C" void Function_1408F6D80();
extern "C" void Function_1408F6F90();
extern "C" void Function_1408F7020();
extern "C" void Function_1408F7100();
extern "C" void Function_1408F71E0();
extern "C" void Function_1408F72B0();
extern "C" void Function_1408F7540();
extern "C" void Function_1408F7610();
extern "C" void Function_1408F76D0();
extern "C" void Function_1408F77B0();
extern "C" void Function_1408F7850();
extern "C" void Function_1408F78F0();
extern "C" void Function_1408F7980();
extern "C" void Function_1408F7A00();
extern "C" void Function_1408F7A70();
extern "C" void Function_1408F7AF0();
extern "C" void Function_140C45C50();
extern "C" void Function_140C45D70();
extern "C" void Function_140C47590();
extern "C" void Function_140C475A0();
extern "C" void Function_140C475B0();
extern "C" void Function_140C475C0();
extern "C" void Function_140C47710();
extern "C" void Function_140C47740();
extern "C" void Function_140C478A0();
extern "C" void Function_140C479F0();
extern "C" void Function_140C47B00();
extern "C" void Function_140C47BC0();
extern "C" void Function_140C47CD0();
extern "C" void Function_140C47E90();
extern "C" void Function_140C48200();
extern "C" void Function_140C48220();
extern "C" void Function_140C482A0();
extern "C" void Function_140C48310();
extern "C" void Function_140C483F0();
extern "C" void Function_140C5BF90();
extern "C" void Function_140C5C300();
extern "C" void Function_140C617D0();
extern "C" void Function_140C617E0();
extern "C" void Function_140C67670();
extern "C" void Function_140C67680();
extern "C" void Function_140C67770();
extern "C" void Function_140C67820();
extern "C" void Function_140C678F0();
extern "C" void Function_140C679C0();
extern "C" void Function_140C67A90();
extern "C" void Function_140C67B40();
extern "C" void Function_140C67C40();
extern "C" void Function_140C67D40();
extern "C" void Function_140C67E40();
extern "C" void Function_140C67F40();
extern "C" void Function_140C68030();
extern "C" void Function_140C680D0();
extern "C" void Function_140C68BB0();
extern "C" void Function_140C80BA0();
extern "C" void Function_140C80C70();
extern "C" void Function_140C80D70();
extern "C" void Function_140C80E20();
extern "C" void Function_140C80F00();
extern "C" void Function_140C80FE0();
extern "C" void Function_140C81020();
extern "C" void Function_140C81160();
extern "C" void Function_140C81250();
extern "C" void Function_140C81390();
extern "C" void Function_140C814D0();
extern "C" void Function_140C81600();
extern "C" void Function_140C81710();
extern "C" void Function_140C81830();
extern "C" void Function_140C81940();
extern "C" void Function_140C81980();
extern "C" void Function_140C819C0();
extern "C" void Function_140C82170();
extern "C" void Function_140C821E0();
extern "C" void Function_140C82240();
extern "C" void Function_140C822A0();
extern "C" void Function_140C82330();
extern "C" void Function_140C82380();
extern "C" void Function_140C82440();
extern "C" void Function_140C824B0();
extern "C" void Function_140C82500();
extern "C" void Function_140C82550();
extern "C" void Function_140C825C0();
extern "C" void Function_140C82620();
extern "C" void Function_140C82680();
extern "C" void Function_140C82720();
extern "C" void Function_140C82780();
extern "C" void Function_140C827F0();
extern "C" void Function_140C828A0();
extern "C" void Function_140C82940();
extern "C" void Function_140C82A10();
extern "C" void Function_140C82A70();
extern "C" void Function_140C82B40();
extern "C" void Function_140C82B90();
extern "C" void Function_140C82C50();
extern "C" void Function_140C82D30();
extern "C" void Function_140C82E00();
extern "C" void Function_140C82E90();
extern "C" void Function_140C82F50();
extern "C" void Function_140C83030();
extern "C" void Function_140C83100();
extern "C" void Function_140C83170();
extern "C" void Function_140C83230();
extern "C" void Function_140C832A0();
extern "C" void Function_140C83310();
extern "C" void Function_140C834A0();
extern "C" void Function_140C83580();
extern "C" void Function_140C83630();
extern "C" void Function_140C836E0();
extern "C" void Function_140C83740();
extern "C" void Function_140C837B0();
extern "C" void Function_140C838B0();
extern "C" void Function_140C839F0();
extern "C" void Function_140C83A90();
extern "C" void Function_140C83B00();
extern "C" void Function_140C83BE0();
extern "C" void Function_140C83CC0();
extern "C" void Function_140C83D10();
extern "C" void Function_140C83D60();
extern "C" void Function_140C83DB0();
}

// @decomp va=0x140c693f0 symbol=Script_RegisterSharedGameFunctions status=cleaned name=Script_RegisterSharedGameFunctions subsys=server_and_world
extern "C" void Script_RegisterSharedGameFunctions(SharedVScript::Context* vm)
{
    using namespace SharedVScript;
    g_Count_169509718 = 0;
    RegisterConstants_140C4E270(vm);
    Register_140B71110(vm);
    vm->vm->shared->callback = Callback_140C68300;
    {
        static Entry entry;
        entry.help = "Generate a random floating point number in [0, A)";
        entry.args.Clear();
        entry.signature = ".n";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "float";
        entry.name = "RandomFloat";
        entry.native = "SHARED_SCRIPT( Script_RandomFloat )";
        entry.type = 1;
        entry.paramCount = 0;
        entry.callback = Function_0_140C80BA0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Generate a random floating point number in [A, B)";
        entry.args.Clear();
        entry.signature = ".nn";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "float, float";
        entry.name = "RandomFloatRange";
        entry.native = "SHARED_SCRIPT( Script_RandomFloatRange )";
        entry.type = 1;
        entry.paramCount = 0;
        entry.callback = Function_1_140C80C70;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Generate a random integer in [0, A)";
        entry.args.Clear();
        entry.signature = ".n";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "int";
        entry.name = "RandomInt";
        entry.native = "SHARED_SCRIPT( Script_RandomInt )";
        entry.type = 5;
        entry.paramCount = 0;
        entry.callback = Function_2_140C80D70;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Generate a random integer in [A, B)";
        entry.args.Clear();
        entry.signature = ".nn";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "int, int";
        entry.name = "RandomIntRange";
        entry.native = "SHARED_SCRIPT( Script_RandomIntRange )";
        entry.type = 5;
        entry.paramCount = 0;
        entry.callback = Function_3_140C80E20;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Generate a random integer in [A, B]";
        entry.args.Clear();
        entry.signature = ".nn";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "int, int";
        entry.name = "RandomIntRangeInclusive";
        entry.native = "SHARED_SCRIPT( Script_RandomIntRangeInclusive )";
        entry.type = 5;
        entry.paramCount = 0;
        entry.callback = Function_4_140C80F00;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Returns true if this is server script";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsServer";
        entry.native = "IsServer";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_5_140C83DB0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if this is client script";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsClient";
        entry.native = "IsClient";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_6_1407AD660;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if this is UI script";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsUI";
        entry.native = "IsUI";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_7_1407AD660;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if the game was launched with \"-tools\".";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsToolsMode";
        entry.native = "IsToolsMode";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_8_140C83D60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if the game was launched with \"-fnf\".";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsFNF";
        entry.native = "IsFNF";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_9_140C83D10;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if the game was launched with \"-qa\".";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsQA";
        entry.native = "IsQA";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_10_140C83CC0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if the game was launched with the specified parameter.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Dev_CommandLineHasParm";
        entry.native = "Dev_CommandLineHasParm";
        entry.paramCount = 1;
        Bind_140317360(&entry, Function_1408D4FC0);
        entry.callback = Function_11_1408F7AF0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns the string following the parameter if it exists.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Dev_CommandLineParmValue";
        entry.native = "Dev_CommandLineParmValue";
        entry.paramCount = 1;
        Bind_140699E40(&entry, Function_1408D4FF0);
        entry.callback = Function_12_1408F7A70;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Removes parameter from the command line. Useful if you want a command line parameter to only be effective once.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Dev_CommandLineRemoveParm";
        entry.native = "Dev_CommandLineRemoveParm";
        entry.paramCount = 1;
        Bind_140698E30(&entry, Function_1408D5020);
        entry.callback = Function_13_1408F7A00;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Adds parameter to the command line. Useful to change code/scrip the command line. Pass in the key and value.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Dev_CommandLineAddParm";
        entry.native = "Dev_CommandLineAddParm";
        entry.paramCount = 1;
        Bind_14069C2C0(&entry, Function_1408D5040);
        entry.callback = Function_14_1408F7980;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "empty function: takes int, bool, float, returns 1";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "NativeFuncTest";
        entry.native = "NativeFuncTest";
        entry.paramCount = 0;
        Bind_1408F19A0(&entry, Function_14021DED0);
        entry.callback = Function_15_1408F78F0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the level of 'developer'";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetDeveloperLevel";
        entry.native = "GetDeveloperLevel";
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Function_16_1408F7850;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the integer value of the 'bug_reproNum' convar";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetBugReproNum";
        entry.native = "GetBugReproNum";
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Function_17_1408F77B0;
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
        entry.params = "string flagName";
        entry.name = "WhenBuildFlag";
        entry.native = "WhenBuildFlag";
        entry.paramCount = 0;
        Bind_140317360(&entry, Function_1401F9930);
        entry.callback = Function_18_1407AD660;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Wraps given angle to [-180, 180] range";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "AngleNormalize";
        entry.native = "Script_AngleNormalize";
        entry.paramCount = 0;
        Bind_14069B800(&entry, Function_14042FFB0);
        entry.callback = Function_19_1408F76D0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given an absolute angle and absolute direction vector, returns a local direction vector; one that is relative to the absolute angle's axes";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CalcRelativeVector";
        entry.native = "Script_CalcRelativeVector";
        entry.paramCount = 0;
        Bind_140699A50(&entry, Function_1408B1C50);
        entry.callback = Function_20_1408F7610;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given an angle and vector, returns the angular difference needed to face from the given angle to the given vector";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CalcRelativeAngles";
        entry.native = "Script_CalcRelativeAngles";
        entry.paramCount = 0;
        Bind_140699A50(&entry, Function_1408B1DD0);
        entry.callback = Function_21_1408F7540;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given an absolute origin, return the origin relative to the given entity";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CalcOriginRelativeToEntity";
        entry.native = "Script_CalcOriginRelativeToEntity";
        entry.paramCount = 0;
        Bind_1408F1A70(&entry, Function_140C45C50);
        entry.callback = Function_22_140C83BE0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given some absolute angles, return the angles relative to the given entity";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CalcAnglesRelativeToEntity";
        entry.native = "Script_CalcAnglesRelativeToEntity";
        entry.paramCount = 0;
        Bind_1408F1A70(&entry, Function_140C45D70);
        entry.callback = Function_23_140C83B00;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given an absolute origin, return the origin relative to the given absolute origin and angles";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CalcOriginRelativeToAbsOriginAngles";
        entry.native = "Script_CalcOriginRelativeToAbsOriginAngles";
        entry.paramCount = 0;
        Bind_1408F1B10(&entry, Function_1408B2110);
        entry.callback = Function_24_1408F72B0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given some absolute angles, return the angles relative to the given absolute origin and angles";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CalcAnglesRelativeToAbsOriginAngles";
        entry.native = "Script_CalcAnglesRelativeToAbsOriginAngles";
        entry.paramCount = 0;
        Bind_1408F1B10(&entry, Function_1408B2230);
        entry.callback = Function_25_1408F71E0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given some angles, an axis of rotation vector, and degree angle offset: Returns the angles rotated about the axis by the offset";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "RotateAnglesAboutAxis";
        entry.native = "Script_RotateAnglesAboutAxis";
        entry.paramCount = 0;
        Bind_1408F1BE0(&entry, Function_1408B23E0);
        entry.callback = Function_26_1408F7100;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a vector, an axis of rotation vector, and degree angle offset: Returns the vector rotated about the axis by the offset";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "VectorRotateAxis";
        entry.native = "Script_VectorRotateAxis";
        entry.paramCount = 0;
        Bind_1408F1BE0(&entry, Function_1408B25E0);
        entry.callback = Function_27_1408F7020;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given an angle and vector, returns the angular difference needed to face from the given angle to the given vector";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "BoxIntersectsBox";
        entry.native = "Script_IsBoxIntersectingBox";
        entry.paramCount = 0;
        Bind_1408F1CB0(&entry, Function_1408D53C0);
        entry.callback = Function_28_1408F6F90;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "For debugging";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "TriggerBreakpoint";
        entry.native = "Script_TriggerBreakpoint";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_29_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Prints to the game's spam logfile (usually stored in DevNet).";
        entry.args.Clear();
        entry.signature = ".s";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "( string )";
        entry.name = "SpamLog";
        entry.native = "SHARED_SCRIPT( ScriptPrintToSpamLog )";
        entry.type = 0;
        entry.paramCount = 0;
        entry.callback = Function_30_1407AEC60;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Initialize profile entry with name.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PerfInitLabel";
        entry.native = "Script_PerfInitLabel";
        entry.paramCount = 0;
        Bind_140698FB0(&entry, Function_1401B3280);
        entry.callback = Function_31_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Start timer for profile entry.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PerfStart";
        entry.native = "Script_PerfStart";
        entry.paramCount = 0;
        Bind_140698290(&entry, Function_1401B3280);
        entry.callback = Function_32_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "End the timer for profile entry.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PerfEnd";
        entry.native = "Script_PerfEnd";
        entry.paramCount = 0;
        Bind_140698290(&entry, Function_1401B3280);
        entry.callback = Function_33_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Clear all data";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PerfClearAll";
        entry.native = "Script_PerfClearAll";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_34_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Reset just the timing data, keep labels.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PerfReset";
        entry.native = "Script_PerfReset_ScriptCmd";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_35_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Print profile data.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PerfDump";
        entry.native = "Script_PerfDump_ScriptCmd";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_36_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Start rpof timer for index.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "RProfStart";
        entry.native = "Script_RProfStart";
        entry.paramCount = 0;
        Bind_140698FB0(&entry, Function_1401B3280);
        entry.callback = Function_37_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "End rpof timer for index.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "RProfEnd";
        entry.native = "Script_RProfEnd";
        entry.paramCount = 0;
        Bind_140698290(&entry, Function_1401B3280);
        entry.callback = Function_38_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Start a timer.  Use TimerEnd to get the elapsed time.  Only one Timer can be active at a time.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "TimerStart";
        entry.native = "Script_TimerStart";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_39_140C83A90;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "End the timer started with TimerStart.  Return milliseconds since TimerStart was called.  Only one Timer can be active at a time.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "TimerEnd";
        entry.native = "Script_TimerEnd";
        entry.paramCount = 0;
        entry.type = 1;
        entry.callback = Function_40_140C839F0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns first parameter clamped between first and second parameter.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "clamp";
        entry.native = "Script_Clamp";
        entry.paramCount = 0;
        Bind_1408F1DB0(&entry, Function_1408CC1A0);
        entry.callback = Function_41_1408F6D80;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Interpolate with cubic hermite during ease-in and ease-out times";
        entry.args.Clear();
        entry.signature = ".nnnn";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "float";
        entry.params = "startTime, moveTime, easeIn, easeOut";
        entry.name = "Interpolate";
        entry.native = "SHARED_SCRIPT( Script_Interpolate )";
        entry.type = 1;
        entry.paramCount = 0;
        entry.callback = Function_42_140C80FE0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Linearly interpolate between two vectors";
        entry.args.Clear();
        entry.signature = ".vvn";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "vector";
        entry.params = "vecFrom, vecTo, percent";
        entry.name = "LerpVector";
        entry.native = "SHARED_SCRIPT( Script_LerpVector )";
        entry.type = 3;
        entry.paramCount = 0;
        entry.callback = Function_43_1408F1EC0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Spherically linear interpolate between two vectors";
        entry.args.Clear();
        entry.signature = ".vvn";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "vector";
        entry.params = "vecFrom, vecTo, percent";
        entry.name = "SlerpVector";
        entry.native = "SHARED_SCRIPT( Script_SlerpVector )";
        entry.type = 3;
        entry.paramCount = 0;
        entry.callback = Function_44_1408F1FF0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Get a random 2d point in a circle, as a 3d point, with optional 3d base";
        entry.args.Clear();
        entry.signature = ".n.";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "vector";
        entry.params = "radius, base3D_or_null";
        entry.name = "GetRandom3DPointIn2DCircle";
        entry.native = "SHARED_SCRIPT( Script_GetRandom3DPointIn2DCircle )";
        entry.type = 3;
        entry.paramCount = 0;
        entry.callback = Function_45_140C81020;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Map a value V from C to D. Linear interpolate between A and B mapped to C and D";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Graph";
        entry.native = "Script_Graph";
        entry.paramCount = 0;
        Bind_1408F2260(&entry, Function_1408CC580);
        entry.callback = Function_46_1408F6C60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Map a value V from C to D. If V <= A, result = C. If V >= B, result = D. Otherwise linearly interpolate between A and B mapped to C and D";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GraphCapped";
        entry.native = "Script_GraphCapped";
        entry.paramCount = 0;
        Bind_1408F2260(&entry, Function_1408CC590);
        entry.callback = Function_47_1408F6B10;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Map a value V from Vector C to Vector D. If V <= A, result = C. If V >= B, result = D. Otherwise linearly interpolate between A and B mapped to C and D";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GraphCappedVector";
        entry.native = "Script_GraphCappedVector";
        entry.paramCount = 0;
        Bind_1408F2380(&entry, Function_1408CC5F0);
        entry.callback = Function_48_1408F6A00;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Remap [0,1] to a cosine curved [0,1]";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Smooth01";
        entry.native = "Script_Smooth01";
        entry.paramCount = 0;
        Bind_14069B800(&entry, Function_1408CC620);
        entry.callback = Function_49_1408F6860;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Interpolate between values, preserving velocity (so it is smooth)";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SmoothCD";
        entry.native = "Script_SmoothCD";
        entry.paramCount = 0;
        Bind_1408F24A0(&entry, Function_140C5BF90);
        entry.callback = Function_50_140C838B0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Interpolate between values, preserving velocity (so it is smooth)";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SmoothCDVector";
        entry.native = "Script_SmoothCDVector";
        entry.paramCount = 0;
        Bind_1408F25C0(&entry, Function_140C5C300);
        entry.callback = Function_51_140C837B0;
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
        entry.name = "ApproachAngle";
        entry.native = "Script_ApproachAngle";
        entry.paramCount = 0;
        Bind_1408F1DB0(&entry, Function_1408CCEB0);
        entry.callback = Function_52_1408F6500;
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
        entry.name = "ExponentialDeltaAngle";
        entry.native = "Script_ExponentialDeltaAngle";
        entry.paramCount = 0;
        Bind_1408F26E0(&entry, Function_1408CCF00);
        entry.callback = Function_53_1408F6400;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Call before reloading scripts";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ReloadingScriptsBegin";
        entry.native = "Script_ReloadingScriptsBegin";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_54_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Call after reloading scripts";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "ReloadingScriptsEnd";
        entry.native = "Script_ReloadingScriptsEnd";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Function_55_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset name, returns an object that represents the (unmodded) block of data for calls into GetSettingsBlockInt/Float/etc.";
        entry.returnType = "var";
        entry.params = "asset settingsAssetName";
        entry.name = "GetSettingsBlockForAsset";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockForAsset )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_56_1408F27E0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.returnType = "bool";
        entry.params = "var settingsBlock, string fieldName";
        entry.name = "GetSettingsBlockBool";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockBool )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_57_140C81160;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.returnType = "int";
        entry.params = "var settingsBlock, string fieldName";
        entry.name = "GetSettingsBlockInt";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockInt )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_58_140C81250;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.returnType = "float";
        entry.params = "var settingsBlock, string fieldName";
        entry.name = "GetSettingsBlockFloat";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockFloat )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_59_140C81390;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.returnType = "vector";
        entry.params = "var settingsBlock, string fieldName";
        entry.name = "GetSettingsBlockVector";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockVector )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_60_140C814D0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.returnType = "string";
        entry.params = "var settingsBlock, string fieldName";
        entry.name = "GetSettingsBlockString";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockString )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_61_140C81600;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.returnType = "asset";
        entry.params = "var settingsBlock, string fieldName";
        entry.name = "GetSettingsBlockAsset";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockAsset )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_62_140C81710;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.returnType = "asset";
        entry.params = "var settingsBlock, string fieldName";
        entry.name = "GetSettingsBlockStringAsAsset";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockStringAsAsset )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_63_140C81830;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its array in that setting block, and returns an object representing the array. Throws a script error if the field does not exist.";
        entry.returnType = "var";
        entry.params = "var settingsBlock, string fieldName";
        entry.name = "GetSettingsBlockArray";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsBlockArray )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_64_1408F30D0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings array (from GetSettingsBlockArray), returns the number of elements in the array.";
        entry.returnType = "int";
        entry.params = "var settingsArray";
        entry.name = "GetSettingsArraySize";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsArraySize )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_65_1408F3240;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings array (from GetSettingsBlockArray), returns the requested element of the array as a settings block.";
        entry.returnType = "var";
        entry.params = "var settingsArray, int index";
        entry.name = "GetSettingsArrayElem";
        entry.native = "SHARED_SCRIPT( Script_GetSettingsArrayElem )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_66_1408F32A0;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset name, returns the 31-bit \"unique ID\" that was generated for it in Bakery.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "asset settingsAssetName";
        entry.name = "GetUniqueIdForSettingsAsset";
        entry.native = "Script_GetUniqueIdForSettingsAsset";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Function_1408B37E0);
        entry.callback = Function_67_1408F6360;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a 31-bit unique ID for a settings asset, returns the settings asset name.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "asset";
        entry.params = "int uniqueId";
        entry.name = "GetSettingsAssetForUniqueId";
        entry.native = "Script_GetSettingsAssetForUniqueId";
        entry.paramCount = 0;
        Bind_1408F3420(&entry, Function_140C479F0);
        entry.callback = Function_68_140C83740;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetGlobalSettingsBool";
        entry.native = "Script_GetGlobalSettingsBool";
        entry.paramCount = 0;
        Bind_1408F3490(&entry, Function_140C47590);
        entry.callback = Function_69_140C836E0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetGlobalSettingsInt";
        entry.native = "Script_GetGlobalSettingsInt";
        entry.paramCount = 0;
        Bind_1408F3530(&entry, Function_140C475A0);
        entry.callback = Function_70_140C83630;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetGlobalSettingsFloat";
        entry.native = "Script_GetGlobalSettingsFloat";
        entry.paramCount = 0;
        Bind_1408F35D0(&entry, Function_140C475B0);
        entry.callback = Function_71_140C83580;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetGlobalSettingsVector";
        entry.native = "Script_GetGlobalSettingsVector";
        entry.paramCount = 0;
        Bind_1408F3670(&entry, Function_140C47710);
        entry.callback = Function_72_140C834A0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetGlobalSettingsString";
        entry.native = "Script_GetGlobalSettingsString";
        entry.paramCount = 0;
        Bind_1408F3710(&entry, Function_140C475C0);
        entry.callback = Function_73_140C83310;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetGlobalSettingsAsset";
        entry.native = "Script_GetGlobalSettingsAsset";
        entry.paramCount = 0;
        Bind_1408F37B0(&entry, Function_140C47740);
        entry.callback = Function_74_140C832A0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetGlobalSettingsStringAsAsset";
        entry.native = "Script_GetGlobalSettingsStringAsAsset";
        entry.paramCount = 0;
        Bind_1408F37B0(&entry, Function_140C478A0);
        entry.callback = Function_75_140C83230;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Slow dev ONLY. Given a player setting name and key, resolves a string key to its value in that setting info file";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Dev_GetAISettingByKeyField_Global";
        entry.native = "Script_GetAISettingByKeyField_Global";
        entry.paramCount = 2;
        Bind_1408F3850(&entry, Function_140C47B00);
        entry.callback = Function_76_140C83170;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Slow dev ONLY. Given a player setting name and key, resolves a string key to its asset value in that setting info file";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "Dev_GetAISettingAssetByKeyField_Global";
        entry.native = "Script_GetAISettingAssetByKeyField_Global";
        entry.paramCount = 2;
        Bind_1408F38F0(&entry, Function_140C47BC0);
        entry.callback = Function_77_140C83100;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a weapon name and key, resolves a string key to its value in that weapons info file. Assumes no mods set.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetWeaponInfoFileKeyField_Global";
        entry.native = "GetWeaponInfoFileKeyField_Global";
        entry.paramCount = 0;
        Bind_1408F3850(&entry, Function_140C48200);
        entry.callback = Function_78_140C83030;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a weapon name, a list of weapon mods to apply, and key, returns the value of that field in that weapons info file.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "var";
        entry.params = "string weaponName, array< string > modArray, string key";
        entry.name = "GetWeaponInfoFileKeyField_WithMods_Global";
        entry.native = "GetWeaponInfoFileKeyField_WithMods_Global";
        entry.paramCount = 0;
        Bind_1408F3990(&entry, Function_140C47E90);
        entry.callback = Function_79_140C82F50;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a weapon name, returns a list of the mods available on that weapon";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "array< string >";
        entry.params = "string weaponName";
        entry.name = "GetWeaponMods_Global";
        entry.native = "GetWeaponMods_Global";
        entry.paramCount = 0;
        Bind_1408F3A60(&entry, Function_140C48310);
        entry.callback = Function_80_140C82E90;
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
        entry.params = "entity ent, string weaponName, array< string > modArray";
        entry.name = "SetBodyGroupsForWeaponConfig";
        entry.native = "Script_SetBodyGroupsForWeaponConfig";
        entry.paramCount = 0;
        Bind_1408F3AD0(&entry, Function_140C47CD0);
        entry.callback = Function_81_140C82E00;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a weapon name and key, resolves a string key to its value in that weapons info file. Assumes no mods set.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "asset";
        entry.params = "string weaponname, string key";
        entry.name = "GetWeaponInfoFileKeyFieldAsset_Global";
        entry.native = "GetWeaponInfoFileKeyFieldAsset_Global";
        entry.paramCount = 0;
        Bind_1408F38F0(&entry, Function_140C48220);
        entry.callback = Function_82_140C82D30;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given a weapon name, a list of weapon mods to apply, and key, returns the value of that field in that weapons info file.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "asset";
        entry.params = "string weaponName, array< string > modArray, string key";
        entry.name = "GetWeaponInfoFileKeyFieldAsset_WithMods_Global";
        entry.native = "GetWeaponInfoFileKeyFieldAsset_WithMods_Global";
        entry.paramCount = 0;
        Bind_1408F3BA0(&entry, Function_140C482A0);
        entry.callback = Function_83_140C82C50;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Given ( entity, hitboxIndex ) - returns the hitgroup for the hitbox on that entity";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetHitgroupForHitboxOnEntity";
        entry.native = "GetHitgroupForHitboxOnEntity";
        entry.paramCount = 0;
        Bind_1408F3C70(&entry, Function_140C483F0);
        entry.callback = Function_84_140C82B90;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Check out file from P4";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DevP4Checkout";
        entry.native = "ScriptDevP4Checkout";
        entry.paramCount = 1;
        Bind_140698E30(&entry, Function_1401B3280);
        entry.callback = Function_85_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Add or edit a file to P4";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DevP4Add";
        entry.native = "ScriptDevP4Add";
        entry.paramCount = 1;
        Bind_140698E30(&entry, Function_1401B3280);
        entry.callback = Function_86_1407AEC60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Append string to a temp buffer. Dev only.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DevTextBufferWrite";
        entry.native = "ScriptDevTextBufferWrite";
        entry.paramCount = 1;
        Bind_140698E30(&entry, Function_140C67670);
        entry.callback = Function_87_140C82B40;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Append string to a temp buffer. Dev only.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DevTextBufferClear";
        entry.native = "ScriptDevTextBufferClear";
        entry.paramCount = 1;
        entry.type = 0;
        entry.callback = Function_88_140C82A70;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Dump temp buffer out to specified path/filename.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DevTextBufferDumpToFile";
        entry.native = "ScriptDevTextBufferDumpToFile";
        entry.paramCount = 1;
        Bind_140317360(&entry, Function_140C67680);
        entry.callback = Function_89_140C82A10;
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
        entry.name = "GetPersistentDataDefScriptVersion";
        entry.native = "ScriptGetPersistentDataDefScriptVersion";
        entry.paramCount = 1;
        entry.type = 5;
        entry.callback = Function_90_140C82940;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get a count of how many distinct values the given enum has.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PersistenceGetEnumCount";
        entry.native = "ScriptPersistenceGetEnumCount";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Function_140C67770);
        entry.callback = Function_91_140C828A0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get a count of how many distinct values the given enum has.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PersistenceGetEnumIndexForItemName";
        entry.native = "ScriptPersistenceGetEnumIndexForItemName";
        entry.paramCount = 0;
        Bind_1408F3D10(&entry, Function_140C67820);
        entry.callback = Function_92_140C827F0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get a count of how many distinct values the given enum has.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PersistenceGetEnumItemNameForIndex";
        entry.native = "ScriptPersistenceGetEnumItemNameForIndex";
        entry.paramCount = 0;
        Bind_140843220(&entry, Function_140C678F0);
        entry.callback = Function_93_140C82780;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if the given enum value contains the given value.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PersistenceEnumValueIsValid";
        entry.native = "ScriptPersistenceEnumValueIsValid";
        entry.paramCount = 0;
        Bind_14069BDA0(&entry, Function_140C679C0);
        entry.callback = Function_94_140C82720;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Get a count of how many elements the given item has.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "PersistenceGetArrayCount";
        entry.native = "ScriptPersistenceGetArrayCount";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Function_140C67A90);
        entry.callback = Function_95_140C82680;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sets the XP required for a player to get to a certain level";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetXPForLevel";
        entry.native = "Script_SetXPForLevel";
        entry.paramCount = 0;
        Bind_140698F10(&entry, Function_140C617E0);
        entry.callback = Function_96_1408F5110;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets level for a player with a given amount of XP";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetLevelForXP";
        entry.native = "Script_GetLevelForXP";
        entry.paramCount = 0;
        Bind_140698D50(&entry, Function_140C617D0);
        entry.callback = Function_97_1408F5060;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the value of a convar as a string";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetConVarString";
        entry.native = "Script_GetConVarString";
        entry.paramCount = 0;
        Bind_140699E40(&entry, Function_1408D4630);
        entry.callback = Function_98_1408F5000;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the value of a convar as an integer";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetConVarInt";
        entry.native = "Script_GetConVarInt";
        entry.paramCount = 0;
        Bind_1406981B0(&entry, Function_1408D46D0);
        entry.callback = Function_99_1408F4F60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the value of a convar as a float";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetConVarFloat";
        entry.native = "Script_GetConVarFloat";
        entry.paramCount = 0;
        Bind_140699440(&entry, Function_1408D4770);
        entry.callback = Function_100_1408F4EC0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the value of a convar as a boolean";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetConVarBool";
        entry.native = "Script_GetConVarBool";
        entry.paramCount = 0;
        Bind_140317360(&entry, Function_1408D4810);
        entry.callback = Function_101_1408F4E60;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sets the value of a convar with a string";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetConVarString";
        entry.native = "Script_SetConVarString";
        entry.paramCount = 0;
        Bind_14069C2C0(&entry, Function_140C67B40);
        entry.callback = Function_102_140C82620;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sets the value of a convar with an integer";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetConVarInt";
        entry.native = "Script_SetConVarInt";
        entry.paramCount = 0;
        Bind_1407A6960(&entry, Function_140C67C40);
        entry.callback = Function_103_140C825C0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sets the value of a convar with a float";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetConVarFloat";
        entry.native = "Script_SetConVarFloat";
        entry.paramCount = 0;
        Bind_140698C40(&entry, Function_140C67D40);
        entry.callback = Function_104_140C82550;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sets the value of a convar with a boolean";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetConVarBool";
        entry.native = "Script_SetConVarBool";
        entry.paramCount = 0;
        Bind_1408F3DB0(&entry, Function_140C67E40);
        entry.callback = Function_105_140C82500;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Sets the value of a convar to its internal default value";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "SetConVarToDefault";
        entry.native = "Script_SetConVarToDefault";
        entry.paramCount = 0;
        Bind_140698E30(&entry, Function_140C67F40);
        entry.callback = Function_106_140C824B0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Returns if an entity is a magnetic target";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsMagneticTarget";
        entry.native = "Script_IsMagneticTarget";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Function_140C68030);
        entry.callback = Function_107_140C82440;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Is entity a turret";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsTurret";
        entry.native = "Script_IsTurret";
        entry.paramCount = 0;
        Bind_140699C20(&entry, Function_140C680D0);
        entry.callback = Function_108_140C82380;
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
        entry.name = "EverythingUnlockedConVarEnabled";
        entry.native = "Script_EverythingUnlockedConVarEnabled";
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Function_109_140C82330;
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
        entry.name = "GetUnixTimestamp";
        entry.native = "Script_GetUnixTimestamp";
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Function_110_140C822A0;
        Register_141056040(vm, &entry, false);
    }
    Register_140B75920(vm);
    {
        static Entry entry;
        entry.help = "Gets the color ID for the specified colorName.";
        entry.returnType = "int";
        entry.params = "string colorName";
        entry.name = "ColorPalette_GetIDFromString";
        entry.native = "SHARED_SCRIPT( Script_ColorPalette_GetIDFromString )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_112_1408F3E50;
        Register_141056040(vm, &entry, true);
    }
    Register_1408D5070(vm);
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "int versionMajor, int versionMinor, table keyValuePairs";
        entry.name = "CreatePINTelemetryHeader";
        entry.native = "SHARED_SCRIPT( Script_CreatePINTelemetryHeader )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_114_140C81940;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "string eventName, table headerKeyValuePairs, table bodyKeyValuePairs";
        entry.name = "AddPINTelemetryEvent";
        entry.native = "SHARED_SCRIPT( Script_AddPINTelemetryEvent )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_115_140C81980;
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.help = "Gets the platform name the way PIN likes it";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetPINPlatformName";
        entry.native = "Script_GetPINPlatformName";
        entry.paramCount = 0;
        entry.type = 34;
        entry.callback = Function_116_140C82240;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the title ID for PIN";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "GetPINTitleId";
        entry.native = "Script_GetPINTitleId";
        entry.paramCount = 0;
        entry.type = 34;
        entry.callback = Function_117_140C821E0;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Set the legendary view model and world model for the weapon. These values override the default values for the weapon. Set the values to \"\" to use default world or view model again.";
        entry.args.Clear();
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "string weaponName, int legendaryIndex, asset viewModelName, asset worldModelName";
        entry.name = "SetWeaponLegendaryModel";
        entry.native = "Script_SetWeaponLegendaryModel";
        entry.paramCount = 0;
        Bind_1408F4120(&entry, Function_140C68BB0);
        entry.callback = Function_118_140C82170;
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.help = "Setup an optic appearance override for this weapon type.";
        entry.returnType = "void";
        entry.params = "string weaponName, string oaName, int overrideIndex, OpticAppearanceOverride oao";
        entry.name = "SetupOpticAppearanceOverride";
        entry.native = "SHARED_SCRIPT( Script_SetupOpticAppearanceOverride )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_119_140C819C0;
        Register_141056040(vm, &entry, true);
    }
    RegisterConstant_1410572A0(vm, "GRX_ITEMFLAVORMODE_NONE", 0);
    RegisterConstant_1410572A0(vm, "GRX_ITEMFLAVORMODE_REGULAR", 1);
    RegisterConstant_1410572A0(vm, "GRX_ITEMFLAVORMODE_PACK", 2);
    RegisterConstant_1410572A0(vm, "GRX_ITEMFLAVORMODE_CONSUMABLE", 3);
    RegisterConstant_1410572A0(vm, "GRX_ITEMFLAVORMODE_CURRENCY", 4);
    RegisterConstant_1410572A0(vm, "GRX_ITEMFLAVORMODE_COUNT", 5);
    RegisterConstant_1410572A0(vm, "GRX_CURRENCY_PREMIUM", 0);
    RegisterConstant_1410572A0(vm, "GRX_CURRENCY_CREDITS", 1);
    RegisterConstant_1410572A0(vm, "GRX_CURRENCY_CRAFTING", 2);
    RegisterConstant_1410572A0(vm, "GRX_CURRENCY_SEASON02_EVENT01", 3);
    RegisterConstant_1410572A0(vm, "GRX_CURRENCY_COUNT", 4);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_CRAFT_ITEM", 1);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_PURCHASE_CHARACTER", 2);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_PURCHASE_PACK", 3);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_PURCHASE_STORE_OFFER", 4);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_CURRENCY", 5);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_ITEM", 6);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_ACCOUNT_SEQUENCE_REWARD", 7);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_BATTLEPASS_SEQUENCE_REWARD", 8);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_EA_ACCESS_SEQUENCE_REWARD", 9);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_EA_PREMIER", 10);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_PS_PLUS_SEQUENCE_REWARD", 11);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_TWITCH_SEQUENCE_REWARD", 12);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_UNKNOWN_SEQUENCE_REWARD", 13);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_BUNDLE_FOUNDER_SEQUENCE_REWARD", 14);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_GIVE_BUNDLE_STARTER_SEQUENCE_REWARD", 15);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_AUTOOPEN_PACK", 16);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_OPEN_PACK", 17);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_REFRESH_USER_INFO", 18);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYGOAL_TRANSFER_ENTITLEMENTS", 19);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYOWNER_CLIENT", 1);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYOWNER_SERVER", 2);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYSTATE_NONE", 0);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYSTATE_ACTIVE", 1);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYSTATE_NOERROR", 2);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYSTATE_ERROR", 3);
    RegisterConstant_1410572A0(vm, "GRX_HTTPQUERYSTATE_INTERRUPTED", 4);
    RegisterConstant_1410572A0(vm, "GRX_INVENTORYERROR_NONE", 0);
    RegisterConstant_1410572A0(vm, "GRX_INVENTORYERROR_UNKNOWNITEM", 1);
    RegisterConstant_1410572A0(vm, "GRX_INVENTORYERROR_BACKEND", 2);
    RegisterConstant_1410572A0(vm, "GRX_INVENTORYSTATE_UNINITIALIZED", 0);
    RegisterConstant_1410572A0(vm, "GRX_INVENTORYSTATE_INITIALIZING", 1);
    RegisterConstant_1410572A0(vm, "GRX_INVENTORYSTATE_DIRTY", 2);
    RegisterConstant_1410572A0(vm, "GRX_INVENTORYSTATE_CLEAN", 3);
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "int";
        entry.params = "string itemAlias, int GRX_ITEMFLAVORMODE_";
        entry.name = "GRX_RegisterItem";
        entry.native = "SHARED_SCRIPT( Script_MTX_RegisterItem )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Function_164_1408F4260;
        Register_141056040(vm, &entry, true);
    }
    Register_140BB9ED0(vm);
}
