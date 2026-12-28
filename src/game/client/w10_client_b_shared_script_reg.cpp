// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace W10SharedReg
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

using namespace W10SharedReg;

extern "C"
{
    void W10SharedReg_ctor(ScriptFuncBinding* b);
    void W10SharedReg_dtor(void* p);
    void W10SharedReg_clear(void* v);
    void W10SharedReg_reg(void* vm, ScriptFuncBinding* b, bool bFlag);
    void W10SharedReg_const(void* vm, const char* name, int val);
    extern void* g_pUIScriptVM_14D4151F0;
    extern s32 g_bFlag_1685A0090;
    void W10SharedReg_init1_1408BD7C0(void* vm);
    void W10SharedReg_init2_140B71110(void* vm);
    void W10SharedReg_cb_1408D5130();
    void W10SharedReg_extra_1407F1F80(void* vm);
    void W10SharedReg_extra_1408D5070(void* vm);
    void W10SharedReg_tail_1408310C0(void* vm);
    void W10SharedReg_bind_140317360(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1406981B0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140698290(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140698C40(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140698D50(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140698E30(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140698F10(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140698FB0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140699440(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140699A50(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140699C20(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140699E40(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_14069B800(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_14069BDA0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_14069C2C0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1407A6960(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_140843220(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F19A0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F1A70(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F1B10(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F1BE0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F1CB0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F1DB0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F2260(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F2380(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F24A0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F25C0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F26E0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3420(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3490(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3530(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F35D0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3670(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3710(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F37B0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3850(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F38F0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3990(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3A60(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3AD0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3BA0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3C70(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3D10(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F3DB0(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_bind_1408F4120(ScriptFuncBinding* b, void* fn);
    void W10SharedReg_fn_1401B3280();
    void W10SharedReg_fn_1401F9930();
    void W10SharedReg_fn_14021DED0();
    void W10SharedReg_fn_14042FFB0();
    void W10SharedReg_fn_1408B1C50();
    void W10SharedReg_fn_1408B1DD0();
    void W10SharedReg_fn_1408B1E20();
    void W10SharedReg_fn_1408B1F30();
    void W10SharedReg_fn_1408B2110();
    void W10SharedReg_fn_1408B2230();
    void W10SharedReg_fn_1408B23E0();
    void W10SharedReg_fn_1408B25E0();
    void W10SharedReg_fn_1408B2800();
    void W10SharedReg_fn_1408B3380();
    void W10SharedReg_fn_1408B3390();
    void W10SharedReg_fn_1408B33A0();
    void W10SharedReg_fn_1408B33B0();
    void W10SharedReg_fn_1408B3500();
    void W10SharedReg_fn_1408B3530();
    void W10SharedReg_fn_1408B3690();
    void W10SharedReg_fn_1408B37E0();
    void W10SharedReg_fn_1408B3880();
    void W10SharedReg_fn_1408B3990();
    void W10SharedReg_fn_1408B3A50();
    void W10SharedReg_fn_1408B3B60();
    void W10SharedReg_fn_1408B3D10();
    void W10SharedReg_fn_1408B40B0();
    void W10SharedReg_fn_1408B40D0();
    void W10SharedReg_fn_1408B4150();
    void W10SharedReg_fn_1408B41C0();
    void W10SharedReg_fn_1408B42D0();
    void W10SharedReg_fn_1408CC1A0();
    void W10SharedReg_fn_1408CC580();
    void W10SharedReg_fn_1408CC590();
    void W10SharedReg_fn_1408CC5F0();
    void W10SharedReg_fn_1408CC620();
    void W10SharedReg_fn_1408CC720();
    void W10SharedReg_fn_1408CCA90();
    void W10SharedReg_fn_1408CCEB0();
    void W10SharedReg_fn_1408CCF00();
    void W10SharedReg_fn_1408D4160();
    void W10SharedReg_fn_1408D4170();
    void W10SharedReg_fn_1408D4260();
    void W10SharedReg_fn_1408D4310();
    void W10SharedReg_fn_1408D43E0();
    void W10SharedReg_fn_1408D44B0();
    void W10SharedReg_fn_1408D4580();
    void W10SharedReg_fn_1408D4630();
    void W10SharedReg_fn_1408D46D0();
    void W10SharedReg_fn_1408D4770();
    void W10SharedReg_fn_1408D4810();
    void W10SharedReg_fn_1408D48B0();
    void W10SharedReg_fn_1408D4990();
    void W10SharedReg_fn_1408D4A60();
    void W10SharedReg_fn_1408D4B40();
    void W10SharedReg_fn_1408D4C20();
    void W10SharedReg_fn_1408D4CF0();
    void W10SharedReg_fn_1408D4D90();
    void W10SharedReg_fn_1408D4FC0();
    void W10SharedReg_fn_1408D4FF0();
    void W10SharedReg_fn_1408D5020();
    void W10SharedReg_fn_1408D5040();
    void W10SharedReg_fn_1408D53C0();
    void W10SharedReg_fn_1408D5A40();
    void W10SharedReg_fn_140C617D0();
    void W10SharedReg_fn_140C617E0();
    void W10SharedReg_ad_0();
    void W10SharedReg_ad_1();
    void W10SharedReg_ad_2();
    void W10SharedReg_ad_3();
    void W10SharedReg_ad_4();
    void W10SharedReg_ad_5();
    void W10SharedReg_ad_6();
    void W10SharedReg_ad_7();
    void W10SharedReg_ad_8();
    void W10SharedReg_ad_9();
    void W10SharedReg_ad_10();
    void W10SharedReg_ad_11();
    void W10SharedReg_ad_12();
    void W10SharedReg_ad_13();
    void W10SharedReg_ad_14();
    void W10SharedReg_ad_15();
    void W10SharedReg_ad_16();
    void W10SharedReg_ad_17();
    void W10SharedReg_ad_18();
    void W10SharedReg_ad_19();
    void W10SharedReg_ad_20();
    void W10SharedReg_ad_21();
    void W10SharedReg_ad_22();
    void W10SharedReg_ad_23();
    void W10SharedReg_ad_24();
    void W10SharedReg_ad_25();
    void W10SharedReg_ad_26();
    void W10SharedReg_ad_27();
    void W10SharedReg_ad_28();
    void W10SharedReg_ad_29();
    void W10SharedReg_ad_30();
    void W10SharedReg_ad_31();
    void W10SharedReg_ad_32();
    void W10SharedReg_ad_33();
    void W10SharedReg_ad_34();
    void W10SharedReg_ad_35();
    void W10SharedReg_ad_36();
    void W10SharedReg_ad_37();
    void W10SharedReg_ad_38();
    void W10SharedReg_ad_39();
    void W10SharedReg_ad_40();
    void W10SharedReg_ad_41();
    void W10SharedReg_ad_42();
    void W10SharedReg_ad_43();
    void W10SharedReg_ad_44();
    void W10SharedReg_ad_45();
    void W10SharedReg_ad_46();
    void W10SharedReg_ad_47();
    void W10SharedReg_ad_48();
    void W10SharedReg_ad_49();
    void W10SharedReg_ad_50();
    void W10SharedReg_ad_51();
    void W10SharedReg_ad_52();
    void W10SharedReg_ad_53();
    void W10SharedReg_ad_54();
    void W10SharedReg_ad_55();
    void W10SharedReg_ad_56();
    void W10SharedReg_ad_57();
    void W10SharedReg_ad_58();
    void W10SharedReg_ad_59();
    void W10SharedReg_ad_60();
    void W10SharedReg_ad_61();
    void W10SharedReg_ad_62();
    void W10SharedReg_ad_63();
    void W10SharedReg_ad_64();
    void W10SharedReg_ad_65();
    void W10SharedReg_ad_66();
    void W10SharedReg_ad_67();
    void W10SharedReg_ad_68();
    void W10SharedReg_ad_69();
    void W10SharedReg_ad_70();
    void W10SharedReg_ad_71();
    void W10SharedReg_ad_72();
    void W10SharedReg_ad_73();
    void W10SharedReg_ad_74();
    void W10SharedReg_ad_75();
    void W10SharedReg_ad_76();
    void W10SharedReg_ad_77();
    void W10SharedReg_ad_78();
    void W10SharedReg_ad_79();
    void W10SharedReg_ad_80();
    void W10SharedReg_ad_81();
    void W10SharedReg_ad_82();
    void W10SharedReg_ad_83();
    void W10SharedReg_ad_84();
    void W10SharedReg_ad_85();
    void W10SharedReg_ad_86();
    void W10SharedReg_ad_87();
    void W10SharedReg_ad_88();
    void W10SharedReg_ad_89();
    void W10SharedReg_ad_90();
    void W10SharedReg_ad_91();
    void W10SharedReg_ad_92();
    void W10SharedReg_ad_93();
    void W10SharedReg_ad_94();
    void W10SharedReg_ad_95();
    void W10SharedReg_ad_96();
    void W10SharedReg_ad_97();
    void W10SharedReg_ad_98();
    void W10SharedReg_ad_99();
    void W10SharedReg_ad_100();
    void W10SharedReg_ad_101();
    void W10SharedReg_ad_102();
    void W10SharedReg_ad_103();
    void W10SharedReg_ad_104();
    void W10SharedReg_ad_105();
    void W10SharedReg_ad_106();
    void W10SharedReg_ad_107();
    void W10SharedReg_ad_108();
    void W10SharedReg_ad_109();
    void W10SharedReg_ad_110();
    void W10SharedReg_ad_111();
    void W10SharedReg_ad_112();
    void W10SharedReg_ad_113();
    void W10SharedReg_ad_114();
    void W10SharedReg_ad_115();
    void W10SharedReg_ad_116();
    void W10SharedReg_ad_117();
    void W10SharedReg_ad_118();
    void W10SharedReg_ad_119();
    void W10SharedReg_ad_120();
    void W10SharedReg_ad_122();
    void W10SharedReg_ad_123();
    void W10SharedReg_ad_125();
    void W10SharedReg_ad_126();
    void W10SharedReg_ad_127();
    void W10SharedReg_ad_128();
    void W10SharedReg_ad_129();
    void W10SharedReg_ad_130();
    void W10SharedReg_ad_175();
    void W10SharedReg_ad_176();
    void W10SharedReg_ad_177();
    void W10SharedReg_ad_178();
    void W10SharedReg_ad_179();
}

ScriptFuncBinding::ScriptFuncBinding() { W10SharedReg_ctor(this); }
ScriptFuncBinding::~ScriptFuncBinding() { W10SharedReg_dtor(this); }
void ParamVec::Clear() { W10SharedReg_clear(this); }

// @decomp va=0x1408d6640 symbol=RegisterSharedScriptFuncs_1408D6640 status=matched name=sub_1408d6640 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterSharedScriptFuncs_1408D6640(void* vm)
{
    if (vm == g_pUIScriptVM_14D4151F0)
        g_bFlag_1685A0090 = 0;
    W10SharedReg_init1_1408BD7C0(vm);
    W10SharedReg_init2_140B71110(vm);
    void* p8 = *(void**)((u8*)vm + 0x08);
    void* p60 = *(void**)((u8*)p8 + 0x60);
    *(void**)((u8*)p60 + 0x43a0) = (void*)&W10SharedReg_cb_1408D5130;
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Generate a random floating point number in [0, A)";
        b.m_ParamVec.Clear();
        b.m_nParamCount = 0;
        b.m_pszScriptName = "RandomFloat";
        b.m_bIsStatic = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_RandomFloat )";
        b.m_pParamTypes = ".n";
        b.m_pAdapter = (void*)&W10SharedReg_ad_0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "float";
        b.m_nReturnType = 1;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_1;
        b.m_nReturnType = 1;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_2;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int";
        b.m_nReturnType = 5;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_3;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int, int";
        b.m_nReturnType = 5;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_4;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "int, int";
        b.m_nReturnType = 5;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_5;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_6;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_7;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_8;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_9;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_10;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140317360(&b, (void*)&W10SharedReg_fn_1408D4FC0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_11;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140699E40(&b, (void*)&W10SharedReg_fn_1408D4FF0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_12;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698E30(&b, (void*)&W10SharedReg_fn_1408D5020);
        b.m_pAdapter = (void*)&W10SharedReg_ad_13;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_14069C2C0(&b, (void*)&W10SharedReg_fn_1408D5040);
        b.m_pAdapter = (void*)&W10SharedReg_ad_14;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F19A0(&b, (void*)&W10SharedReg_fn_14021DED0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_15;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_16;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_17;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140317360(&b, (void*)&W10SharedReg_fn_1401F9930);
        b.m_pAdapter = (void*)&W10SharedReg_ad_18;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_14069B800(&b, (void*)&W10SharedReg_fn_14042FFB0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_19;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140699A50(&b, (void*)&W10SharedReg_fn_1408B1C50);
        b.m_pAdapter = (void*)&W10SharedReg_ad_20;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140699A50(&b, (void*)&W10SharedReg_fn_1408B1DD0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_21;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1A70(&b, (void*)&W10SharedReg_fn_1408B1E20);
        b.m_pAdapter = (void*)&W10SharedReg_ad_22;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1A70(&b, (void*)&W10SharedReg_fn_1408B1F30);
        b.m_pAdapter = (void*)&W10SharedReg_ad_23;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1B10(&b, (void*)&W10SharedReg_fn_1408B2110);
        b.m_pAdapter = (void*)&W10SharedReg_ad_24;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1B10(&b, (void*)&W10SharedReg_fn_1408B2230);
        b.m_pAdapter = (void*)&W10SharedReg_ad_25;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1BE0(&b, (void*)&W10SharedReg_fn_1408B23E0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_26;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1BE0(&b, (void*)&W10SharedReg_fn_1408B25E0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_27;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1CB0(&b, (void*)&W10SharedReg_fn_1408D53C0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_28;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_29;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_30;
        W10SharedReg_reg(vm, &b, true);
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
        W10SharedReg_bind_140698FB0(&b, (void*)&W10SharedReg_fn_1401B3280);
        b.m_pAdapter = (void*)&W10SharedReg_ad_31;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698290(&b, (void*)&W10SharedReg_fn_1401B3280);
        b.m_pAdapter = (void*)&W10SharedReg_ad_32;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698290(&b, (void*)&W10SharedReg_fn_1401B3280);
        b.m_pAdapter = (void*)&W10SharedReg_ad_33;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_34;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_35;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_36;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698FB0(&b, (void*)&W10SharedReg_fn_1401B3280);
        b.m_pAdapter = (void*)&W10SharedReg_ad_37;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698290(&b, (void*)&W10SharedReg_fn_1401B3280);
        b.m_pAdapter = (void*)&W10SharedReg_ad_38;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_39;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_40;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1DB0(&b, (void*)&W10SharedReg_fn_1408CC1A0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_41;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_42;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_43;
        b.m_pszReturnType = "vector";
        b.m_pszArgTypes = "vecFrom, vecTo, percent";
        b.m_nReturnType = 3;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_44;
        b.m_pszReturnType = "vector";
        b.m_pszArgTypes = "vecFrom, vecTo, percent";
        b.m_nReturnType = 3;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_45;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        W10SharedReg_bind_1408F2260(&b, (void*)&W10SharedReg_fn_1408CC580);
        b.m_pAdapter = (void*)&W10SharedReg_ad_46;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F2260(&b, (void*)&W10SharedReg_fn_1408CC590);
        b.m_pAdapter = (void*)&W10SharedReg_ad_47;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F2380(&b, (void*)&W10SharedReg_fn_1408CC5F0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_48;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_14069B800(&b, (void*)&W10SharedReg_fn_1408CC620);
        b.m_pAdapter = (void*)&W10SharedReg_ad_49;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F24A0(&b, (void*)&W10SharedReg_fn_1408CC720);
        b.m_pAdapter = (void*)&W10SharedReg_ad_50;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F25C0(&b, (void*)&W10SharedReg_fn_1408CCA90);
        b.m_pAdapter = (void*)&W10SharedReg_ad_51;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F1DB0(&b, (void*)&W10SharedReg_fn_1408CCEB0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_52;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F26E0(&b, (void*)&W10SharedReg_fn_1408CCF00);
        b.m_pAdapter = (void*)&W10SharedReg_ad_53;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_54;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_55;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_56;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_57;
        W10SharedReg_reg(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockInt";
        b.m_pszReturnType = "int";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockInt )";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pAdapter = (void*)&W10SharedReg_ad_58;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_59;
        W10SharedReg_reg(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockVector";
        b.m_pszReturnType = "vector";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockVector )";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pAdapter = (void*)&W10SharedReg_ad_60;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_61;
        W10SharedReg_reg(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockAsset";
        b.m_pszReturnType = "asset";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockAsset )";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pAdapter = (void*)&W10SharedReg_ad_62;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Given a settings block (such as from GetGlobalSettingsBlock), resolves a string key to its value in that setting block. Throws a script error if the field does not exist.";
        b.m_pszScriptName = "GetSettingsBlockStringAsAsset";
        b.m_pszReturnType = "asset";
        b.m_pszFunction = "SHARED_SCRIPT( Script_GetSettingsBlockStringAsAsset )";
        b.m_pszArgTypes = "var settingsBlock, string fieldName";
        b.m_pAdapter = (void*)&W10SharedReg_ad_63;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_64;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_65;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_66;
        W10SharedReg_reg(vm, &b, true);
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
        W10SharedReg_bind_1406981B0(&b, (void*)&W10SharedReg_fn_1408B37E0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_67;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3420(&b, (void*)&W10SharedReg_fn_1408B3880);
        b.m_pAdapter = (void*)&W10SharedReg_ad_68;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3490(&b, (void*)&W10SharedReg_fn_1408B3380);
        b.m_pAdapter = (void*)&W10SharedReg_ad_69;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3530(&b, (void*)&W10SharedReg_fn_1408B3390);
        b.m_pAdapter = (void*)&W10SharedReg_ad_70;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F35D0(&b, (void*)&W10SharedReg_fn_1408B33A0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_71;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3670(&b, (void*)&W10SharedReg_fn_1408B3500);
        b.m_pAdapter = (void*)&W10SharedReg_ad_72;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3710(&b, (void*)&W10SharedReg_fn_1408B33B0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_73;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F37B0(&b, (void*)&W10SharedReg_fn_1408B3530);
        b.m_pAdapter = (void*)&W10SharedReg_ad_74;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F37B0(&b, (void*)&W10SharedReg_fn_1408B3690);
        b.m_pAdapter = (void*)&W10SharedReg_ad_75;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3850(&b, (void*)&W10SharedReg_fn_1408B3990);
        b.m_pAdapter = (void*)&W10SharedReg_ad_76;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F38F0(&b, (void*)&W10SharedReg_fn_1408B3A50);
        b.m_pAdapter = (void*)&W10SharedReg_ad_77;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3850(&b, (void*)&W10SharedReg_fn_1408B40B0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_78;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3990(&b, (void*)&W10SharedReg_fn_1408B3D10);
        b.m_pAdapter = (void*)&W10SharedReg_ad_79;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3A60(&b, (void*)&W10SharedReg_fn_1408B41C0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_80;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3AD0(&b, (void*)&W10SharedReg_fn_1408B3B60);
        b.m_pAdapter = (void*)&W10SharedReg_ad_81;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F38F0(&b, (void*)&W10SharedReg_fn_1408B40D0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_82;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3BA0(&b, (void*)&W10SharedReg_fn_1408B4150);
        b.m_pAdapter = (void*)&W10SharedReg_ad_83;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3C70(&b, (void*)&W10SharedReg_fn_1408B42D0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_84;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698E30(&b, (void*)&W10SharedReg_fn_1401B3280);
        b.m_pAdapter = (void*)&W10SharedReg_ad_85;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698E30(&b, (void*)&W10SharedReg_fn_1401B3280);
        b.m_pAdapter = (void*)&W10SharedReg_ad_86;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698E30(&b, (void*)&W10SharedReg_fn_1408D4160);
        b.m_pAdapter = (void*)&W10SharedReg_ad_87;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_88;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140317360(&b, (void*)&W10SharedReg_fn_1408D4170);
        b.m_pAdapter = (void*)&W10SharedReg_ad_89;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_90;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 1;
        b.m_nReturnType = 5;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1406981B0(&b, (void*)&W10SharedReg_fn_1408D4260);
        b.m_pAdapter = (void*)&W10SharedReg_ad_91;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3D10(&b, (void*)&W10SharedReg_fn_1408D4310);
        b.m_pAdapter = (void*)&W10SharedReg_ad_92;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140843220(&b, (void*)&W10SharedReg_fn_1408D43E0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_93;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_14069BDA0(&b, (void*)&W10SharedReg_fn_1408D44B0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_94;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1406981B0(&b, (void*)&W10SharedReg_fn_1408D4580);
        b.m_pAdapter = (void*)&W10SharedReg_ad_95;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_96;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_97;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698F10(&b, (void*)&W10SharedReg_fn_140C617E0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_98;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698D50(&b, (void*)&W10SharedReg_fn_140C617D0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_99;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140699E40(&b, (void*)&W10SharedReg_fn_1408D4630);
        b.m_pAdapter = (void*)&W10SharedReg_ad_100;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1406981B0(&b, (void*)&W10SharedReg_fn_1408D46D0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_101;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140699440(&b, (void*)&W10SharedReg_fn_1408D4770);
        b.m_pAdapter = (void*)&W10SharedReg_ad_102;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140317360(&b, (void*)&W10SharedReg_fn_1408D4810);
        b.m_pAdapter = (void*)&W10SharedReg_ad_103;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_14069C2C0(&b, (void*)&W10SharedReg_fn_1408D48B0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_104;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1407A6960(&b, (void*)&W10SharedReg_fn_1408D4990);
        b.m_pAdapter = (void*)&W10SharedReg_ad_105;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698C40(&b, (void*)&W10SharedReg_fn_1408D4A60);
        b.m_pAdapter = (void*)&W10SharedReg_ad_106;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F3DB0(&b, (void*)&W10SharedReg_fn_1408D4B40);
        b.m_pAdapter = (void*)&W10SharedReg_ad_107;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698E30(&b, (void*)&W10SharedReg_fn_1408D4C20);
        b.m_pAdapter = (void*)&W10SharedReg_ad_108;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140699C20(&b, (void*)&W10SharedReg_fn_1408D4CF0);
        b.m_pAdapter = (void*)&W10SharedReg_ad_109;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140699C20(&b, (void*)&W10SharedReg_fn_1408D4D90);
        b.m_pAdapter = (void*)&W10SharedReg_ad_110;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_140698E30(&b, (void*)&W10SharedReg_fn_1408B2800);
        b.m_pAdapter = (void*)&W10SharedReg_ad_111;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_112;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_113;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_114;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_115;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_116;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_117;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_118;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_119;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_120;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        W10SharedReg_reg(vm, &b, false);
    }
    W10SharedReg_extra_1407F1F80(vm);
    {
        static ScriptFuncBinding b;
        b.m_pszReturnType = "int";
        b.m_pszDescription = "Gets the color ID for the specified colorName.";
        b.m_b28 = 0;
        b.m_pszArgTypes = "string colorName";
        b.m_nFlags = 0;
        b.m_pszScriptName = "ColorPalette_GetIDFromString";
        b.m_pszFunction = "SHARED_SCRIPT( Script_ColorPalette_GetIDFromString )";
        b.m_pAdapter = (void*)&W10SharedReg_ad_122;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_123;
        W10SharedReg_reg(vm, &b, true);
    }
    W10SharedReg_extra_1408D5070(vm);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "int versionMajor, int versionMinor, table keyValuePairs";
        b.m_pszReturnType = "void";
        b.m_pszScriptName = "CreatePINTelemetryHeader";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_CreatePINTelemetryHeader )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&W10SharedReg_ad_125;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_126;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_127;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_128;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        W10SharedReg_reg(vm, &b, false);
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
        W10SharedReg_bind_1408F4120(&b, (void*)&W10SharedReg_fn_1408D5A40);
        b.m_pAdapter = (void*)&W10SharedReg_ad_129;
        W10SharedReg_reg(vm, &b, false);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_130;
        W10SharedReg_reg(vm, &b, true);
    }
    W10SharedReg_const(vm, "GRX_ITEMFLAVORMODE_NONE", 0);
    W10SharedReg_const(vm, "GRX_ITEMFLAVORMODE_REGULAR", 1);
    W10SharedReg_const(vm, "GRX_ITEMFLAVORMODE_PACK", 2);
    W10SharedReg_const(vm, "GRX_ITEMFLAVORMODE_CONSUMABLE", 3);
    W10SharedReg_const(vm, "GRX_ITEMFLAVORMODE_CURRENCY", 4);
    W10SharedReg_const(vm, "GRX_ITEMFLAVORMODE_COUNT", 5);
    W10SharedReg_const(vm, "GRX_CURRENCY_PREMIUM", 0);
    W10SharedReg_const(vm, "GRX_CURRENCY_CREDITS", 1);
    W10SharedReg_const(vm, "GRX_CURRENCY_CRAFTING", 2);
    W10SharedReg_const(vm, "GRX_CURRENCY_SEASON02_EVENT01", 3);
    W10SharedReg_const(vm, "GRX_CURRENCY_COUNT", 4);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_CRAFT_ITEM", 1);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_PURCHASE_CHARACTER", 2);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_PURCHASE_PACK", 3);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_PURCHASE_STORE_OFFER", 4);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_CURRENCY", 5);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_ITEM", 6);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_ACCOUNT_SEQUENCE_REWARD", 7);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_BATTLEPASS_SEQUENCE_REWARD", 8);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_EA_ACCESS_SEQUENCE_REWARD", 9);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_EA_PREMIER", 10);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_PS_PLUS_SEQUENCE_REWARD", 11);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_TWITCH_SEQUENCE_REWARD", 12);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_BONUS_UNKNOWN_SEQUENCE_REWARD", 13);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_BUNDLE_FOUNDER_SEQUENCE_REWARD", 14);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_GIVE_BUNDLE_STARTER_SEQUENCE_REWARD", 15);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_AUTOOPEN_PACK", 16);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_OPEN_PACK", 17);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_REFRESH_USER_INFO", 18);
    W10SharedReg_const(vm, "GRX_HTTPQUERYGOAL_TRANSFER_ENTITLEMENTS", 19);
    W10SharedReg_const(vm, "GRX_HTTPQUERYOWNER_CLIENT", 1);
    W10SharedReg_const(vm, "GRX_HTTPQUERYOWNER_SERVER", 2);
    W10SharedReg_const(vm, "GRX_HTTPQUERYSTATE_NONE", 0);
    W10SharedReg_const(vm, "GRX_HTTPQUERYSTATE_ACTIVE", 1);
    W10SharedReg_const(vm, "GRX_HTTPQUERYSTATE_NOERROR", 2);
    W10SharedReg_const(vm, "GRX_HTTPQUERYSTATE_ERROR", 3);
    W10SharedReg_const(vm, "GRX_HTTPQUERYSTATE_INTERRUPTED", 4);
    W10SharedReg_const(vm, "GRX_INVENTORYERROR_NONE", 0);
    W10SharedReg_const(vm, "GRX_INVENTORYERROR_UNKNOWNITEM", 1);
    W10SharedReg_const(vm, "GRX_INVENTORYERROR_BACKEND", 2);
    W10SharedReg_const(vm, "GRX_INVENTORYSTATE_UNINITIALIZED", 0);
    W10SharedReg_const(vm, "GRX_INVENTORYSTATE_INITIALIZING", 1);
    W10SharedReg_const(vm, "GRX_INVENTORYSTATE_DIRTY", 2);
    W10SharedReg_const(vm, "GRX_INVENTORYSTATE_CLEAN", 3);
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszArgTypes = "string itemAlias, int GRX_ITEMFLAVORMODE_";
        b.m_pszReturnType = "int";
        b.m_pszScriptName = "GRX_RegisterItem";
        b.m_b28 = 0;
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_RegisterItem )";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&W10SharedReg_ad_175;
        W10SharedReg_reg(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GRX_GetConsumableCount";
        b.m_pszReturnType = "int";
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_GetConsumableCount )";
        b.m_pszArgTypes = "int itemIdx";
        b.m_pAdapter = (void*)&W10SharedReg_ad_176;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GRX_GetPackCount";
        b.m_pszReturnType = "int";
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_GetPackCount )";
        b.m_pszArgTypes = "int itemIdx";
        b.m_pAdapter = (void*)&W10SharedReg_ad_177;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_pszScriptName = "GRX_HasItem";
        b.m_pszReturnType = "bool";
        b.m_pszFunction = "SHARED_SCRIPT( Script_MTX_HasItem )";
        b.m_pszArgTypes = "int itemIdx";
        b.m_pAdapter = (void*)&W10SharedReg_ad_178;
        b.m_b28 = 0;
        b.m_nFlags = 0;
        W10SharedReg_reg(vm, &b, true);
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
        b.m_pAdapter = (void*)&W10SharedReg_ad_179;
        W10SharedReg_reg(vm, &b, true);
    }
    W10SharedReg_tail_1408310C0(vm);
}
