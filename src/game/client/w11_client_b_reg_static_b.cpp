// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <emmintrin.h>

namespace W11RegClient
{
struct ParamVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE void SetCount(int n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(int n);
    void Grow(s64 num);
    FORCEINLINE void AddToTailRef(int v) { int tmp = v; _AddToTailRef(&tmp); }
    void _AddToTailRef(const int* v);
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(elem + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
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

    FORCEINLINE ScriptFuncBinding() : m_pszFunction(nullptr), m_pszDescription(nullptr),
        m_pszReturnType(nullptr), m_pszArgTypes(nullptr), m_b28(1), m_bIsStatic(0),
        m_nFlags(0), m_pParamTypes(nullptr), m_nParamCount(0), m_nReturnType(0x21)
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
    }
    ~ScriptFuncBinding();
};

struct alignas(16) ScriptFuncBindingInline
{
    const char* m_pszScriptName;
    const char* m_pszFunction;
    const char* m_pszDescription;
    const char* m_pszReturnType;
    const char* m_pszArgTypes;
    u8          m_b28;
    u8          m_bIsStatic;
    u8          pad_2a[2];
    s32         m_nFlags;
    const char* m_pParamTypes;
    s32         m_nParamCount;
    s32         m_nReturnType;
    ParamVec    m_ParamVec;
    void*       m_pAdapter;

    FORCEINLINE ScriptFuncBindingInline()
    {
        m_ParamVec.m_nGrowSize = 0;
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_ParamVec.m_pMemory), _mm_setzero_si128());
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_pszDescription), _mm_setzero_si128());
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
    ~ScriptFuncBindingInline();
};

struct alignas(16) ScriptFuncBindingDyn : ScriptFuncBinding
{
    ScriptFuncBindingDyn();
    ~ScriptFuncBindingDyn();
};

} // namespace W11RegClient

using namespace W11RegClient;

extern "C"
{
    extern void* g_W11RegClient_VM_14D4D9700;
    void W11RegClient_utlmem_init(ParamVec* v, int nGrow, s64 nInit);
    void W11RegClient_vec_reserve(ParamVec* v, int n);
    void W11RegClient_vec_grow(ParamVec* v, s64 num);
    void W11RegClient_vec_addref(ParamVec* v, const int& val);
    void W11RegClient_reg_func(void* vm, void* b, u32 r8, bool r9, bool bFlag);
    void W11RegClient_sub_14082DA70(void* vm);
    void W11RegClient_sub_140830850(void* vm);
    void W11RegClient_sub_140833EA0(void* vm);
    void W11RegClient_sub_140834A00(void* vm);
    void W11RegClient_sub_1408A36D0();
    void W11RegClient_ad_1407A7580();
    void W11RegClient_ad_1407A79C0();
    void W11RegClient_ad_1407A7BA0();
    void W11RegClient_ad_1407A9750();
    void W11RegClient_ad_1407AA450();
    void W11RegClient_ad_1407AA4D0();
    void W11RegClient_ad_1407AA580();
    void W11RegClient_ad_1407AD660();
    void W11RegClient_ad_1407AEC60();
    void W11RegClient_ad_1407AEC60_b();
    void W11RegClient_ad_140843750();
    void W11RegClient_ad_140843750_b();
    void W11RegClient_ad_140843750_c();
    void W11RegClient_ad_1408437D0();
    void W11RegClient_ad_140843840();
    void W11RegClient_ad_140843900();
    void W11RegClient_ad_1408439B0();
    void W11RegClient_ad_140843A90();
    void W11RegClient_ad_140843B20();
    void W11RegClient_ad_140843C30();
    void W11RegClient_ad_140843D40();
    void W11RegClient_ad_140843E20();
    void W11RegClient_ad_140843F00();
    void W11RegClient_ad_140843FB0();
    void W11RegClient_ad_140844090();
    void W11RegClient_ad_140844170();
    void W11RegClient_ad_140844250();
    void W11RegClient_ad_1408442F0();
    void W11RegClient_ad_1408443D0();
    void W11RegClient_ad_1408444B0();
    void W11RegClient_ad_1408445C0();
    void W11RegClient_ad_1408446A0();
    void W11RegClient_ad_140844780();
    void W11RegClient_ad_140844860();
    void W11RegClient_ad_1408448F0();
    void W11RegClient_ad_140844960();
    void W11RegClient_ad_1408449D0();
    void W11RegClient_ad_140844A40();
    void W11RegClient_ad_140844A90();
    void W11RegClient_ad_140844AE0();
    void W11RegClient_ad_140844B50();
    void W11RegClient_ad_140844C00();
    void W11RegClient_ad_140844CB0();
    void W11RegClient_ad_140844D60();
    void W11RegClient_ad_140844E10();
    void W11RegClient_ad_140844E70();
    void W11RegClient_ad_140844F10();
    void W11RegClient_ad_140844FA0();
    void W11RegClient_ad_140845030();
    void W11RegClient_ad_1408450B0();
    void W11RegClient_ad_140845130();
    void W11RegClient_ad_140847A70();
    void W11RegClient_ad_140847B20();
    void W11RegClient_ad_140847BD0();
    void W11RegClient_ad_140847C90();
    void W11RegClient_ad_140847D40();
    void W11RegClient_ad_140847DA0();
    void W11RegClient_ad_140847E10();
    void W11RegClient_ad_140847ED0();
    void W11RegClient_ad_140847F90();
    void W11RegClient_ad_140848000();
    void W11RegClient_ad_140848070();
    void W11RegClient_ad_1408480E0();
    void W11RegClient_ad_140848140();
    void W11RegClient_ad_1408481B0();
    void W11RegClient_ad_140848220();
    void W11RegClient_ad_1408482B0();
    void W11RegClient_ad_140848320();
    void W11RegClient_ad_140848370();
    void W11RegClient_ad_1408483D0();
    void W11RegClient_ad_140848430();
    void W11RegClient_ad_1408484D0();
    void W11RegClient_ad_140848560();
    void W11RegClient_ad_1408485F0();
    void W11RegClient_ad_140848670();
    void W11RegClient_ad_140848720();
    void W11RegClient_ad_1408487D0();
    void W11RegClient_ad_140848850();
    void W11RegClient_ad_1408488D0();
    void W11RegClient_ad_140848940();
    void W11RegClient_ad_1408489B0();
    void W11RegClient_ad_140848A50();
    void W11RegClient_ad_1408ED4E0();
    void W11RegClient_ad_1408ED520();
    void W11RegClient_ad_1408ED560();
    void W11RegClient_ad_1408ED5A0();
    void W11RegClient_ad_1408ED5E0();
    void W11RegClient_ad_1408ED620();
    void W11RegClient_ad_1408ED740();
    void W11RegClient_ad_1408ED780();
    void W11RegClient_ad_1408ED950();
    void W11RegClient_ad_1408ED990();
    void W11RegClient_ad_1408ED9D0();
    void W11RegClient_ad_1408EDA10();
    void W11RegClient_ad_1408EDA50();
    void W11RegClient_ad_1408EDA90();
    void W11RegClient_ad_1408EDAD0();
    void W11RegClient_ad_1408EDB10();
    void W11RegClient_ad_1408EDC20();
    void W11RegClient_ad_1408EDC60();
    void W11RegClient_ad_1408EDCA0();
    void W11RegClient_ad_1408EDCE0();
    void W11RegClient_ad_1408EDD20();
    void W11RegClient_ad_1408EDD60();
    void W11RegClient_ad_1408FA170();
    void W11RegClient_ad_1408FA200();
    void W11RegClient_ad_1408FA280();
    void W11RegClient_ad_1408FA340();
}

void ParamVec::Reserve(int n) { W11RegClient_vec_reserve(this, n); }
void ParamVec::Grow(s64 num) { W11RegClient_vec_grow(this, num); }
void ParamVec::_AddToTailRef(const int* v) { W11RegClient_vec_addref(this, *v); }

ScriptFuncBindingDyn::ScriptFuncBindingDyn()
{
    W11RegClient_utlmem_init(&m_ParamVec, 0, 0);
    m_ParamVec.m_Size = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&m_pszDescription), _mm_setzero_si128());
    m_pszFunction = nullptr;
    m_pszArgTypes = nullptr;
    m_b28 = 1;
    m_bIsStatic = 0;
    m_nReturnType = 0x21;
    m_pParamTypes = nullptr;
    m_nParamCount = 0;
}

// @decomp va=0x14082da70 symbol=RegisterClientExtraScriptFuncs_14082DA70 status=matched name=sub_14082da70 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientExtraScriptFuncs_14082DA70(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 5;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Returns the number of gamemodes in the current playlist";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "GetCurrentPlaylistGamemodesCount";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "Client_GetCurrentPlaylistGamemodesCount";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&W11RegClient_ad_140848A50;
        W11RegClient_reg_func(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Returns the number of gamemodes in the specified playlist";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "GetPlaylistGamemodesCount";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszFunction = "Client_GetPlaylistGamemodesCount";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 5;
        s_bind_1.m_ParamVec.SetCount(1);
        s_bind_1.m_ParamVec.AddToTail(34);
        s_bind_1.m_pAdapter = (void*)&W11RegClient_ad_1408489B0;
        W11RegClient_reg_func(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Returns the name of the gamemode at the specified index in the current playlist";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndex";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pszFunction = "Client_GetCurrentPlaylistGamemodeByIndex";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 34;
        s_bind_2.m_ParamVec.SetCount(1);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_pAdapter = (void*)&W11RegClient_ad_140848940;
        W11RegClient_reg_func(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Returns the name of the gamemode at the specified index in the specified playlist";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "GetPlaylistGamemodeByIndex";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_pszFunction = "Client_GetPlaylistGamemodeByIndex";
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 34;
        s_bind_3.m_ParamVec.SetCount(2);
        s_bind_3.m_ParamVec.AddToTail(34);
        s_bind_3.m_ParamVec.AddToTail(5);
        s_bind_3.m_pAdapter = (void*)&W11RegClient_ad_1408488D0;
        W11RegClient_reg_func(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszScriptName = "GetPlaylistGamemodeByIndexVar";
        s_bind_4.m_pszDescription = "";
        s_bind_4.m_pszFunction = "Client_GetPlaylistGamemodeByIndexVar";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_nParamCount = 0;
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_nReturnType = 34;
        s_bind_4.m_ParamVec.SetCount(3);
        s_bind_4.m_ParamVec.AddToTail(34);
        s_bind_4.m_ParamVec.AddToTail(5);
        s_bind_4.m_ParamVec.AddToTail(34);
        s_bind_4.m_pAdapter = (void*)&W11RegClient_ad_140848850;
        W11RegClient_reg_func(vm, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszDescription = "";
        s_bind_5.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexVar";
        s_bind_5.m_ParamVec.m_Size = 0;
        s_bind_5.m_pszFunction = "Client_GetCurrentPlaylistGamemodeByIndexVar";
        s_bind_5.m_pParamTypes = nullptr;
        s_bind_5.m_nParamCount = 0;
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = nullptr;
        s_bind_5.m_pszArgTypes = nullptr;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_nReturnType = 34;
        s_bind_5.m_ParamVec.SetCount(3);
        s_bind_5.m_ParamVec.AddToTail(5);
        s_bind_5.m_ParamVec.AddToTail(34);
        s_bind_5.m_ParamVec.AddToTail(6);
        s_bind_5.m_pAdapter = (void*)&W11RegClient_ad_1408487D0;
        W11RegClient_reg_func(vm, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszDescription = "Returns the number of maps for the gamemode at the specified index in the current playlist";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexMapsCount";
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_pszFunction = "Client_GetCurrentPlaylistGamemodeByIndexMapsCount";
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = nullptr;
        s_bind_6.m_pszArgTypes = nullptr;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_nReturnType = 5;
        s_bind_6.m_ParamVec.SetCount(1);
        s_bind_6.m_ParamVec.AddToTail(5);
        s_bind_6.m_pAdapter = (void*)&W11RegClient_ad_140848720;
        W11RegClient_reg_func(vm, &s_bind_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszDescription = "Returns the number of maps for the gamemode at the specified index in the specified playlist";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_pszScriptName = "GetPlaylistGamemodeByIndexMapsCount";
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_pszFunction = "Client_GetPlaylistGamemodeByIndexMapsCount";
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszReturnType = nullptr;
        s_bind_7.m_pszArgTypes = nullptr;
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_nReturnType = 5;
        s_bind_7.m_ParamVec.SetCount(2);
        s_bind_7.m_ParamVec.AddToTail(34);
        s_bind_7.m_ParamVec.AddToTail(5);
        s_bind_7.m_pAdapter = (void*)&W11RegClient_ad_140848670;
        W11RegClient_reg_func(vm, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszDescription = "Returns the name of the map at the specified gamemode and map indices in the current playlist";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexMapByIndex";
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_pszFunction = "Client_GetCurrentPlaylistGamemodeByIndexMapByIndex";
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = nullptr;
        s_bind_8.m_pszArgTypes = nullptr;
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_nReturnType = 34;
        s_bind_8.m_ParamVec.SetCount(2);
        s_bind_8.m_ParamVec.AddToTail(5);
        s_bind_8.m_ParamVec.AddToTail(5);
        s_bind_8.m_pAdapter = (void*)&W11RegClient_ad_1408485F0;
        W11RegClient_reg_func(vm, &s_bind_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszDescription = "Returns the name of the map at the specified gamemode and map indices in the specified playlist";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszScriptName = "GetPlaylistGamemodeByIndexMapByIndex";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_pszFunction = "Client_GetPlaylistGamemodeByIndexMapByIndex";
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_pszReturnType = nullptr;
        s_bind_9.m_pszArgTypes = nullptr;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_nReturnType = 34;
        s_bind_9.m_ParamVec.SetCount(3);
        s_bind_9.m_ParamVec.AddToTail(34);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_pAdapter = (void*)&W11RegClient_ad_140848560;
        W11RegClient_reg_func(vm, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszDescription = "Returns the total number of maps in current playlist";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_pszScriptName = "GetCurrentPlaylistMapsCount";
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_pszFunction = "Client_GetCurrentPlaylistMapsCount";
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_pszReturnType = nullptr;
        s_bind_10.m_pszArgTypes = nullptr;
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_nReturnType = 5;
        s_bind_10.m_pAdapter = (void*)&W11RegClient_ad_1408484D0;
        W11RegClient_reg_func(vm, &s_bind_10, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Returns the total number of maps in the specified playlist";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "GetPlaylistMapsCount";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszFunction = "Client_GetPlaylistMapsCount";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_nReturnType = 5;
        s_bind_11.m_ParamVec.SetCount(1);
        s_bind_11.m_ParamVec.AddToTail(34);
        s_bind_11.m_pAdapter = (void*)&W11RegClient_ad_140848430;
        W11RegClient_reg_func(vm, &s_bind_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_pszDescription = "";
        s_bind_12.m_pszScriptName = "IsPrivateMatch";
        s_bind_12.m_ParamVec.m_Size = 0;
        s_bind_12.m_pszFunction = "Client_IsPrivateMatch";
        s_bind_12.m_pParamTypes = nullptr;
        s_bind_12.m_nParamCount = 0;
        s_bind_12.m_bIsStatic = 0;
        s_bind_12.m_pszReturnType = nullptr;
        s_bind_12.m_pszArgTypes = nullptr;
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_nReturnType = 6;
        s_bind_12.m_pAdapter = (void*)&W11RegClient_ad_1408483D0;
        W11RegClient_reg_func(vm, &s_bind_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_pszDescription = "";
        s_bind_13.m_pszScriptName = "IsCoopMatch";
        s_bind_13.m_ParamVec.m_Size = 0;
        s_bind_13.m_pszFunction = "Client_IsCoopMatch";
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = nullptr;
        s_bind_13.m_pszArgTypes = nullptr;
        s_bind_13.m_nFlags = 0;
        s_bind_13.m_nReturnType = 6;
        s_bind_13.m_pAdapter = (void*)&W11RegClient_ad_140848370;
        W11RegClient_reg_func(vm, &s_bind_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_pszDescription = "";
        s_bind_14.m_pszScriptName = "GetLobbyTeamsShowAsBalanced";
        s_bind_14.m_ParamVec.m_Size = 0;
        s_bind_14.m_pszFunction = "Client_GetLobbyTeamsShowAsBalanced";
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_nParamCount = 0;
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = nullptr;
        s_bind_14.m_pszArgTypes = nullptr;
        s_bind_14.m_nFlags = 0;
        s_bind_14.m_nReturnType = 6;
        s_bind_14.m_pAdapter = (void*)&W11RegClient_ad_140848320;
        W11RegClient_reg_func(vm, &s_bind_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_pszDescription = "";
        s_bind_15.m_pszScriptName = "DevLobbyIsFrozen";
        s_bind_15.m_ParamVec.m_Size = 0;
        s_bind_15.m_pszFunction = "Client_DevLobbyIsFrozen";
        s_bind_15.m_pParamTypes = nullptr;
        s_bind_15.m_nParamCount = 0;
        s_bind_15.m_bIsStatic = 0;
        s_bind_15.m_pszReturnType = nullptr;
        s_bind_15.m_pszArgTypes = nullptr;
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_nReturnType = 6;
        s_bind_15.m_pAdapter = (void*)&W11RegClient_ad_1407AD660;
        W11RegClient_reg_func(vm, &s_bind_15, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_16;
        s_bind_16.m_pszDescription = "";
        s_bind_16.m_pszScriptName = "GetGamemodeVarOrUseValue";
        s_bind_16.m_ParamVec.m_Size = 0;
        s_bind_16.m_pszFunction = "Client_GetGamemodeVarOrUseValue";
        s_bind_16.m_pParamTypes = nullptr;
        s_bind_16.m_nParamCount = 0;
        s_bind_16.m_bIsStatic = 0;
        s_bind_16.m_pszReturnType = nullptr;
        s_bind_16.m_pszArgTypes = nullptr;
        s_bind_16.m_nFlags = 0;
        s_bind_16.m_nReturnType = 34;
        s_bind_16.m_ParamVec.SetCount(3);
        s_bind_16.m_ParamVec.AddToTail(34);
        s_bind_16.m_ParamVec.AddToTail(34);
        s_bind_16.m_ParamVec.AddToTail(34);
        s_bind_16.m_pAdapter = (void*)&W11RegClient_ad_1408482B0;
        W11RegClient_reg_func(vm, &s_bind_16, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_17;
        s_bind_17.m_ParamVec.m_Size = 0;
        s_bind_17.m_pszDescription = "Returns the total number of playlists";
        s_bind_17.m_pParamTypes = nullptr;
        s_bind_17.m_pszScriptName = "GetPlaylistCount";
        s_bind_17.m_nParamCount = 0;
        s_bind_17.m_pszFunction = "Client_GetPlaylistCount";
        s_bind_17.m_bIsStatic = 0;
        s_bind_17.m_pszReturnType = nullptr;
        s_bind_17.m_pszArgTypes = nullptr;
        s_bind_17.m_nFlags = 0;
        s_bind_17.m_nReturnType = 5;
        s_bind_17.m_pAdapter = (void*)&W11RegClient_ad_140848220;
        W11RegClient_reg_func(vm, &s_bind_17, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_18;
        s_bind_18.m_ParamVec.m_Size = 0;
        s_bind_18.m_pszDescription = "Gets the name of the playlist, by index";
        s_bind_18.m_pParamTypes = nullptr;
        s_bind_18.m_pszScriptName = "GetPlaylistName";
        s_bind_18.m_nParamCount = 0;
        s_bind_18.m_pszFunction = "Client_GetPlaylistName";
        s_bind_18.m_bIsStatic = 0;
        s_bind_18.m_pszReturnType = nullptr;
        s_bind_18.m_pszArgTypes = nullptr;
        s_bind_18.m_nFlags = 0;
        s_bind_18.m_nReturnType = 42;
        s_bind_18.m_ParamVec.SetCount(1);
        s_bind_18.m_ParamVec.AddToTail(5);
        s_bind_18.m_pAdapter = (void*)&W11RegClient_ad_1408481B0;
        W11RegClient_reg_func(vm, &s_bind_18, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_19;
        s_bind_19.m_ParamVec.m_Size = 0;
        s_bind_19.m_pszDescription = "Get the original value of a variable from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_19.m_pParamTypes = nullptr;
        s_bind_19.m_pszScriptName = "GetPlaylistVarOrUseValueOriginal";
        s_bind_19.m_nParamCount = 0;
        s_bind_19.m_pszFunction = "Client_GetPlaylistVarOrUseValueOriginal";
        s_bind_19.m_bIsStatic = 0;
        s_bind_19.m_pszReturnType = nullptr;
        s_bind_19.m_pszArgTypes = nullptr;
        s_bind_19.m_nFlags = 0;
        s_bind_19.m_nReturnType = 34;
        s_bind_19.m_ParamVec.SetCount(3);
        s_bind_19.m_ParamVec.AddToTail(34);
        s_bind_19.m_ParamVec.AddToTail(34);
        s_bind_19.m_ParamVec.AddToTail(34);
        s_bind_19.m_pAdapter = (void*)&W11RegClient_ad_140848140;
        W11RegClient_reg_func(vm, &s_bind_19, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_20;
        s_bind_20.m_ParamVec.m_Size = 0;
        s_bind_20.m_pszDescription = "Get the name of the current playlist";
        s_bind_20.m_pParamTypes = nullptr;
        s_bind_20.m_pszScriptName = "GetCurrentPlaylistName";
        s_bind_20.m_nParamCount = 0;
        s_bind_20.m_pszFunction = "Client_GetCurrentPlaylistName";
        s_bind_20.m_bIsStatic = 0;
        s_bind_20.m_pszReturnType = nullptr;
        s_bind_20.m_pszArgTypes = nullptr;
        s_bind_20.m_nFlags = 0;
        s_bind_20.m_nReturnType = 34;
        s_bind_20.m_pAdapter = (void*)&W11RegClient_ad_1408480E0;
        W11RegClient_reg_func(vm, &s_bind_20, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_21;
        s_bind_21.m_ParamVec.m_Size = 0;
        s_bind_21.m_pszDescription = "Get the original value of a variable from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_21.m_pParamTypes = nullptr;
        s_bind_21.m_pszScriptName = "GetCurrentPlaylistVarOrUseValueOriginal";
        s_bind_21.m_nParamCount = 0;
        s_bind_21.m_pszFunction = "Client_GetCurrentPlaylistVarOrUseValueOriginal";
        s_bind_21.m_bIsStatic = 0;
        s_bind_21.m_pszReturnType = nullptr;
        s_bind_21.m_pszArgTypes = nullptr;
        s_bind_21.m_nFlags = 0;
        s_bind_21.m_nReturnType = 34;
        s_bind_21.m_ParamVec.SetCount(2);
        s_bind_21.m_ParamVec.AddToTail(34);
        s_bind_21.m_ParamVec.AddToTail(34);
        s_bind_21.m_pAdapter = (void*)&W11RegClient_ad_140848070;
        W11RegClient_reg_func(vm, &s_bind_21, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_22;
        s_bind_22.m_ParamVec.m_Size = 0;
        s_bind_22.m_pszDescription = "Get the value of a string from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_22.m_pParamTypes = nullptr;
        s_bind_22.m_pszScriptName = "GetPlaylistVarString";
        s_bind_22.m_nParamCount = 0;
        s_bind_22.m_pszFunction = "Client_GetPlaylistVarString";
        s_bind_22.m_bIsStatic = 0;
        s_bind_22.m_pszReturnType = nullptr;
        s_bind_22.m_pszArgTypes = nullptr;
        s_bind_22.m_nFlags = 0;
        s_bind_22.m_nReturnType = 34;
        s_bind_22.m_ParamVec.SetCount(3);
        s_bind_22.m_ParamVec.AddToTail(34);
        s_bind_22.m_ParamVec.AddToTail(34);
        s_bind_22.m_ParamVec.AddToTail(34);
        s_bind_22.m_pAdapter = (void*)&W11RegClient_ad_140848000;
        W11RegClient_reg_func(vm, &s_bind_22, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_23;
        s_bind_23.m_ParamVec.m_Size = 0;
        s_bind_23.m_pszDescription = "Get the value of a bool from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_23.m_pParamTypes = nullptr;
        s_bind_23.m_pszScriptName = "GetPlaylistVarBool";
        s_bind_23.m_nParamCount = 0;
        s_bind_23.m_pszFunction = "Client_GetPlaylistVarBool";
        s_bind_23.m_bIsStatic = 0;
        s_bind_23.m_pszReturnType = nullptr;
        s_bind_23.m_pszArgTypes = nullptr;
        s_bind_23.m_nFlags = 0;
        s_bind_23.m_nReturnType = 6;
        s_bind_23.m_ParamVec.SetCount(3);
        s_bind_23.m_ParamVec.AddToTail(34);
        s_bind_23.m_ParamVec.AddToTail(34);
        s_bind_23.m_ParamVec.AddToTail(6);
        s_bind_23.m_pAdapter = (void*)&W11RegClient_ad_140847F90;
        W11RegClient_reg_func(vm, &s_bind_23, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_24;
        s_bind_24.m_ParamVec.m_Size = 0;
        s_bind_24.m_pszDescription = "Get the value of an integer from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_24.m_pParamTypes = nullptr;
        s_bind_24.m_pszScriptName = "GetPlaylistVarInt";
        s_bind_24.m_nParamCount = 0;
        s_bind_24.m_pszFunction = "Client_GetPlaylistVarInt";
        s_bind_24.m_bIsStatic = 0;
        s_bind_24.m_pszReturnType = nullptr;
        s_bind_24.m_pszArgTypes = nullptr;
        s_bind_24.m_nFlags = 0;
        s_bind_24.m_nReturnType = 5;
        s_bind_24.m_ParamVec.SetCount(3);
        s_bind_24.m_ParamVec.AddToTail(34);
        s_bind_24.m_ParamVec.AddToTail(34);
        s_bind_24.m_ParamVec.AddToTail(5);
        s_bind_24.m_pAdapter = (void*)&W11RegClient_ad_140847ED0;
        W11RegClient_reg_func(vm, &s_bind_24, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_25;
        s_bind_25.m_ParamVec.m_Size = 0;
        s_bind_25.m_pszDescription = "Get the value of a float from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_25.m_pParamTypes = nullptr;
        s_bind_25.m_pszScriptName = "GetPlaylistVarFloat";
        s_bind_25.m_nParamCount = 0;
        s_bind_25.m_pszFunction = "Client_GetPlaylistVarFloat";
        s_bind_25.m_bIsStatic = 0;
        s_bind_25.m_pszReturnType = nullptr;
        s_bind_25.m_pszArgTypes = nullptr;
        s_bind_25.m_nFlags = 0;
        s_bind_25.m_nReturnType = 1;
        s_bind_25.m_ParamVec.SetCount(3);
        s_bind_25.m_ParamVec.AddToTail(34);
        s_bind_25.m_ParamVec.AddToTail(34);
        s_bind_25.m_ParamVec.AddToTail(1);
        s_bind_25.m_pAdapter = (void*)&W11RegClient_ad_140847E10;
        W11RegClient_reg_func(vm, &s_bind_25, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_26;
        s_bind_26.m_ParamVec.m_Size = 0;
        s_bind_26.m_pszDescription = "Get the value of a string from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_26.m_pParamTypes = nullptr;
        s_bind_26.m_pszScriptName = "GetCurrentPlaylistVarString";
        s_bind_26.m_nParamCount = 0;
        s_bind_26.m_pszFunction = "Client_GetCurrentPlaylistVarString";
        s_bind_26.m_bIsStatic = 0;
        s_bind_26.m_pszReturnType = nullptr;
        s_bind_26.m_pszArgTypes = nullptr;
        s_bind_26.m_nFlags = 0;
        s_bind_26.m_nReturnType = 34;
        s_bind_26.m_ParamVec.SetCount(2);
        s_bind_26.m_ParamVec.AddToTail(34);
        s_bind_26.m_ParamVec.AddToTail(34);
        s_bind_26.m_pAdapter = (void*)&W11RegClient_ad_140847DA0;
        W11RegClient_reg_func(vm, &s_bind_26, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_27;
        s_bind_27.m_ParamVec.m_Size = 0;
        s_bind_27.m_pszDescription = "Get the value of a bool from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_27.m_pParamTypes = nullptr;
        s_bind_27.m_pszScriptName = "GetCurrentPlaylistVarBool";
        s_bind_27.m_nParamCount = 0;
        s_bind_27.m_pszFunction = "Client_GetCurrentPlaylistVarBool";
        s_bind_27.m_bIsStatic = 0;
        s_bind_27.m_pszReturnType = nullptr;
        s_bind_27.m_pszArgTypes = nullptr;
        s_bind_27.m_nFlags = 0;
        s_bind_27.m_nReturnType = 6;
        s_bind_27.m_ParamVec.SetCount(2);
        s_bind_27.m_ParamVec.AddToTail(34);
        s_bind_27.m_ParamVec.AddToTail(6);
        s_bind_27.m_pAdapter = (void*)&W11RegClient_ad_140847D40;
        W11RegClient_reg_func(vm, &s_bind_27, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_28;
        s_bind_28.m_ParamVec.m_Size = 0;
        s_bind_28.m_pszDescription = "Get the value of an integer from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_28.m_pParamTypes = nullptr;
        s_bind_28.m_pszScriptName = "GetCurrentPlaylistVarInt";
        s_bind_28.m_nParamCount = 0;
        s_bind_28.m_pszFunction = "Client_GetCurrentPlaylistVarInt";
        s_bind_28.m_bIsStatic = 0;
        s_bind_28.m_pszReturnType = nullptr;
        s_bind_28.m_pszArgTypes = nullptr;
        s_bind_28.m_nFlags = 0;
        s_bind_28.m_nReturnType = 5;
        s_bind_28.m_ParamVec.SetCount(2);
        s_bind_28.m_ParamVec.AddToTail(34);
        s_bind_28.m_ParamVec.AddToTail(5);
        s_bind_28.m_pAdapter = (void*)&W11RegClient_ad_140847C90;
        W11RegClient_reg_func(vm, &s_bind_28, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_29;
        s_bind_29.m_ParamVec.m_Size = 0;
        s_bind_29.m_pszDescription = "Get the value of a float from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_29.m_pParamTypes = nullptr;
        s_bind_29.m_pszScriptName = "GetCurrentPlaylistVarFloat";
        s_bind_29.m_nParamCount = 0;
        s_bind_29.m_pszFunction = "Client_GetCurrentPlaylistVarFloat";
        s_bind_29.m_bIsStatic = 0;
        s_bind_29.m_pszReturnType = nullptr;
        s_bind_29.m_pszArgTypes = nullptr;
        s_bind_29.m_nFlags = 0;
        s_bind_29.m_nReturnType = 1;
        s_bind_29.m_ParamVec.SetCount(2);
        s_bind_29.m_ParamVec.AddToTail(34);
        s_bind_29.m_ParamVec.AddToTail(1);
        s_bind_29.m_pAdapter = (void*)&W11RegClient_ad_140847BD0;
        W11RegClient_reg_func(vm, &s_bind_29, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_30;
        s_bind_30.m_ParamVec.m_Size = 0;
        s_bind_30.m_pszDescription = "Gets the max players for the specified playlist";
        s_bind_30.m_pParamTypes = nullptr;
        s_bind_30.m_pszScriptName = "GetMaxPlayersForPlaylistName";
        s_bind_30.m_nParamCount = 0;
        s_bind_30.m_pszFunction = "Client_GetMaxPlayersForPlaylistName";
        s_bind_30.m_bIsStatic = 0;
        s_bind_30.m_pszReturnType = nullptr;
        s_bind_30.m_pszArgTypes = nullptr;
        s_bind_30.m_nFlags = 0;
        s_bind_30.m_nReturnType = 5;
        s_bind_30.m_ParamVec.SetCount(1);
        s_bind_30.m_ParamVec.AddToTail(34);
        s_bind_30.m_pAdapter = (void*)&W11RegClient_ad_140847B20;
        W11RegClient_reg_func(vm, &s_bind_30, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_31;
        s_bind_31.m_ParamVec.m_Size = 0;
        s_bind_31.m_pszDescription = "Gets the max teams for the specified playlist";
        s_bind_31.m_pParamTypes = nullptr;
        s_bind_31.m_pszScriptName = "GetMaxTeamsForPlaylistName";
        s_bind_31.m_nParamCount = 0;
        s_bind_31.m_pszFunction = "Client_GetMaxTeamsForPlaylistName";
        s_bind_31.m_bIsStatic = 0;
        s_bind_31.m_pszReturnType = nullptr;
        s_bind_31.m_pszArgTypes = nullptr;
        s_bind_31.m_nFlags = 0;
        s_bind_31.m_nReturnType = 5;
        s_bind_31.m_ParamVec.SetCount(1);
        s_bind_31.m_ParamVec.AddToTail(34);
        s_bind_31.m_pAdapter = (void*)&W11RegClient_ad_140847A70;
        W11RegClient_reg_func(vm, &s_bind_31, 0, false, false);
    }
}

// @decomp va=0x1408ba710 symbol=RegisterClientSharedScriptFuncs_1408BA710 status=matched name=sub_1408ba710 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientSharedScriptFuncs_1408BA710(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 6;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszScriptName = "AABBIntersectsAABB";
        s_bind_0.m_pszDescription = "Check if two OBBs intersect";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_pszFunction = "Client_ScriptAABBIntersectsAABB";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.SetCount(7);
        s_bind_0.m_ParamVec.AddToTail(3);
        s_bind_0.m_ParamVec.AddToTail(3);
        s_bind_0.m_ParamVec.AddToTail(3);
        s_bind_0.m_ParamVec.AddToTail(3);
        s_bind_0.m_ParamVec.AddToTail(3);
        s_bind_0.m_ParamVec.AddToTail(3);
        s_bind_0.m_ParamVec.AddToTail(1);
        s_bind_0.m_pAdapter = (void*)&W11RegClient_ad_1408FA340;
        W11RegClient_reg_func(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_pszDescription = "Check if two OBBs intersect";
        s_bind_1.m_pszScriptName = "OBBIntersectsOBB";
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszFunction = "Client_ScriptOBBIntersectsOBB";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 6;
        s_bind_1.m_ParamVec.SetCount(9);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(1);
        s_bind_1.m_pAdapter = (void*)&W11RegClient_ad_1408FA280;
        W11RegClient_reg_func(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Do multiple LOS checks, early out if any return true. Runs on multiple threads";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pParamTypes = "....ii";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = "bool";
        s_bind_2.m_nReturnType = 6;
        s_bind_2.m_pszArgTypes = "starts array, ends array, ent ignoreEntity, TRACE_MASK_* mask, TRACE_COLLISION_GROUP_* group";
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_pszScriptName = "TraceLOSMultiple";
        s_bind_2.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLOSMultiple )";
        s_bind_2.m_pAdapter = (void*)&W11RegClient_ad_1408ED4E0;
        W11RegClient_reg_func(vm, &s_bind_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_b28 = 0;
        s_bind_3.m_pszDescription = "Does a trace and returns struct of result values.";
        s_bind_3.m_pszReturnType = "TraceResults";
        s_bind_3.m_pszScriptName = "TraceLine";
        s_bind_3.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        s_bind_3.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLine )";
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_pAdapter = (void*)&W11RegClient_ad_1408ED520;
        W11RegClient_reg_func(vm, &s_bind_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_pszReturnType = "TraceResults";
        s_bind_4.m_pszDescription = "Does a high-detail (per poly on static models) trace and returns struct of result values.";
        s_bind_4.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        s_bind_4.m_pszScriptName = "TraceLineHighDetail";
        s_bind_4.m_b28 = 0;
        s_bind_4.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineHighDetail )";
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_pAdapter = (void*)&W11RegClient_ad_1408ED560;
        W11RegClient_reg_func(vm, &s_bind_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszReturnType = "TraceResults";
        s_bind_5.m_pszScriptName = "TraceHull";
        s_bind_5.m_pszDescription = "Does a hull trace and returns table of result values. Default value of up is <0,0,1>";
        s_bind_5.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHull )";
        s_bind_5.m_pszArgTypes = "vector startPos, vector endPos, vector hullMins, vector hullMaxs, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, vector upDir = null, entity tracingEntity = null";
        s_bind_5.m_b28 = 0;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_pAdapter = (void*)&W11RegClient_ad_1408ED5A0;
        W11RegClient_reg_func(vm, &s_bind_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_pszDescription = "Does a hull trace and returns table of result values. Default value of up is <0,0,1>";
        s_bind_6.m_pszScriptName = "TraceHullEntsOnly";
        s_bind_6.m_pszReturnType = "TraceResults";
        s_bind_6.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHullEntsOnly )";
        s_bind_6.m_pszArgTypes = "vector startPos, vector endPos, vector hullMins, vector hullMaxs, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, vector upDir = null, entity tracingEntity = null";
        s_bind_6.m_b28 = 0;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_pAdapter = (void*)&W11RegClient_ad_1408ED5E0;
        W11RegClient_reg_func(vm, &s_bind_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_pszReturnType = "TraceResults";
        s_bind_7.m_pszDescription = "Does a trace and returns table of result values.";
        s_bind_7.m_b28 = 0;
        s_bind_7.m_pszArgTypes = "vector startPos, vector endPos, int traceMask = 0";
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_pszScriptName = "TraceLineNoEnts";
        s_bind_7.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineNoEnts )";
        s_bind_7.m_pAdapter = (void*)&W11RegClient_ad_1408ED620;
        W11RegClient_reg_func(vm, &s_bind_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_pszReturnType = "TraceResults";
        s_bind_8.m_pszDescription = "Does a trace for the ping using the given trace mask and collision group none. Team is for friendly team checks that the ping ignores.";
        s_bind_8.m_b28 = 0;
        s_bind_8.m_pszArgTypes = "entity player, float traceDist, int traceMask, int collGroup";
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_pszScriptName = "PingTraceForPlayer";
        s_bind_8.m_pszFunction = "SHARED_SCRIPT( ScriptPingTraceForPlayer )";
        s_bind_8.m_pAdapter = (void*)&W11RegClient_ad_1408ED740;
        W11RegClient_reg_func(vm, &s_bind_8, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_b28 = 0;
        s_bind_9.m_pszArgTypes = "vector startPos, vector endPos, entity ignore, entity tracingEntity = null";
        s_bind_9.m_pszDescription = "";
        s_bind_9.m_pszScriptName = "TraceLineSimple";
        s_bind_9.m_pszReturnType = "float";
        s_bind_9.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineSimple )";
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_pAdapter = (void*)&W11RegClient_ad_1408ED780;
        W11RegClient_reg_func(vm, &s_bind_9, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_pszDescription = "";
        s_bind_10.m_pszArgTypes = "vector startPos, vector endPos, vector hullMin, vector hullMax, entity ignore, entity tracingEntity = null";
        s_bind_10.m_pszReturnType = "float";
        s_bind_10.m_pszScriptName = "TraceHullSimple";
        s_bind_10.m_b28 = 0;
        s_bind_10.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHullSimple )";
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_pAdapter = (void*)&W11RegClient_ad_1408ED950;
        W11RegClient_reg_func(vm, &s_bind_10, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Enable/Disable coordinate check on trace start/end positions";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "DoTraceCoordCheck";
        *(u64*)&s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszFunction = "Client_ScriptDoTraceCoordCheck";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_ParamVec.SetCount(1);
        s_bind_11.m_ParamVec.AddToTail(6);
        s_bind_11.m_pAdapter = (void*)&W11RegClient_ad_1407AEC60;
        W11RegClient_reg_func(vm, &s_bind_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_b28 = 0;
        s_bind_12.m_pszDescription = "Does a trace a returns all ents along a line";
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_pszReturnType = "array< entity >";
        s_bind_12.m_pszArgTypes = "vector startPos, vector endPos, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        s_bind_12.m_pszScriptName = "TraceGetEntsAlongLine";
        s_bind_12.m_pszFunction = "SHARED_SCRIPT( ScriptTraceGetEntsAlongLine )";
        s_bind_12.m_pAdapter = (void*)&W11RegClient_ad_1408ED990;
        W11RegClient_reg_func(vm, &s_bind_12, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_pszDescription = "";
        s_bind_13.m_pszScriptName = "CheckPassThroughDir";
        s_bind_13.m_ParamVec.m_Size = 0;
        s_bind_13.m_pszFunction = "Client_Script_CheckPassThroughDir";
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = nullptr;
        s_bind_13.m_pszArgTypes = nullptr;
        s_bind_13.m_nFlags = 0;
        s_bind_13.m_nReturnType = 6;
        s_bind_13.m_ParamVec.SetCount(3);
        s_bind_13.m_ParamVec.AddToTail(13);
        s_bind_13.m_ParamVec.AddToTail(3);
        s_bind_13.m_ParamVec.AddToTail(3);
        s_bind_13.m_pAdapter = (void*)&W11RegClient_ad_1408FA200;
        W11RegClient_reg_func(vm, &s_bind_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_ParamVec.m_Size = 0;
        s_bind_14.m_pszDescription = "Check if point is in front of line defined by point and direction";
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_pszScriptName = "IsPointInFrontofLine";
        s_bind_14.m_nParamCount = 0;
        s_bind_14.m_pszFunction = "Client_IsPointInFrontofLine";
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = nullptr;
        s_bind_14.m_pszArgTypes = nullptr;
        s_bind_14.m_nFlags = 0;
        s_bind_14.m_nReturnType = 6;
        s_bind_14.m_ParamVec.SetCount(3);
        s_bind_14.m_ParamVec.AddToTail(3);
        s_bind_14.m_ParamVec.AddToTail(3);
        s_bind_14.m_ParamVec.AddToTail(3);
        s_bind_14.m_pAdapter = (void*)&W11RegClient_ad_1408FA170;
        W11RegClient_reg_func(vm, &s_bind_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_pszReturnType = "float";
        s_bind_15.m_pszDescription = "Gets the distance in units of point p along path points";
        s_bind_15.m_b28 = 0;
        s_bind_15.m_pszArgTypes = "array< vector > points, vector pos";
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_pszScriptName = "GetDistanceAlongPath";
        s_bind_15.m_pszFunction = "SHARED_SCRIPT( ScriptGetDistanceAlongPath )";
        s_bind_15.m_pAdapter = (void*)&W11RegClient_ad_1408ED9D0;
        W11RegClient_reg_func(vm, &s_bind_15, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_16;
        s_bind_16.m_b28 = 0;
        s_bind_16.m_pszDescription = "Returns a position that is the specified distance along path points";
        s_bind_16.m_nFlags = 0;
        s_bind_16.m_pszReturnType = "vector";
        s_bind_16.m_pszArgTypes = "array< vector > points, float dist";
        s_bind_16.m_pszScriptName = "GetPointAtDistanceAlongPath";
        s_bind_16.m_pszFunction = "SHARED_SCRIPT( ScriptGetPointAtDistanceAlongPath )";
        s_bind_16.m_pAdapter = (void*)&W11RegClient_ad_1408EDA10;
        W11RegClient_reg_func(vm, &s_bind_16, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_17;
        s_bind_17.m_pszReturnType = "float";
        s_bind_17.m_pszDescription = "Returns the total length between path points";
        s_bind_17.m_b28 = 0;
        s_bind_17.m_pszArgTypes = "array< vector > points";
        s_bind_17.m_nFlags = 0;
        s_bind_17.m_pszScriptName = "GetPathLength";
        s_bind_17.m_pszFunction = "SHARED_SCRIPT( ScriptGetPathLength )";
        s_bind_17.m_pAdapter = (void*)&W11RegClient_ad_1408EDA50;
        W11RegClient_reg_func(vm, &s_bind_17, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_18;
        s_bind_18.m_b28 = 0;
        s_bind_18.m_pszScriptName = "DeferredTraceLine";
        s_bind_18.m_pszFunction = "DeferredTraceLine";
        s_bind_18.m_pszDescription = "Requests a deferred trace and returns a deferred trace context";
        s_bind_18.m_pszReturnType = "var";
        s_bind_18.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEnt = null, int traceMask = 0, int collisionGroup = 0";
        s_bind_18.m_nFlags = 0;
        s_bind_18.m_pAdapter = (void*)&W11RegClient_ad_1408EDA90;
        W11RegClient_reg_func(vm, &s_bind_18, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_19;
        s_bind_19.m_pszReturnType = "var";
        s_bind_19.m_pszDescription = "Requests a high detail deferred trace and returns a deferred trace context";
        s_bind_19.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEnt = null, int traceMask = 0, int collisionGroup = 0";
        s_bind_19.m_pszScriptName = "DeferredTraceLineHighDetail";
        s_bind_19.m_pszFunction = "DeferredTraceLineHighDetail";
        s_bind_19.m_b28 = 0;
        s_bind_19.m_nFlags = 0;
        s_bind_19.m_pAdapter = (void*)&W11RegClient_ad_1408EDAD0;
        W11RegClient_reg_func(vm, &s_bind_19, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_20;
        s_bind_20.m_pszReturnType = "var";
        s_bind_20.m_pszDescription = "Requests a simple deferred trace and returns a deferred trace context";
        s_bind_20.m_b28 = 0;
        s_bind_20.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEnt = null";
        s_bind_20.m_nFlags = 0;
        s_bind_20.m_pszScriptName = "DeferredTraceLineSimple";
        s_bind_20.m_pszFunction = "DeferredTraceLineSimple";
        s_bind_20.m_pAdapter = (void*)&W11RegClient_ad_1408EDB10;
        W11RegClient_reg_func(vm, &s_bind_20, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_21;
        s_bind_21.m_pszDescription = "Requests a deferred trace and returns a deferred trace context";
        s_bind_21.m_pszArgTypes = "vector startPos, vector endPos, vector mins, vector maxs, var ignoreEnt = null, int traceMask = 0, int collisionGroup = 0";
        s_bind_21.m_pszReturnType = "var";
        s_bind_21.m_pszScriptName = "DeferredTraceHull";
        s_bind_21.m_pszFunction = "DeferredTraceHull";
        s_bind_21.m_b28 = 0;
        s_bind_21.m_nFlags = 0;
        s_bind_21.m_pAdapter = (void*)&W11RegClient_ad_1408EDC20;
        W11RegClient_reg_func(vm, &s_bind_21, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_22;
        s_bind_22.m_b28 = 0;
        s_bind_22.m_pszDescription = "Immediately returns whether the trace is complete for the given deferred trace context (always FALSE when passed NULL.)";
        s_bind_22.m_pszArgTypes = "var deferredTrace";
        s_bind_22.m_pszReturnType = "bool";
        s_bind_22.m_nFlags = 0;
        s_bind_22.m_pszScriptName = "IsDeferredTraceFinished";
        s_bind_22.m_pszFunction = "IsDeferredTraceFinished";
        s_bind_22.m_pAdapter = (void*)&W11RegClient_ad_1408EDC60;
        W11RegClient_reg_func(vm, &s_bind_22, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_23;
        s_bind_23.m_pszReturnType = "float";
        s_bind_23.m_pszDescription = "Finished a trace synchronously and returns the fraction of a given deferred trace context";
        s_bind_23.m_pszArgTypes = "var deferredTrace";
        s_bind_23.m_pszScriptName = "GetDeferredTraceResultFraction";
        s_bind_23.m_pszFunction = "GetDeferredTraceResultFraction";
        s_bind_23.m_b28 = 0;
        s_bind_23.m_nFlags = 0;
        s_bind_23.m_pAdapter = (void*)&W11RegClient_ad_1408EDCA0;
        W11RegClient_reg_func(vm, &s_bind_23, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_24;
        s_bind_24.m_pszReturnType = "TraceResults";
        s_bind_24.m_pszDescription = "Finishes a trace if necessary, and returns the struct of result values for a given deferred trace context";
        s_bind_24.m_pszArgTypes = "var deferredTrace";
        s_bind_24.m_pszScriptName = "GetDeferredTraceResult";
        s_bind_24.m_pszFunction = "GetDeferredTraceResult";
        s_bind_24.m_b28 = 0;
        s_bind_24.m_nFlags = 0;
        s_bind_24.m_pAdapter = (void*)&W11RegClient_ad_1408EDCE0;
        W11RegClient_reg_func(vm, &s_bind_24, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_25;
        s_bind_25.m_b28 = 0;
        s_bind_25.m_pszDescription = "Returns an array of entities that are inside of a cone and visible to the apex";
        s_bind_25.m_nFlags = 0;
        s_bind_25.m_pszReturnType = "array< VisibleEntityInCone >";
        s_bind_25.m_pszArgTypes = "vector coneApex, vector coneAxis, float coneHeight, float coneAngleToAxis, array< entity > ignoredEntities, int traceMask, int flags, entity antilagPlayer, entity weapon = null";
        s_bind_25.m_pszScriptName = "FindVisibleEntitiesInCone";
        s_bind_25.m_pszFunction = "SHARED_SCRIPT( FindVisibleEntitiesInCone_Script )";
        s_bind_25.m_pAdapter = (void*)&W11RegClient_ad_1408EDD20;
        W11RegClient_reg_func(vm, &s_bind_25, 0, true, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_26;
        s_bind_26.m_b28 = 0;
        s_bind_26.m_pszDescription = "Check for vortexSphere collisions between two points";
        s_bind_26.m_nFlags = 0;
        s_bind_26.m_pszReturnType = "VortexBulletHit ornull";
        s_bind_26.m_pszArgTypes = "entity attacker, vector startPos, vector endPos";
        s_bind_26.m_pszScriptName = "VortexBulletHitCheck";
        s_bind_26.m_pszFunction = "SHARED_SCRIPT( ScriptVortexBulletHitCheck )";
        s_bind_26.m_pAdapter = (void*)&W11RegClient_ad_1408EDD60;
        W11RegClient_reg_func(vm, &s_bind_26, 0, true, false);
    }
}
