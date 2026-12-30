// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of shared server/client gameplay script functions.
#include "tier0/platform.h"
#include "vscript/script_registration.h"

namespace SharedVScript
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
        entry.m_pszDescription = "Generate a random floating point number in [0, A)";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".n";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "float";
        entry.m_pszScriptName = "RandomFloat";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_RandomFloat )";
        entry.m_nReturnType = 1;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_0_140C80BA0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Generate a random floating point number in [A, B)";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".nn";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "float, float";
        entry.m_pszScriptName = "RandomFloatRange";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_RandomFloatRange )";
        entry.m_nReturnType = 1;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_1_140C80C70);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Generate a random integer in [0, A)";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".n";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "int";
        entry.m_pszScriptName = "RandomInt";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_RandomInt )";
        entry.m_nReturnType = 5;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_2_140C80D70);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Generate a random integer in [A, B)";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".nn";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "int, int";
        entry.m_pszScriptName = "RandomIntRange";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_RandomIntRange )";
        entry.m_nReturnType = 5;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_3_140C80E20);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Generate a random integer in [A, B]";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".nn";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "int, int";
        entry.m_pszScriptName = "RandomIntRangeInclusive";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_RandomIntRangeInclusive )";
        entry.m_nReturnType = 5;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_4_140C80F00);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if this is server script";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsServer";
        entry.m_pszFunction = "IsServer";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_5_140C83DB0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if this is client script";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsClient";
        entry.m_pszFunction = "IsClient";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_6_1407AD660);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if this is UI script";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsUI";
        entry.m_pszFunction = "IsUI";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_7_1407AD660);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if the game was launched with \"-tools\".";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsToolsMode";
        entry.m_pszFunction = "IsToolsMode";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_8_140C83D60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if the game was launched with \"-fnf\".";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsFNF";
        entry.m_pszFunction = "IsFNF";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_9_140C83D10);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if the game was launched with \"-qa\".";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsQA";
        entry.m_pszFunction = "IsQA";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_10_140C83CC0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if the game was launched with the specified parameter.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Dev_CommandLineHasParm";
        entry.m_pszFunction = "Dev_CommandLineHasParm";
        entry.m_nFlags = 1;
        Bind_140317360(&entry, Function_1408D4FC0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_11_1408F7AF0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns the string following the parameter if it exists.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Dev_CommandLineParmValue";
        entry.m_pszFunction = "Dev_CommandLineParmValue";
        entry.m_nFlags = 1;
        Bind_140699E40(&entry, Function_1408D4FF0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_12_1408F7A70);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Removes parameter from the command line. Useful if you want a command line parameter to only be effective once.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Dev_CommandLineRemoveParm";
        entry.m_pszFunction = "Dev_CommandLineRemoveParm";
        entry.m_nFlags = 1;
        Bind_140698E30(&entry, Function_1408D5020);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_13_1408F7A00);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Adds parameter to the command line. Useful to change code/scrip the command line. Pass in the key and value.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Dev_CommandLineAddParm";
        entry.m_pszFunction = "Dev_CommandLineAddParm";
        entry.m_nFlags = 1;
        Bind_14069C2C0(&entry, Function_1408D5040);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_14_1408F7980);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "empty function: takes int, bool, float, returns 1";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "NativeFuncTest";
        entry.m_pszFunction = "NativeFuncTest";
        entry.m_nFlags = 0;
        Bind_1408F19A0(&entry, Function_14021DED0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_15_1408F78F0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the level of 'developer'";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetDeveloperLevel";
        entry.m_pszFunction = "GetDeveloperLevel";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_16_1408F7850);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the integer value of the 'bug_reproNum' convar";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetBugReproNum";
        entry.m_pszFunction = "GetBugReproNum";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_17_1408F77B0);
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
        entry.m_pszArgTypes = "string flagName";
        entry.m_pszScriptName = "WhenBuildFlag";
        entry.m_pszFunction = "WhenBuildFlag";
        entry.m_nFlags = 0;
        Bind_140317360(&entry, Function_1401F9930);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_18_1407AD660);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Wraps given angle to [-180, 180] range";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "AngleNormalize";
        entry.m_pszFunction = "Script_AngleNormalize";
        entry.m_nFlags = 0;
        Bind_14069B800(&entry, Function_14042FFB0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_19_1408F76D0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given an absolute angle and absolute direction vector, returns a local direction vector; one that is relative to the absolute angle's axes";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CalcRelativeVector";
        entry.m_pszFunction = "Script_CalcRelativeVector";
        entry.m_nFlags = 0;
        Bind_140699A50(&entry, Function_1408B1C50);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_20_1408F7610);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given an angle and vector, returns the angular difference needed to face from the given angle to the given vector";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CalcRelativeAngles";
        entry.m_pszFunction = "Script_CalcRelativeAngles";
        entry.m_nFlags = 0;
        Bind_140699A50(&entry, Function_1408B1DD0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_21_1408F7540);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given an absolute origin, return the origin relative to the given entity";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CalcOriginRelativeToEntity";
        entry.m_pszFunction = "Script_CalcOriginRelativeToEntity";
        entry.m_nFlags = 0;
        Bind_1408F1A70(&entry, Function_140C45C50);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_22_140C83BE0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given some absolute angles, return the angles relative to the given entity";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CalcAnglesRelativeToEntity";
        entry.m_pszFunction = "Script_CalcAnglesRelativeToEntity";
        entry.m_nFlags = 0;
        Bind_1408F1A70(&entry, Function_140C45D70);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_23_140C83B00);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given an absolute origin, return the origin relative to the given absolute origin and angles";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CalcOriginRelativeToAbsOriginAngles";
        entry.m_pszFunction = "Script_CalcOriginRelativeToAbsOriginAngles";
        entry.m_nFlags = 0;
        Bind_1408F1B10(&entry, Function_1408B2110);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_24_1408F72B0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given some absolute angles, return the angles relative to the given absolute origin and angles";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CalcAnglesRelativeToAbsOriginAngles";
        entry.m_pszFunction = "Script_CalcAnglesRelativeToAbsOriginAngles";
        entry.m_nFlags = 0;
        Bind_1408F1B10(&entry, Function_1408B2230);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_25_1408F71E0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given some angles, an axis of rotation vector, and degree angle offset: Returns the angles rotated about the axis by the offset";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "RotateAnglesAboutAxis";
        entry.m_pszFunction = "Script_RotateAnglesAboutAxis";
        entry.m_nFlags = 0;
        Bind_1408F1BE0(&entry, Function_1408B23E0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_26_1408F7100);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a vector, an axis of rotation vector, and degree angle offset: Returns the vector rotated about the axis by the offset";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "VectorRotateAxis";
        entry.m_pszFunction = "Script_VectorRotateAxis";
        entry.m_nFlags = 0;
        Bind_1408F1BE0(&entry, Function_1408B25E0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_27_1408F7020);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given an angle and vector, returns the angular difference needed to face from the given angle to the given vector";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "BoxIntersectsBox";
        entry.m_pszFunction = "Script_IsBoxIntersectingBox";
        entry.m_nFlags = 0;
        Bind_1408F1CB0(&entry, Function_1408D53C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_28_1408F6F90);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "For debugging";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "TriggerBreakpoint";
        entry.m_pszFunction = "Script_TriggerBreakpoint";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_29_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Prints to the game's spam logfile (usually stored in DevNet).";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".s";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "( string )";
        entry.m_pszScriptName = "SpamLog";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptPrintToSpamLog )";
        entry.m_nReturnType = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_30_1407AEC60);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Initialize profile entry with name.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PerfInitLabel";
        entry.m_pszFunction = "Script_PerfInitLabel";
        entry.m_nFlags = 0;
        Bind_140698FB0(&entry, Function_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_31_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Start timer for profile entry.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PerfStart";
        entry.m_pszFunction = "Script_PerfStart";
        entry.m_nFlags = 0;
        Bind_140698290(&entry, Function_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_32_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "End the timer for profile entry.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PerfEnd";
        entry.m_pszFunction = "Script_PerfEnd";
        entry.m_nFlags = 0;
        Bind_140698290(&entry, Function_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_33_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Clear all data";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PerfClearAll";
        entry.m_pszFunction = "Script_PerfClearAll";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_34_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Reset just the timing data, keep labels.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PerfReset";
        entry.m_pszFunction = "Script_PerfReset_ScriptCmd";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_35_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Print profile data.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PerfDump";
        entry.m_pszFunction = "Script_PerfDump_ScriptCmd";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_36_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Start rpof timer for index.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "RProfStart";
        entry.m_pszFunction = "Script_RProfStart";
        entry.m_nFlags = 0;
        Bind_140698FB0(&entry, Function_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_37_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "End rpof timer for index.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "RProfEnd";
        entry.m_pszFunction = "Script_RProfEnd";
        entry.m_nFlags = 0;
        Bind_140698290(&entry, Function_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_38_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Start a timer.  Use TimerEnd to get the elapsed time.  Only one Timer can be active at a time.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "TimerStart";
        entry.m_pszFunction = "Script_TimerStart";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_39_140C83A90);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "End the timer started with TimerStart.  Return milliseconds since TimerStart was called.  Only one Timer can be active at a time.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "TimerEnd";
        entry.m_pszFunction = "Script_TimerEnd";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_40_140C839F0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns first parameter clamped between first and second parameter.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "clamp";
        entry.m_pszFunction = "Script_Clamp";
        entry.m_nFlags = 0;
        Bind_1408F1DB0(&entry, Function_1408CC1A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_41_1408F6D80);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Interpolate with cubic hermite during ease-in and ease-out times";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".nnnn";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "startTime, moveTime, easeIn, easeOut";
        entry.m_pszScriptName = "Interpolate";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_Interpolate )";
        entry.m_nReturnType = 1;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_42_140C80FE0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Linearly interpolate between two vectors";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".vvn";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "vector";
        entry.m_pszArgTypes = "vecFrom, vecTo, percent";
        entry.m_pszScriptName = "LerpVector";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_LerpVector )";
        entry.m_nReturnType = 3;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_43_1408F1EC0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Spherically linear interpolate between two vectors";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".vvn";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "vector";
        entry.m_pszArgTypes = "vecFrom, vecTo, percent";
        entry.m_pszScriptName = "SlerpVector";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_SlerpVector )";
        entry.m_nReturnType = 3;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_44_1408F1FF0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a random 2d point in a circle, as a 3d point, with optional 3d base";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".n.";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "vector";
        entry.m_pszArgTypes = "radius, base3D_or_null";
        entry.m_pszScriptName = "GetRandom3DPointIn2DCircle";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetRandom3DPointIn2DCircle )";
        entry.m_nReturnType = 3;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_45_140C81020);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Map a value V from C to D. Linear interpolate between A and B mapped to C and D";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Graph";
        entry.m_pszFunction = "Script_Graph";
        entry.m_nFlags = 0;
        Bind_1408F2260(&entry, Function_1408CC580);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_46_1408F6C60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Map a value V from C to D. If V <= A, result = C. If V >= B, result = D. Otherwise linearly interpolate between A and B mapped to C and D";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GraphCapped";
        entry.m_pszFunction = "Script_GraphCapped";
        entry.m_nFlags = 0;
        Bind_1408F2260(&entry, Function_1408CC590);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_47_1408F6B10);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Map a value V from Vector C to Vector D. If V <= A, result = C. If V >= B, result = D. Otherwise linearly interpolate between A and B mapped to C and D";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GraphCappedVector";
        entry.m_pszFunction = "Script_GraphCappedVector";
        entry.m_nFlags = 0;
        Bind_1408F2380(&entry, Function_1408CC5F0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_48_1408F6A00);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Remap [0,1] to a cosine curved [0,1]";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Smooth01";
        entry.m_pszFunction = "Script_Smooth01";
        entry.m_nFlags = 0;
        Bind_14069B800(&entry, Function_1408CC620);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_49_1408F6860);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Interpolate between values, preserving velocity (so it is smooth)";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SmoothCD";
        entry.m_pszFunction = "Script_SmoothCD";
        entry.m_nFlags = 0;
        Bind_1408F24A0(&entry, Function_140C5BF90);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_50_140C838B0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Interpolate between values, preserving velocity (so it is smooth)";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SmoothCDVector";
        entry.m_pszFunction = "Script_SmoothCDVector";
        entry.m_nFlags = 0;
        Bind_1408F25C0(&entry, Function_140C5C300);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_51_140C837B0);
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
        entry.m_pszScriptName = "ApproachAngle";
        entry.m_pszFunction = "Script_ApproachAngle";
        entry.m_nFlags = 0;
        Bind_1408F1DB0(&entry, Function_1408CCEB0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_52_1408F6500);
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
        entry.m_pszScriptName = "ExponentialDeltaAngle";
        entry.m_pszFunction = "Script_ExponentialDeltaAngle";
        entry.m_nFlags = 0;
        Bind_1408F26E0(&entry, Function_1408CCF00);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_53_1408F6400);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Call before reloading scripts";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ReloadingScriptsBegin";
        entry.m_pszFunction = "Script_ReloadingScriptsBegin";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_54_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Call after reloading scripts";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ReloadingScriptsEnd";
        entry.m_pszFunction = "Script_ReloadingScriptsEnd";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_55_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset name, returns an object that represents the (unmodded) block of data for calls into GetSettingsBlockInt/Float/etc.";
        entry.m_pszReturnType = "var";
        entry.m_pszArgTypes = "asset settingsAssetName";
        entry.m_pszScriptName = "GetSettingsBlockForAsset";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockForAsset )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_56_1408F27E0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "var settingsBlock, string fieldName";
        entry.m_pszScriptName = "GetSettingsBlockBool";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockBool )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_57_140C81160);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "var settingsBlock, string fieldName";
        entry.m_pszScriptName = "GetSettingsBlockInt";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockInt )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_58_140C81250);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "var settingsBlock, string fieldName";
        entry.m_pszScriptName = "GetSettingsBlockFloat";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockFloat )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_59_140C81390);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.m_pszReturnType = "vector";
        entry.m_pszArgTypes = "var settingsBlock, string fieldName";
        entry.m_pszScriptName = "GetSettingsBlockVector";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockVector )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_60_140C814D0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.m_pszReturnType = "string";
        entry.m_pszArgTypes = "var settingsBlock, string fieldName";
        entry.m_pszScriptName = "GetSettingsBlockString";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockString )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_61_140C81600);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.m_pszReturnType = "asset";
        entry.m_pszArgTypes = "var settingsBlock, string fieldName";
        entry.m_pszScriptName = "GetSettingsBlockAsset";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockAsset )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_62_140C81710);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        entry.m_pszReturnType = "asset";
        entry.m_pszArgTypes = "var settingsBlock, string fieldName";
        entry.m_pszScriptName = "GetSettingsBlockStringAsAsset";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockStringAsAsset )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_63_140C81830);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its array in that setting block, and returns an object representing the array. Throws a script error if the field does not exist.";
        entry.m_pszReturnType = "var";
        entry.m_pszArgTypes = "var settingsBlock, string fieldName";
        entry.m_pszScriptName = "GetSettingsBlockArray";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockArray )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_64_1408F30D0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings array (from GetSettingsBlockArray), returns the number of elements in the array.";
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "var settingsArray";
        entry.m_pszScriptName = "GetSettingsArraySize";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsArraySize )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_65_1408F3240);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings array (from GetSettingsBlockArray), returns the requested element of the array as a settings block.";
        entry.m_pszReturnType = "var";
        entry.m_pszArgTypes = "var settingsArray, int index";
        entry.m_pszScriptName = "GetSettingsArrayElem";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsArrayElem )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_66_1408F32A0);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset name, returns the 31-bit \"unique ID\" that was generated for it in Bakery.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "asset settingsAssetName";
        entry.m_pszScriptName = "GetUniqueIdForSettingsAsset";
        entry.m_pszFunction = "Script_GetUniqueIdForSettingsAsset";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Function_1408B37E0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_67_1408F6360);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a 31-bit unique ID for a settings asset, returns the settings asset name.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "asset";
        entry.m_pszArgTypes = "int uniqueId";
        entry.m_pszScriptName = "GetSettingsAssetForUniqueId";
        entry.m_pszFunction = "Script_GetSettingsAssetForUniqueId";
        entry.m_nFlags = 0;
        Bind_1408F3420(&entry, Function_140C479F0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_68_140C83740);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetGlobalSettingsBool";
        entry.m_pszFunction = "Script_GetGlobalSettingsBool";
        entry.m_nFlags = 0;
        Bind_1408F3490(&entry, Function_140C47590);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_69_140C836E0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetGlobalSettingsInt";
        entry.m_pszFunction = "Script_GetGlobalSettingsInt";
        entry.m_nFlags = 0;
        Bind_1408F3530(&entry, Function_140C475A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_70_140C83630);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetGlobalSettingsFloat";
        entry.m_pszFunction = "Script_GetGlobalSettingsFloat";
        entry.m_nFlags = 0;
        Bind_1408F35D0(&entry, Function_140C475B0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_71_140C83580);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetGlobalSettingsVector";
        entry.m_pszFunction = "Script_GetGlobalSettingsVector";
        entry.m_nFlags = 0;
        Bind_1408F3670(&entry, Function_140C47710);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_72_140C834A0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetGlobalSettingsString";
        entry.m_pszFunction = "Script_GetGlobalSettingsString";
        entry.m_nFlags = 0;
        Bind_1408F3710(&entry, Function_140C475C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_73_140C83310);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetGlobalSettingsAsset";
        entry.m_pszFunction = "Script_GetGlobalSettingsAsset";
        entry.m_nFlags = 0;
        Bind_1408F37B0(&entry, Function_140C47740);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_74_140C832A0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetGlobalSettingsStringAsAsset";
        entry.m_pszFunction = "Script_GetGlobalSettingsStringAsAsset";
        entry.m_nFlags = 0;
        Bind_1408F37B0(&entry, Function_140C478A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_75_140C83230);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Slow dev ONLY. Given a player setting name and key, resolves a string key to its value in that setting info file";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Dev_GetAISettingByKeyField_Global";
        entry.m_pszFunction = "Script_GetAISettingByKeyField_Global";
        entry.m_nFlags = 2;
        Bind_1408F3850(&entry, Function_140C47B00);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_76_140C83170);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Slow dev ONLY. Given a player setting name and key, resolves a string key to its asset value in that setting info file";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Dev_GetAISettingAssetByKeyField_Global";
        entry.m_pszFunction = "Script_GetAISettingAssetByKeyField_Global";
        entry.m_nFlags = 2;
        Bind_1408F38F0(&entry, Function_140C47BC0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_77_140C83100);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a weapon name and key, resolves a string key to its value in that weapons info file. Assumes no mods set.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetWeaponInfoFileKeyField_Global";
        entry.m_pszFunction = "GetWeaponInfoFileKeyField_Global";
        entry.m_nFlags = 0;
        Bind_1408F3850(&entry, Function_140C48200);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_78_140C83030);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a weapon name, a list of weapon mods to apply, and key, returns the value of that field in that weapons info file.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "var";
        entry.m_pszArgTypes = "string weaponName, array< string > modArray, string key";
        entry.m_pszScriptName = "GetWeaponInfoFileKeyField_WithMods_Global";
        entry.m_pszFunction = "GetWeaponInfoFileKeyField_WithMods_Global";
        entry.m_nFlags = 0;
        Bind_1408F3990(&entry, Function_140C47E90);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_79_140C82F50);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a weapon name, returns a list of the mods available on that weapon";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "array< string >";
        entry.m_pszArgTypes = "string weaponName";
        entry.m_pszScriptName = "GetWeaponMods_Global";
        entry.m_pszFunction = "GetWeaponMods_Global";
        entry.m_nFlags = 0;
        Bind_1408F3A60(&entry, Function_140C48310);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_80_140C82E90);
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
        entry.m_pszArgTypes = "entity ent, string weaponName, array< string > modArray";
        entry.m_pszScriptName = "SetBodyGroupsForWeaponConfig";
        entry.m_pszFunction = "Script_SetBodyGroupsForWeaponConfig";
        entry.m_nFlags = 0;
        Bind_1408F3AD0(&entry, Function_140C47CD0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_81_140C82E00);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a weapon name and key, resolves a string key to its value in that weapons info file. Assumes no mods set.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "asset";
        entry.m_pszArgTypes = "string weaponname, string key";
        entry.m_pszScriptName = "GetWeaponInfoFileKeyFieldAsset_Global";
        entry.m_pszFunction = "GetWeaponInfoFileKeyFieldAsset_Global";
        entry.m_nFlags = 0;
        Bind_1408F38F0(&entry, Function_140C48220);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_82_140C82D30);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a weapon name, a list of weapon mods to apply, and key, returns the value of that field in that weapons info file.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "asset";
        entry.m_pszArgTypes = "string weaponName, array< string > modArray, string key";
        entry.m_pszScriptName = "GetWeaponInfoFileKeyFieldAsset_WithMods_Global";
        entry.m_pszFunction = "GetWeaponInfoFileKeyFieldAsset_WithMods_Global";
        entry.m_nFlags = 0;
        Bind_1408F3BA0(&entry, Function_140C482A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_83_140C82C50);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given ( entity, hitboxIndex ) - returns the hitgroup for the hitbox on that entity";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetHitgroupForHitboxOnEntity";
        entry.m_pszFunction = "GetHitgroupForHitboxOnEntity";
        entry.m_nFlags = 0;
        Bind_1408F3C70(&entry, Function_140C483F0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_84_140C82B90);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Check out file from P4";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DevP4Checkout";
        entry.m_pszFunction = "ScriptDevP4Checkout";
        entry.m_nFlags = 1;
        Bind_140698E30(&entry, Function_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_85_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Add or edit a file to P4";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DevP4Add";
        entry.m_pszFunction = "ScriptDevP4Add";
        entry.m_nFlags = 1;
        Bind_140698E30(&entry, Function_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_86_1407AEC60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Append string to a temp buffer. Dev only.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DevTextBufferWrite";
        entry.m_pszFunction = "ScriptDevTextBufferWrite";
        entry.m_nFlags = 1;
        Bind_140698E30(&entry, Function_140C67670);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_87_140C82B40);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Append string to a temp buffer. Dev only.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DevTextBufferClear";
        entry.m_pszFunction = "ScriptDevTextBufferClear";
        entry.m_nFlags = 1;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_88_140C82A70);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Dump temp buffer out to specified path/filename.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DevTextBufferDumpToFile";
        entry.m_pszFunction = "ScriptDevTextBufferDumpToFile";
        entry.m_nFlags = 1;
        Bind_140317360(&entry, Function_140C67680);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_89_140C82A10);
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
        entry.m_pszScriptName = "GetPersistentDataDefScriptVersion";
        entry.m_pszFunction = "ScriptGetPersistentDataDefScriptVersion";
        entry.m_nFlags = 1;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_90_140C82940);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a count of how many distinct values the given enum has.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PersistenceGetEnumCount";
        entry.m_pszFunction = "ScriptPersistenceGetEnumCount";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Function_140C67770);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_91_140C828A0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a count of how many distinct values the given enum has.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PersistenceGetEnumIndexForItemName";
        entry.m_pszFunction = "ScriptPersistenceGetEnumIndexForItemName";
        entry.m_nFlags = 0;
        Bind_1408F3D10(&entry, Function_140C67820);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_92_140C827F0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a count of how many distinct values the given enum has.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PersistenceGetEnumItemNameForIndex";
        entry.m_pszFunction = "ScriptPersistenceGetEnumItemNameForIndex";
        entry.m_nFlags = 0;
        Bind_140843220(&entry, Function_140C678F0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_93_140C82780);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if the given enum value contains the given value.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PersistenceEnumValueIsValid";
        entry.m_pszFunction = "ScriptPersistenceEnumValueIsValid";
        entry.m_nFlags = 0;
        Bind_14069BDA0(&entry, Function_140C679C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_94_140C82720);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a count of how many elements the given item has.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PersistenceGetArrayCount";
        entry.m_pszFunction = "ScriptPersistenceGetArrayCount";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Function_140C67A90);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_95_140C82680);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sets the XP required for a player to get to a certain level";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetXPForLevel";
        entry.m_pszFunction = "Script_SetXPForLevel";
        entry.m_nFlags = 0;
        Bind_140698F10(&entry, Function_140C617E0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_96_1408F5110);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets level for a player with a given amount of XP";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetLevelForXP";
        entry.m_pszFunction = "Script_GetLevelForXP";
        entry.m_nFlags = 0;
        Bind_140698D50(&entry, Function_140C617D0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_97_1408F5060);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the value of a convar as a string";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetConVarString";
        entry.m_pszFunction = "Script_GetConVarString";
        entry.m_nFlags = 0;
        Bind_140699E40(&entry, Function_1408D4630);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_98_1408F5000);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the value of a convar as an integer";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetConVarInt";
        entry.m_pszFunction = "Script_GetConVarInt";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Function_1408D46D0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_99_1408F4F60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the value of a convar as a float";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetConVarFloat";
        entry.m_pszFunction = "Script_GetConVarFloat";
        entry.m_nFlags = 0;
        Bind_140699440(&entry, Function_1408D4770);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_100_1408F4EC0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the value of a convar as a boolean";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetConVarBool";
        entry.m_pszFunction = "Script_GetConVarBool";
        entry.m_nFlags = 0;
        Bind_140317360(&entry, Function_1408D4810);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_101_1408F4E60);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sets the value of a convar with a string";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetConVarString";
        entry.m_pszFunction = "Script_SetConVarString";
        entry.m_nFlags = 0;
        Bind_14069C2C0(&entry, Function_140C67B40);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_102_140C82620);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sets the value of a convar with an integer";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetConVarInt";
        entry.m_pszFunction = "Script_SetConVarInt";
        entry.m_nFlags = 0;
        Bind_1407A6960(&entry, Function_140C67C40);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_103_140C825C0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sets the value of a convar with a float";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetConVarFloat";
        entry.m_pszFunction = "Script_SetConVarFloat";
        entry.m_nFlags = 0;
        Bind_140698C40(&entry, Function_140C67D40);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_104_140C82550);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sets the value of a convar with a boolean";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetConVarBool";
        entry.m_pszFunction = "Script_SetConVarBool";
        entry.m_nFlags = 0;
        Bind_1408F3DB0(&entry, Function_140C67E40);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_105_140C82500);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sets the value of a convar to its internal default value";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetConVarToDefault";
        entry.m_pszFunction = "Script_SetConVarToDefault";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Function_140C67F40);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_106_140C824B0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns if an entity is a magnetic target";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsMagneticTarget";
        entry.m_pszFunction = "Script_IsMagneticTarget";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Function_140C68030);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_107_140C82440);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Is entity a turret";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsTurret";
        entry.m_pszFunction = "Script_IsTurret";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Function_140C680D0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_108_140C82380);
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
        entry.m_pszScriptName = "EverythingUnlockedConVarEnabled";
        entry.m_pszFunction = "Script_EverythingUnlockedConVarEnabled";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_109_140C82330);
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
        entry.m_pszScriptName = "GetUnixTimestamp";
        entry.m_pszFunction = "Script_GetUnixTimestamp";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_110_140C822A0);
        Register_141056040(vm, &entry, false);
    }
    Register_140B75920(vm);
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the color ID for the specified colorName.";
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "string colorName";
        entry.m_pszScriptName = "ColorPalette_GetIDFromString";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_ColorPalette_GetIDFromString )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_112_1408F3E50);
        Register_141056040(vm, &entry, true);
    }
    Register_1408D5070(vm);
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "int versionMajor, int versionMinor, table keyValuePairs";
        entry.m_pszScriptName = "CreatePINTelemetryHeader";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_CreatePINTelemetryHeader )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_114_140C81940);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string eventName, table headerKeyValuePairs, table bodyKeyValuePairs";
        entry.m_pszScriptName = "AddPINTelemetryEvent";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_AddPINTelemetryEvent )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_115_140C81980);
        Register_141056040(vm, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the platform name the way PIN likes it";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetPINPlatformName";
        entry.m_pszFunction = "Script_GetPINPlatformName";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 34;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_116_140C82240);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the title ID for PIN";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetPINTitleId";
        entry.m_pszFunction = "Script_GetPINTitleId";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 34;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_117_140C821E0);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Set the legendary view model and world model for the weapon. These values override the default values for the weapon. Set the values to \"\" to use default world or view model again.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string weaponName, int legendaryIndex, asset viewModelName, asset worldModelName";
        entry.m_pszScriptName = "SetWeaponLegendaryModel";
        entry.m_pszFunction = "Script_SetWeaponLegendaryModel";
        entry.m_nFlags = 0;
        Bind_1408F4120(&entry, Function_140C68BB0);
        entry.m_pAdapter = reinterpret_cast<void*>(Function_118_140C82170);
        Register_141056040(vm, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Setup an optic appearance override for this weapon type.";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string weaponName, string oaName, int overrideIndex, OpticAppearanceOverride oao";
        entry.m_pszScriptName = "SetupOpticAppearanceOverride";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_SetupOpticAppearanceOverride )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_119_140C819C0);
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
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "string itemAlias, int GRX_ITEMFLAVORMODE_";
        entry.m_pszScriptName = "GRX_RegisterItem";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_MTX_RegisterItem )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Function_164_1408F4260);
        Register_141056040(vm, &entry, true);
    }
    Register_140BB9ED0(vm);
}
