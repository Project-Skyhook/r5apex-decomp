// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"


namespace
{
struct CommandLine
{
    void** methods;
};
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_Ready_167208B0D;
extern "C" bool NativeQuery_1408ECD80(const char*, const char*);
extern "C" int NativeQuery_1408ECF40(const char*, const char*);
extern "C" float NativeQuery_1408ED100(const char*, const char*, float);
extern "C" float Graph_RemapVal_140C5BD80(float, float, float, float, float);
}

// @decomp va=0x1408b3380 symbol=Client_Script_GetGlobalSettingsBool status=cleaned name=Client_Script_GetGlobalSettingsBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_Script_GetGlobalSettingsBool(const char* settings, const char* field)
{
    return NativeQuery_1408ECD80(settings, field);
}

// @decomp va=0x1408b3390 symbol=Client_Script_GetGlobalSettingsInt status=cleaned name=Client_Script_GetGlobalSettingsInt subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_Script_GetGlobalSettingsInt(const char* settings, const char* field)
{
    return NativeQuery_1408ECF40(settings, field);
}

// @decomp va=0x1408b33a0 symbol=Client_Script_GetGlobalSettingsFloat status=cleaned name=Client_Script_GetGlobalSettingsFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float Client_Script_GetGlobalSettingsFloat(const char* settings, const char* field)
{
    return NativeQuery_1408ED100(settings, field, 0.0f);
}

// @decomp va=0x1408cc580 symbol=Client_Script_Graph status=cleaned name=Client_Script_Graph subsys=client_entities
extern "C" DECOMP_NOINLINE float Client_Script_Graph(float value, float a, float b, float c, float d)
{
    return Graph_RemapVal_140C5BD80(value, a, b, c, d);
}

// @decomp va=0x1408d4ff0 symbol=Client_Dev_CommandLineParmValue status=cleaned name=Client_Dev_CommandLineParmValue subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Client_Dev_CommandLineParmValue(const char* param)
{
    CommandLine* commandLine = g_Ready_167208B0D == 0 ? nullptr : &g_CommandLine_141F07600;
    using Fn = const char* (*)(CommandLine*, const char*, const char*);
    return reinterpret_cast<Fn>(commandLine->methods[0x48 / sizeof(void*)])(commandLine, param, "");
}

// @decomp va=0x1408d5020 symbol=Client_Dev_CommandLineRemoveParm status=cleaned name=Client_Dev_CommandLineRemoveParm subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Dev_CommandLineRemoveParm(const char* param)
{
    CommandLine* commandLine = g_Ready_167208B0D == 0 ? nullptr : &g_CommandLine_141F07600;
    using Fn = void (*)(CommandLine*, const char*);
    return reinterpret_cast<Fn>(commandLine->methods[0x28 / sizeof(void*)])(commandLine, param);
}

// @decomp va=0x1408d5040 symbol=Client_Dev_CommandLineAddParm status=cleaned name=Client_Dev_CommandLineAddParm subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_Dev_CommandLineAddParm(const char* param, const char* value)
{
    CommandLine* commandLine = g_Ready_167208B0D == 0 ? nullptr : &g_CommandLine_141F07600;
    using Fn = void (*)(CommandLine*, const char*, const char*);
    return reinterpret_cast<Fn>(commandLine->methods[0x30 / sizeof(void*)])(commandLine, param, value);
}

namespace SharedScriptRegistration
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

using namespace SharedScriptRegistration;

extern "C"
{
    void ScriptFuncBinding_Ctor(ScriptFuncBinding* b);
    void ScriptFuncBinding_Dtor(void* p);
    void ScriptParamVec_Clear(void* v);
    void ScriptVM_RegisterFunction(void* vm, ScriptFuncBinding* b, bool bFlag);
    void ScriptVM_RegisterConstant(void* vm, const char* name, int val);
    extern void* g_pUIScriptVM_14D4151F0;
    extern s32 g_bFlag_1685A0090;
    void SharedScript_init1_1408BD7C0(void* vm);
    void SharedScript_init2_140B71110(void* vm);
    void SharedScript_cb_1408D5130();
    void SharedScript_extra_1407F1F80(void* vm);
    void SharedScript_extra_1408D5070(void* vm);
    void SharedScript_tail_1408310C0(void* vm);
    void SharedScript_bind_140317360(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1406981B0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140698290(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140698C40(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140698D50(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140698E30(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140698F10(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140698FB0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140699440(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140699A50(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140699C20(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140699E40(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_14069B800(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_14069BDA0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_14069C2C0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1407A6960(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_140843220(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F19A0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F1A70(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F1B10(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F1BE0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F1CB0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F1DB0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F2260(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F2380(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F24A0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F25C0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F26E0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3420(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3490(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3530(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F35D0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3670(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3710(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F37B0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3850(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F38F0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3990(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3A60(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3AD0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3BA0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3C70(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3D10(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F3DB0(ScriptFuncBinding* b, void* fn);
    void SharedScript_bind_1408F4120(ScriptFuncBinding* b, void* fn);
    void SharedScript_fn_1408CC590();
    void SharedScript_fn_1401B3280();
    void SharedScript_fn_1401F9930();
    void SharedScript_fn_14021DED0();
    void SharedScript_fn_14042FFB0();
    void SharedScript_fn_1408B1C50();
    void SharedScript_fn_1408B1DD0();
    void SharedScript_fn_1408B1E20();
    void SharedScript_fn_1408B1F30();
    void SharedScript_fn_1408B2110();
    void SharedScript_fn_1408B2230();
    void SharedScript_fn_1408B23E0();
    void SharedScript_fn_1408B25E0();
    void SharedScript_fn_1408B2800();
    void SharedScript_fn_1408B33B0();
    void SharedScript_fn_1408B3500();
    void SharedScript_fn_1408B3530();
    void SharedScript_fn_1408B3690();
    void SharedScript_fn_1408B37E0();
    void SharedScript_fn_1408B3880();
    void SharedScript_fn_1408B3990();
    void SharedScript_fn_1408B3A50();
    void SharedScript_fn_1408B3B60();
    void SharedScript_fn_1408B3D10();
    void SharedScript_fn_1408B40B0();
    void SharedScript_fn_1408B40D0();
    void SharedScript_fn_1408B4150();
    void SharedScript_fn_1408B41C0();
    void SharedScript_fn_1408B42D0();
    void SharedScript_fn_1408CC1A0();
    void SharedScript_fn_1408CC5F0();
    void SharedScript_fn_1408CC620();
    void SharedScript_fn_1408CC720();
    void SharedScript_fn_1408CCA90();
    void SharedScript_fn_1408CCEB0();
    void SharedScript_fn_1408CCF00();
    void SharedScript_fn_1408D4160();
    void SharedScript_fn_1408D4170();
    void SharedScript_fn_1408D4260();
    void SharedScript_fn_1408D4310();
    void SharedScript_fn_1408D43E0();
    void SharedScript_fn_1408D44B0();
    void SharedScript_fn_1408D4580();
    void SharedScript_fn_1408D4630();
    void SharedScript_fn_1408D46D0();
    void SharedScript_fn_1408D4770();
    void SharedScript_fn_1408D4810();
    void SharedScript_fn_1408D48B0();
    void SharedScript_fn_1408D4990();
    void SharedScript_fn_1408D4A60();
    void SharedScript_fn_1408D4B40();
    void SharedScript_fn_1408D4C20();
    void SharedScript_fn_1408D4CF0();
    void SharedScript_fn_1408D4D90();
    void SharedScript_fn_1408D4FC0();
    void SharedScript_fn_1408D53C0();
    void SharedScript_fn_1408D5A40();
    void SharedScript_fn_140C617D0();
    void SharedScript_fn_140C617E0();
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
    void ScriptAdapter_34();
    void ScriptAdapter_35();
    void ScriptAdapter_36();
    void ScriptAdapter_37();
    void ScriptAdapter_38();
    void ScriptAdapter_39();
    void ScriptAdapter_40();
    void ScriptAdapter_41();
    void ScriptAdapter_42();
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
    void ScriptAdapter_96();
    void ScriptAdapter_97();
    void ScriptAdapter_98();
    void ScriptAdapter_99();
    void ScriptAdapter_100();
    void ScriptAdapter_101();
    void ScriptAdapter_102();
    void ScriptAdapter_103();
    void ScriptAdapter_104();
    void ScriptAdapter_105();
    void ScriptAdapter_106();
    void ScriptAdapter_107();
    void ScriptAdapter_108();
    void ScriptAdapter_109();
    void ScriptAdapter_110();
    void ScriptAdapter_111();
    void ScriptAdapter_112();
    void ScriptAdapter_113();
    void ScriptAdapter_114();
    void ScriptAdapter_115();
    void ScriptAdapter_116();
    void ScriptAdapter_117();
    void ScriptAdapter_118();
    void ScriptAdapter_119();
    void ScriptAdapter_120();
    void ScriptAdapter_122();
    void ScriptAdapter_123();
    void ScriptAdapter_125();
    void ScriptAdapter_126();
    void ScriptAdapter_127();
    void ScriptAdapter_128();
    void ScriptAdapter_129();
    void ScriptAdapter_130();
    void ScriptAdapter_175();
    void ScriptAdapter_176();
    void ScriptAdapter_177();
    void ScriptAdapter_178();
    void ScriptAdapter_179();
}

ScriptFuncBinding::ScriptFuncBinding() { ScriptFuncBinding_Ctor(this); }
ScriptFuncBinding::~ScriptFuncBinding() { ScriptFuncBinding_Dtor(this); }
void ParamVec::Clear() { ScriptParamVec_Clear(this); }

// @decomp va=0x1408d6640 symbol=RegisterSharedScriptFuncs_1408D6640 status=cleaned name=Client_RegisterSharedScriptFunctions subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterSharedScriptFuncs_1408D6640(void* vm)
{
    if (vm == g_pUIScriptVM_14D4151F0)
        g_bFlag_1685A0090 = 0;
    SharedScript_init1_1408BD7C0(vm);
    SharedScript_init2_140B71110(vm);
    void* p8 = *(void**)((u8*)vm + 0x08);
    void* p60 = *(void**)((u8*)p8 + 0x60);
    *(void**)((u8*)p60 + 0x43a0) = (void*)&SharedScript_cb_1408D5130;
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Generate a random floating point number in [0, A)";
        b.m_ParamVec.Clear();
        b.m_nParamCount = 0;
        b.m_pszScriptName = "RandomFloat";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_RandomFloat )";
        b.m_pParamTypes = ".n";
        b.m_pAdapter = (void*)&ScriptAdapter_0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "float";
        b.m_nReturnType = 1;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Generate a random floating point number in [A, B)";
        b.m_ParamVec.Clear();
        b.m_nParamCount = 0;
        b.m_pszArgTypes = "float, float";
        b.m_pParamTypes = ".nn";
        b.m_pszScriptName = "RandomFloatRange";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_RandomFloatRange )";
        b.m_pszReturnType = "float";
        b.m_pAdapter = (void*)&ScriptAdapter_1;
        b.m_nReturnType = 1;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Generate a random integer in [0, A)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = ".n";
        b.m_pszScriptName = "RandomInt";
        b.m_nParamCount = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_RandomInt )";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_2;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int";
        b.m_nReturnType = 5;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Generate a random integer in [A, B)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = ".nn";
        b.m_pszScriptName = "RandomIntRange";
        b.m_nParamCount = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_RandomIntRange )";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_3;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int, int";
        b.m_nReturnType = 5;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Generate a random integer in [A, B]";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = ".nn";
        b.m_pszScriptName = "RandomIntRangeInclusive";
        b.m_nParamCount = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_RandomIntRangeInclusive )";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_4;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int, int";
        b.m_nReturnType = 5;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if this is server script";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsServer";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_IsServer";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_5;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if this is client script";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsClient";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_IsClient";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_6;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if this is UI script";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsUI";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_IsUI";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_7;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the game was launched with \"-tools\".";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsToolsMode";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_IsToolsMode";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_8;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the game was launched with \"-fnf\".";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsFNF";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_IsFNF";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_9;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the game was launched with \"-qa\".";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsQA";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_IsQA";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_10;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the game was launched with the specified parameter.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Dev_CommandLineHasParm";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Dev_CommandLineHasParm";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        SharedScript_bind_140317360(&b, (void*)&SharedScript_fn_1408D4FC0);
        b.m_pAdapter = (void*)&ScriptAdapter_11;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns the string following the parameter if it exists.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Dev_CommandLineParmValue";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Dev_CommandLineParmValue";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        SharedScript_bind_140699E40(&b, (void*)&Client_Dev_CommandLineParmValue);
        b.m_pAdapter = (void*)&ScriptAdapter_12;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Removes parameter from the command line. Useful if you want a command line parameter to only be effective once.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Dev_CommandLineRemoveParm";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Dev_CommandLineRemoveParm";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        SharedScript_bind_140698E30(&b, (void*)&Client_Dev_CommandLineRemoveParm);
        b.m_pAdapter = (void*)&ScriptAdapter_13;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Adds parameter to the command line. Useful to change code/scrip the command line. Pass in the key and value.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Dev_CommandLineAddParm";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Dev_CommandLineAddParm";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        SharedScript_bind_14069C2C0(&b, (void*)&Client_Dev_CommandLineAddParm);
        b.m_pAdapter = (void*)&ScriptAdapter_14;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "empty function: takes int, bool, float, returns 1";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "NativeFuncTest";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_NativeFuncTest";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F19A0(&b, (void*)&SharedScript_fn_14021DED0);
        b.m_pAdapter = (void*)&ScriptAdapter_15;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the level of 'developer'";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDeveloperLevel";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_GetDeveloperLevel";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_16;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the integer value of the 'bug_reproNum' convar";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetBugReproNum";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_GetBugReproNum";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_17;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszReturnType = "bool";
        b.m_nParamCount = 0;
        b.m_pszArgTypes = "string flagName";
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "WhenBuildFlag";
        b.m_pszFunction = "Client_WhenBuildFlag";
        b.m_nFlags = 0;
        SharedScript_bind_140317360(&b, (void*)&SharedScript_fn_1401F9930);
        b.m_pAdapter = (void*)&ScriptAdapter_18;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Wraps given angle to [-180, 180] range";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "AngleNormalize";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_AngleNormalize";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_14069B800(&b, (void*)&SharedScript_fn_14042FFB0);
        b.m_pAdapter = (void*)&ScriptAdapter_19;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given an absolute angle and absolute direction vector, returns a local direction vector; one that is relative to the absolute angle's axes";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CalcRelativeVector";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_CalcRelativeVector";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140699A50(&b, (void*)&SharedScript_fn_1408B1C50);
        b.m_pAdapter = (void*)&ScriptAdapter_20;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given an angle and vector, returns the angular difference needed to face from the given angle to the given vector";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CalcRelativeAngles";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_CalcRelativeAngles";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140699A50(&b, (void*)&SharedScript_fn_1408B1DD0);
        b.m_pAdapter = (void*)&ScriptAdapter_21;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given an absolute origin, return the origin relative to the given entity";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CalcOriginRelativeToEntity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_CalcOriginRelativeToEntity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1A70(&b, (void*)&SharedScript_fn_1408B1E20);
        b.m_pAdapter = (void*)&ScriptAdapter_22;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given some absolute angles, return the angles relative to the given entity";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CalcAnglesRelativeToEntity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_CalcAnglesRelativeToEntity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1A70(&b, (void*)&SharedScript_fn_1408B1F30);
        b.m_pAdapter = (void*)&ScriptAdapter_23;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given an absolute origin, return the origin relative to the given absolute origin and angles";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CalcOriginRelativeToAbsOriginAngles";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_CalcOriginRelativeToAbsOriginAngles";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1B10(&b, (void*)&SharedScript_fn_1408B2110);
        b.m_pAdapter = (void*)&ScriptAdapter_24;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given some absolute angles, return the angles relative to the given absolute origin and angles";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "CalcAnglesRelativeToAbsOriginAngles";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_CalcAnglesRelativeToAbsOriginAngles";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1B10(&b, (void*)&SharedScript_fn_1408B2230);
        b.m_pAdapter = (void*)&ScriptAdapter_25;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given some angles, an axis of rotation vector, and degree angle offset: Returns the angles rotated about the axis by the offset";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "RotateAnglesAboutAxis";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_RotateAnglesAboutAxis";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1BE0(&b, (void*)&SharedScript_fn_1408B23E0);
        b.m_pAdapter = (void*)&ScriptAdapter_26;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a vector, an axis of rotation vector, and degree angle offset: Returns the vector rotated about the axis by the offset";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "VectorRotateAxis";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_VectorRotateAxis";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1BE0(&b, (void*)&SharedScript_fn_1408B25E0);
        b.m_pAdapter = (void*)&ScriptAdapter_27;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given an angle and vector, returns the angular difference needed to face from the given angle to the given vector";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "BoxIntersectsBox";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_IsBoxIntersectingBox";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1CB0(&b, (void*)&SharedScript_fn_1408D53C0);
        b.m_pAdapter = (void*)&ScriptAdapter_28;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "For debugging";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "TriggerBreakpoint";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Client_Script_TriggerBreakpoint";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_29;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Prints to the game's spam logfile (usually stored in DevNet).";
        b.m_ParamVec.Clear();
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pParamTypes = ".s";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_pszArgTypes = "( string )";
        b.m_pszScriptName = "SpamLog";
        b.m_pszFunction = "SHARED_SCRIPT( ScriptPrintToSpamLog )";
        b.m_pAdapter = (void*)&ScriptAdapter_30;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Initialize profile entry with name.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PerfInitLabel";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_PerfInitLabel";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698FB0(&b, (void*)&SharedScript_fn_1401B3280);
        b.m_pAdapter = (void*)&ScriptAdapter_31;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Start timer for profile entry.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PerfStart";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_PerfStart";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698290(&b, (void*)&SharedScript_fn_1401B3280);
        b.m_pAdapter = (void*)&ScriptAdapter_32;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "End the timer for profile entry.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PerfEnd";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_PerfEnd";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698290(&b, (void*)&SharedScript_fn_1401B3280);
        b.m_pAdapter = (void*)&ScriptAdapter_33;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Clear all data";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PerfClearAll";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Client_Script_PerfClearAll";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_34;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Reset just the timing data, keep labels.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PerfReset";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Client_Script_PerfReset_ScriptCmd";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_35;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Print profile data.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PerfDump";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Client_Script_PerfDump_ScriptCmd";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_36;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Start rpof timer for index.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "RProfStart";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_RProfStart";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698FB0(&b, (void*)&SharedScript_fn_1401B3280);
        b.m_pAdapter = (void*)&ScriptAdapter_37;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "End rpof timer for index.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "RProfEnd";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_RProfEnd";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698290(&b, (void*)&SharedScript_fn_1401B3280);
        b.m_pAdapter = (void*)&ScriptAdapter_38;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Start a timer.  Use TimerEnd to get the elapsed time.  Only one Timer can be active at a time.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "TimerStart";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Client_Script_TimerStart";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_39;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "End the timer started with TimerStart.  Return milliseconds since TimerStart was called.  Only one Timer can be active at a time.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "TimerEnd";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_TimerEnd";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_40;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns first parameter clamped between first and second parameter.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "clamp";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_Clamp";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1DB0(&b, (void*)&SharedScript_fn_1408CC1A0);
        b.m_pAdapter = (void*)&ScriptAdapter_41;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Interpolate with cubic hermite during ease-in and ease-out times";
        b.m_ParamVec.Clear();
        b.m_nParamCount = 0;
        b.m_pParamTypes = ".nnnn";
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "startTime, moveTime, easeIn, easeOut";
        b.m_pszReturnType = "float";
        b.m_pszScriptName = "Interpolate";
        b.m_nReturnType = 1;
        b.m_pszFunction = "SHARED_SCRIPT( Script_Interpolate )";
        b.m_pAdapter = (void*)&ScriptAdapter_42;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Linearly interpolate between two vectors";
        b.m_ParamVec.Clear();
        b.m_nParamCount = 0;
        b.m_pszScriptName = "LerpVector";
        b.m_pParamTypes = ".vvn";
        b.m_pszFunction = "SHARED_SCRIPT( Script_LerpVector )";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_43;
        b.m_pszReturnType = "vector";
        b.m_pszArgTypes = "vecFrom, vecTo, percent";
        b.m_nReturnType = 3;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Spherically linear interpolate between two vectors";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = ".vvn";
        b.m_pszScriptName = "SlerpVector";
        b.m_nParamCount = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_SlerpVector )";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_44;
        b.m_pszReturnType = "vector";
        b.m_pszArgTypes = "vecFrom, vecTo, percent";
        b.m_nReturnType = 3;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get a random 2d point in a circle, as a 3d point, with optional 3d base";
        b.m_ParamVec.Clear();
        b.m_nParamCount = 0;
        b.m_pParamTypes = ".n.";
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "radius, base3D_or_null";
        b.m_pszReturnType = "vector";
        b.m_pszScriptName = "GetRandom3DPointIn2DCircle";
        b.m_nReturnType = 3;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetRandom3DPointIn2DCircle )";
        b.m_pAdapter = (void*)&ScriptAdapter_45;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Map a value V from C to D. Linear interpolate between A and B mapped to C and D";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Graph";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_Graph";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F2260(&b, (void*)&Client_Script_Graph);
        b.m_pAdapter = (void*)&ScriptAdapter_46;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Map a value V from C to D. If V <= A, result = C. If V >= B, result = D. Otherwise linearly interpolate between A and B mapped to C and D";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GraphCapped";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GraphCapped";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F2260(&b, (void*)&SharedScript_fn_1408CC590);
        b.m_pAdapter = (void*)&ScriptAdapter_47;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Map a value V from Vector C to Vector D. If V <= A, result = C. If V >= B, result = D. Otherwise linearly interpolate between A and B mapped to C and D";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GraphCappedVector";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GraphCappedVector";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F2380(&b, (void*)&SharedScript_fn_1408CC5F0);
        b.m_pAdapter = (void*)&ScriptAdapter_48;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Remap [0,1] to a cosine curved [0,1]";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Smooth01";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_Smooth01";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_14069B800(&b, (void*)&SharedScript_fn_1408CC620);
        b.m_pAdapter = (void*)&ScriptAdapter_49;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Interpolate between values, preserving velocity (so it is smooth)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SmoothCD";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_SmoothCD";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F24A0(&b, (void*)&SharedScript_fn_1408CC720);
        b.m_pAdapter = (void*)&ScriptAdapter_50;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Interpolate between values, preserving velocity (so it is smooth)";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SmoothCDVector";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_SmoothCDVector";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F25C0(&b, (void*)&SharedScript_fn_1408CCA90);
        b.m_pAdapter = (void*)&ScriptAdapter_51;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ApproachAngle";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_ApproachAngle";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F1DB0(&b, (void*)&SharedScript_fn_1408CCEB0);
        b.m_pAdapter = (void*)&ScriptAdapter_52;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ExponentialDeltaAngle";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_ExponentialDeltaAngle";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F26E0(&b, (void*)&SharedScript_fn_1408CCF00);
        b.m_pAdapter = (void*)&ScriptAdapter_53;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Call before reloading scripts";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ReloadingScriptsBegin";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Client_Script_ReloadingScriptsBegin";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_54;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Call after reloading scripts";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ReloadingScriptsEnd";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Client_Script_ReloadingScriptsEnd";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_55;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszDescription = "Given a settings asset name, returns an object that represents the (unmodded) block of data for calls into GetSettingsBlockInt/Float/etc.";
        b.m_nFlags = 0;
        b.m_pszReturnType = "var";
        b.m_pszArgTypes = "asset settingsAssetName";
        b.m_pszScriptName = "GetSettingsBlockForAsset";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockForAsset )";
        b.m_pAdapter = (void*)&ScriptAdapter_56;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszReturnType = "bool";
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockBool";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockBool )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_57;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockInt";
        b.m_pszReturnType = "int";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockInt )";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pAdapter = (void*)&ScriptAdapter_58;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pszScriptName = "GetSettingsBlockFloat";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockFloat )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_59;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockVector";
        b.m_pszReturnType = "vector";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockVector )";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pAdapter = (void*)&ScriptAdapter_60;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszReturnType = "string";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pszScriptName = "GetSettingsBlockString";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockString )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_61;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockAsset";
        b.m_pszReturnType = "asset";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockAsset )";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pAdapter = (void*)&ScriptAdapter_62;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockStringAsAsset";
        b.m_pszReturnType = "asset";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockStringAsAsset )";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pAdapter = (void*)&ScriptAdapter_63;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its array in that setting block, and returns an object representing the array. Throws a script error if the field does not exist.";
        b.m_pszReturnType = "var";
        b.m_pszScriptName = "GetSettingsBlockArray";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockArray )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_64;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "int";
        b.m_pszDescription = "Given a settings array (from GetSettingsBlockArray), returns the number of elements in the array.";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var settingsArray";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetSettingsArraySize";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsArraySize )";
        b.m_pAdapter = (void*)&ScriptAdapter_65;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "var";
        b.m_pszDescription = "Given a settings array (from GetSettingsBlockArray), returns the requested element of the array as a settings block.";
        b.m_b28 = 0;
        b.m_pszArgTypes = "var settingsArray, int index";
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetSettingsArrayElem";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsArrayElem )";
        b.m_pAdapter = (void*)&ScriptAdapter_66;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings asset name, returns the 31-bit \"unique ID\" that was generated for it in Bakery.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "asset settingsAssetName";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "GetUniqueIdForSettingsAsset";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_Script_GetUniqueIdForSettingsAsset";
        b.m_pszReturnType = "int";
        b.m_nFlags = 0;
        SharedScript_bind_1406981B0(&b, (void*)&SharedScript_fn_1408B37E0);
        b.m_pAdapter = (void*)&ScriptAdapter_67;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a 31-bit unique ID for a settings asset, returns the settings asset name.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "int uniqueId";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "GetSettingsAssetForUniqueId";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_Script_GetSettingsAssetForUniqueId";
        b.m_pszReturnType = "asset";
        b.m_nFlags = 0;
        SharedScript_bind_1408F3420(&b, (void*)&SharedScript_fn_1408B3880);
        b.m_pAdapter = (void*)&ScriptAdapter_68;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings asset name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetGlobalSettingsBool";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetGlobalSettingsBool";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F3490(&b, (void*)&Client_Script_GetGlobalSettingsBool);
        b.m_pAdapter = (void*)&ScriptAdapter_69;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetGlobalSettingsInt";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetGlobalSettingsInt";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F3530(&b, (void*)&Client_Script_GetGlobalSettingsInt);
        b.m_pAdapter = (void*)&ScriptAdapter_70;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetGlobalSettingsFloat";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetGlobalSettingsFloat";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F35D0(&b, (void*)&Client_Script_GetGlobalSettingsFloat);
        b.m_pAdapter = (void*)&ScriptAdapter_71;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetGlobalSettingsVector";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetGlobalSettingsVector";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F3670(&b, (void*)&SharedScript_fn_1408B3500);
        b.m_pAdapter = (void*)&ScriptAdapter_72;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetGlobalSettingsString";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetGlobalSettingsString";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F3710(&b, (void*)&SharedScript_fn_1408B33B0);
        b.m_pAdapter = (void*)&ScriptAdapter_73;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetGlobalSettingsAsset";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetGlobalSettingsAsset";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F37B0(&b, (void*)&SharedScript_fn_1408B3530);
        b.m_pAdapter = (void*)&ScriptAdapter_74;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings asset setting name and key, resolves a string key to its value in that setting info file. Throws a script error if the field does not exist.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetGlobalSettingsStringAsAsset";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetGlobalSettingsStringAsAsset";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F37B0(&b, (void*)&SharedScript_fn_1408B3690);
        b.m_pAdapter = (void*)&ScriptAdapter_75;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Slow dev ONLY. Given a player setting name and key, resolves a string key to its value in that setting info file";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Dev_GetAISettingByKeyField_Global";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetAISettingByKeyField_Global";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 2;
        SharedScript_bind_1408F3850(&b, (void*)&SharedScript_fn_1408B3990);
        b.m_pAdapter = (void*)&ScriptAdapter_76;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Slow dev ONLY. Given a player setting name and key, resolves a string key to its asset value in that setting info file";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Dev_GetAISettingAssetByKeyField_Global";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetAISettingAssetByKeyField_Global";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 2;
        SharedScript_bind_1408F38F0(&b, (void*)&SharedScript_fn_1408B3A50);
        b.m_pAdapter = (void*)&ScriptAdapter_77;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a weapon name and key, resolves a string key to its value in that weapons info file. Assumes no mods set.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetWeaponInfoFileKeyField_Global";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_GetWeaponInfoFileKeyField_Global";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F3850(&b, (void*)&SharedScript_fn_1408B40B0);
        b.m_pAdapter = (void*)&ScriptAdapter_78;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a weapon name, a list of weapon mods to apply, and key, returns the value of that field in that weapons info file.";
        b.m_ParamVec.Clear();
        b.m_pszReturnType = "var";
        b.m_pszScriptName = "GetWeaponInfoFileKeyField_WithMods_Global";
        b.m_pParamTypes = nullptr;
        b.m_pszFunction = "Client_GetWeaponInfoFileKeyField_WithMods_Global";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "string weaponName, array< string > modArray, string key";
        b.m_nFlags = 0;
        SharedScript_bind_1408F3990(&b, (void*)&SharedScript_fn_1408B3D10);
        b.m_pAdapter = (void*)&ScriptAdapter_79;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a weapon name, returns a list of the mods available on that weapon";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszReturnType = "array< string >";
        b.m_nParamCount = 0;
        b.m_pszArgTypes = "string weaponName";
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "GetWeaponMods_Global";
        b.m_pszFunction = "Client_GetWeaponMods_Global";
        b.m_nFlags = 0;
        SharedScript_bind_1408F3A60(&b, (void*)&SharedScript_fn_1408B41C0);
        b.m_pAdapter = (void*)&ScriptAdapter_80;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszReturnType = "void";
        b.m_nParamCount = 0;
        b.m_pszArgTypes = "entity ent, string weaponName, array< string > modArray";
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "SetBodyGroupsForWeaponConfig";
        b.m_pszFunction = "Client_Script_SetBodyGroupsForWeaponConfig";
        b.m_nFlags = 0;
        SharedScript_bind_1408F3AD0(&b, (void*)&SharedScript_fn_1408B3B60);
        b.m_pAdapter = (void*)&ScriptAdapter_81;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a weapon name and key, resolves a string key to its value in that weapons info file. Assumes no mods set.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "string weaponname, string key";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "GetWeaponInfoFileKeyFieldAsset_Global";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_GetWeaponInfoFileKeyFieldAsset_Global";
        b.m_pszReturnType = "asset";
        b.m_nFlags = 0;
        SharedScript_bind_1408F38F0(&b, (void*)&SharedScript_fn_1408B40D0);
        b.m_pAdapter = (void*)&ScriptAdapter_82;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a weapon name, a list of weapon mods to apply, and key, returns the value of that field in that weapons info file.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetWeaponInfoFileKeyFieldAsset_WithMods_Global";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_GetWeaponInfoFileKeyFieldAsset_WithMods_Global";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "asset";
        b.m_pszArgTypes = "string weaponName, array< string > modArray, string key";
        b.m_nFlags = 0;
        SharedScript_bind_1408F3BA0(&b, (void*)&SharedScript_fn_1408B4150);
        b.m_pAdapter = (void*)&ScriptAdapter_83;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given ( entity, hitboxIndex ) - returns the hitgroup for the hitbox on that entity";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetHitgroupForHitboxOnEntity";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_GetHitgroupForHitboxOnEntity";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F3C70(&b, (void*)&SharedScript_fn_1408B42D0);
        b.m_pAdapter = (void*)&ScriptAdapter_84;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Check out file from P4";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DevP4Checkout";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptDevP4Checkout";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        SharedScript_bind_140698E30(&b, (void*)&SharedScript_fn_1401B3280);
        b.m_pAdapter = (void*)&ScriptAdapter_85;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Add or edit a file to P4";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DevP4Add";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptDevP4Add";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        SharedScript_bind_140698E30(&b, (void*)&SharedScript_fn_1401B3280);
        b.m_pAdapter = (void*)&ScriptAdapter_86;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Append string to a temp buffer. Dev only.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DevTextBufferWrite";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptDevTextBufferWrite";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        SharedScript_bind_140698E30(&b, (void*)&SharedScript_fn_1408D4160);
        b.m_pAdapter = (void*)&ScriptAdapter_87;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Append string to a temp buffer. Dev only.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DevTextBufferClear";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Client_ScriptDevTextBufferClear";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_88;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Dump temp buffer out to specified path/filename.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "DevTextBufferDumpToFile";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptDevTextBufferDumpToFile";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        SharedScript_bind_140317360(&b, (void*)&SharedScript_fn_1408D4170);
        b.m_pAdapter = (void*)&ScriptAdapter_89;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPersistentDataDefScriptVersion";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptGetPersistentDataDefScriptVersion";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_90;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get a count of how many distinct values the given enum has.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PersistenceGetEnumCount";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptPersistenceGetEnumCount";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1406981B0(&b, (void*)&SharedScript_fn_1408D4260);
        b.m_pAdapter = (void*)&ScriptAdapter_91;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get a count of how many distinct values the given enum has.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PersistenceGetEnumIndexForItemName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptPersistenceGetEnumIndexForItemName";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F3D10(&b, (void*)&SharedScript_fn_1408D4310);
        b.m_pAdapter = (void*)&ScriptAdapter_92;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get a count of how many distinct values the given enum has.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PersistenceGetEnumItemNameForIndex";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptPersistenceGetEnumItemNameForIndex";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140843220(&b, (void*)&SharedScript_fn_1408D43E0);
        b.m_pAdapter = (void*)&ScriptAdapter_93;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the given enum value contains the given value.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PersistenceEnumValueIsValid";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptPersistenceEnumValueIsValid";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_14069BDA0(&b, (void*)&SharedScript_fn_1408D44B0);
        b.m_pAdapter = (void*)&ScriptAdapter_94;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Get a count of how many elements the given item has.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PersistenceGetArrayCount";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_ScriptPersistenceGetArrayCount";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1406981B0(&b, (void*)&SharedScript_fn_1408D4580);
        b.m_pAdapter = (void*)&ScriptAdapter_95;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns whether the user is using a controller instead of a keyboard";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsControllerModeActive";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsControllerModeActive";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_96;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if the last input was from the dpad or arrow keys";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDpadNavigationActive";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetDpadNavigationActive";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_97;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the XP required for a player to get to a certain level";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetXPForLevel";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_SetXPForLevel";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698F10(&b, (void*)&SharedScript_fn_140C617E0);
        b.m_pAdapter = (void*)&ScriptAdapter_98;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets level for a player with a given amount of XP";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetLevelForXP";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetLevelForXP";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698D50(&b, (void*)&SharedScript_fn_140C617D0);
        b.m_pAdapter = (void*)&ScriptAdapter_99;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the value of a convar as a string";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetConVarString";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetConVarString";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140699E40(&b, (void*)&SharedScript_fn_1408D4630);
        b.m_pAdapter = (void*)&ScriptAdapter_100;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the value of a convar as an integer";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetConVarInt";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetConVarInt";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1406981B0(&b, (void*)&SharedScript_fn_1408D46D0);
        b.m_pAdapter = (void*)&ScriptAdapter_101;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the value of a convar as a float";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetConVarFloat";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetConVarFloat";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140699440(&b, (void*)&SharedScript_fn_1408D4770);
        b.m_pAdapter = (void*)&ScriptAdapter_102;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the value of a convar as a boolean";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetConVarBool";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetConVarBool";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140317360(&b, (void*)&SharedScript_fn_1408D4810);
        b.m_pAdapter = (void*)&ScriptAdapter_103;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the value of a convar with a string";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetConVarString";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_SetConVarString";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_14069C2C0(&b, (void*)&SharedScript_fn_1408D48B0);
        b.m_pAdapter = (void*)&ScriptAdapter_104;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the value of a convar with an integer";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetConVarInt";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_SetConVarInt";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1407A6960(&b, (void*)&SharedScript_fn_1408D4990);
        b.m_pAdapter = (void*)&ScriptAdapter_105;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the value of a convar with a float";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetConVarFloat";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_SetConVarFloat";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698C40(&b, (void*)&SharedScript_fn_1408D4A60);
        b.m_pAdapter = (void*)&ScriptAdapter_106;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the value of a convar with a boolean";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetConVarBool";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_SetConVarBool";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_1408F3DB0(&b, (void*)&SharedScript_fn_1408D4B40);
        b.m_pAdapter = (void*)&ScriptAdapter_107;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Sets the value of a convar to its internal default value";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "SetConVarToDefault";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_SetConVarToDefault";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140698E30(&b, (void*)&SharedScript_fn_1408D4C20);
        b.m_pAdapter = (void*)&ScriptAdapter_108;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns if an entity is a magnetic target";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsMagneticTarget";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_IsMagneticTarget";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140699C20(&b, (void*)&SharedScript_fn_1408D4CF0);
        b.m_pAdapter = (void*)&ScriptAdapter_109;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Is entity a turret";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsTurret";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_IsTurret";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        SharedScript_bind_140699C20(&b, (void*)&SharedScript_fn_1408D4D90);
        b.m_pAdapter = (void*)&ScriptAdapter_110;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Precache a material for use with SetImage.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PrecacheHUDMaterial";
        b.m_nParamCount = 0;
        b.m_pszFunction = "ScriptPrecacheHUDMaterial";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "asset";
        b.m_nFlags = 0;
        SharedScript_bind_140698E30(&b, (void*)&SharedScript_fn_1408B2800);
        b.m_pAdapter = (void*)&ScriptAdapter_111;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Remove all ragdolls";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "RemoveAllRagdolls";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_RemoveAllRagdolls";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_112;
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
        b.m_pszReturnType = "float";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "GetSafeAreaScaleSetting";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Script_GetSafeAreaScaleSetting";
        b.m_pszArgTypes = "";
        b.m_pAdapter = (void*)&ScriptAdapter_113;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetMusicReducedSetting";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetMusicReducedSetting";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_114;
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
        b.m_pszScriptName = "DeathHintsSettingIsEnabled";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_DeathHintsSettingIsEnabled";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_115;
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
        b.m_pszScriptName = "GetDamageIndicatorStyle_Pilot";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetDamageIndicatorStyle_Pilot";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_116;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetDamageIndicatorStyle_Titan";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_GetDamageIndicatorStyle_Titan";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_117;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns whether a demo is being played back";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "IsPlayingDemo";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_IsPlayingDemo";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_118;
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
        b.m_pszScriptName = "EverythingUnlockedConVarEnabled";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_EverythingUnlockedConVarEnabled";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_119;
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
        b.m_pszScriptName = "GetUnixTimestamp";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetUnixTimestamp";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_120;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    SharedScript_extra_1407F1F80(vm);
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "int";
        b.m_pszDescription = "Gets the color ID for the specified colorName.";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string colorName";
        b.m_nFlags = 0;
        b.m_pszScriptName = "ColorPalette_GetIDFromString";
        b.m_pszFunction = "SHARED_SCRIPT( Script_ColorPalette_GetIDFromString )";
        b.m_pAdapter = (void*)&ScriptAdapter_122;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_b28 = 0;
        b.m_pszDescription = "Gets the RGB values for the color specified by the colorID.";
        b.m_nFlags = 0;
        b.m_pszReturnType = "vector";
        b.m_pszArgTypes = "int colorID";
        b.m_pszScriptName = "ColorPalette_GetColorFromID";
        b.m_pszFunction = "Script_ColorPalette_GetColorFromID";
        b.m_pAdapter = (void*)&ScriptAdapter_123;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    SharedScript_extra_1408D5070(vm);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "int versionMajor, int versionMinor, table keyValuePairs";
        b.m_pszReturnType = "void";
        b.m_pszScriptName = "CreatePINTelemetryHeader";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_CreatePINTelemetryHeader )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_125;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "string eventName, table headerKeyValuePairs, table bodyKeyValuePairs";
        b.m_pszReturnType = "void";
        b.m_pszScriptName = "AddPINTelemetryEvent";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_AddPINTelemetryEvent )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_126;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the platform name the way PIN likes it";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPINPlatformName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetPINPlatformName";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_127;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Gets the title ID for PIN";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "GetPINTitleId";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Client_Script_GetPINTitleId";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_128;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Set the legendary view model and world model for the weapon. These values override the default values for the weapon. Set the values to \"\" to use default world or view model again.";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszArgTypes = "string weaponName, int legendaryIndex, asset viewModelName, asset worldModelName";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "SetWeaponLegendaryModel";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "Client_Script_SetWeaponLegendaryModel";
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        SharedScript_bind_1408F4120(&b, (void*)&SharedScript_fn_1408D5A40);
        b.m_pAdapter = (void*)&ScriptAdapter_129;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "void";
        b.m_pszDescription = "Setup an optic appearance override for this weapon type.";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string weaponName, string oaName, int overrideIndex, OpticAppearanceOverride oao";
        b.m_nFlags = 0;
        b.m_pszScriptName = "SetupOpticAppearanceOverride";
        b.m_pszFunction = "SHARED_SCRIPT( Script_SetupOpticAppearanceOverride )";
        b.m_pAdapter = (void*)&ScriptAdapter_130;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    ScriptVM_RegisterConstant(vm, "GRX_ITEMFLAVORMODE_NONE", 0);
    ScriptVM_RegisterConstant(vm, "GRX_ITEMFLAVORMODE_REGULAR", 1);
    ScriptVM_RegisterConstant(vm, "GRX_ITEMFLAVORMODE_PACK", 2);
    ScriptVM_RegisterConstant(vm, "GRX_ITEMFLAVORMODE_CONSUMABLE", 3);
    ScriptVM_RegisterConstant(vm, "GRX_ITEMFLAVORMODE_CURRENCY", 4);
    ScriptVM_RegisterConstant(vm, "GRX_ITEMFLAVORMODE_COUNT", 5);
    ScriptVM_RegisterConstant(vm, "GRX_CURRENCY_PREMIUM", 0);
    ScriptVM_RegisterConstant(vm, "GRX_CURRENCY_CREDITS", 1);
    ScriptVM_RegisterConstant(vm, "GRX_CURRENCY_CRAFTING", 2);
    ScriptVM_RegisterConstant(vm, "GRX_CURRENCY_SEASON02_EVENT01", 3);
    ScriptVM_RegisterConstant(vm, "GRX_CURRENCY_COUNT", 4);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_CRAFT_ITEM", 1);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_PURCHASE_CHARACTER", 2);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_PURCHASE_PACK", 3);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_PURCHASE_STORE_OFFER", 4);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_CURRENCY", 5);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_ITEM", 6);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_ACCOUNT_SEQUENCE_REWARD", 7);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_BATTLEPASS_SEQUENCE_REWARD", 8);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_EA_ACCESS_SEQUENCE_REWARD", 9);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_EA_PREMIER", 10);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_PS_PLUS_SEQUENCE_REWARD", 11);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_TWITCH_SEQUENCE_REWARD", 12);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_UNKNOWN_SEQUENCE_REWARD", 13);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_BUNDLE_FOUNDER_SEQUENCE_REWARD", 14);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_GIVE_BUNDLE_STARTER_SEQUENCE_REWARD", 15);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_AUTOOPEN_PACK", 16);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_OPEN_PACK", 17);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_REFRESH_USER_INFO", 18);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYGOAL_TRANSFER_ENTITLEMENTS", 19);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYOWNER_CLIENT", 1);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYOWNER_SERVER", 2);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYSTATE_NONE", 0);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYSTATE_ACTIVE", 1);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYSTATE_NOERROR", 2);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYSTATE_ERROR", 3);
    ScriptVM_RegisterConstant(vm, "GRX_HTTPQUERYSTATE_INTERRUPTED", 4);
    ScriptVM_RegisterConstant(vm, "GRX_INVENTORYERROR_NONE", 0);
    ScriptVM_RegisterConstant(vm, "GRX_INVENTORYERROR_UNKNOWNITEM", 1);
    ScriptVM_RegisterConstant(vm, "GRX_INVENTORYERROR_BACKEND", 2);
    ScriptVM_RegisterConstant(vm, "GRX_INVENTORYSTATE_UNINITIALIZED", 0);
    ScriptVM_RegisterConstant(vm, "GRX_INVENTORYSTATE_INITIALIZING", 1);
    ScriptVM_RegisterConstant(vm, "GRX_INVENTORYSTATE_DIRTY", 2);
    ScriptVM_RegisterConstant(vm, "GRX_INVENTORYSTATE_CLEAN", 3);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "string itemAlias, int GRX_ITEMFLAVORMODE_";
        b.m_pszReturnType = "int";
        b.m_pszScriptName = "GRX_RegisterItem";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_RegisterItem )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_175;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GRX_GetConsumableCount";
        b.m_pszReturnType = "int";
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_GetConsumableCount )";
        b.m_pszArgTypes = "int itemIdx";
        b.m_pAdapter = (void*)&ScriptAdapter_176;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GRX_GetPackCount";
        b.m_pszReturnType = "int";
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_GetPackCount )";
        b.m_pszArgTypes = "int itemIdx";
        b.m_pAdapter = (void*)&ScriptAdapter_177;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GRX_HasItem";
        b.m_pszReturnType = "bool";
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_HasItem )";
        b.m_pszArgTypes = "int itemIdx";
        b.m_pAdapter = (void*)&ScriptAdapter_178;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    if (vm == g_pUIScriptVM_14D4151F0)
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszReturnType = "GRXUserInfo";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GRX_GetUserInfo";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_GetUserInfo )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_179;
        ScriptVM_RegisterFunction(vm, &b, true);
    }
    SharedScript_tail_1408310C0(vm);
}
