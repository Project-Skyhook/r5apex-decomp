// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <emmintrin.h>

namespace W10RegPlaylist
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

struct alignas(16) ScriptFuncBindingDyn : ScriptFuncBinding
{
    ScriptFuncBindingDyn();
    ~ScriptFuncBindingDyn();
};

struct CSquirrelVM;

} // namespace W10RegPlaylist

using namespace W10RegPlaylist;

extern "C"
{
    void w10m_utlmem_init(ParamVec* v, int nGrow, s64 nInit);
    void w10m_vec_reserve(ParamVec* v, int n);
    void w10m_vec_grow(ParamVec* v, s64 num);
    void w10m_reg_func(CSquirrelVM* vm, void* b, u32 r8, bool bServerOnly, bool bFlag);
    void w10m_ad_10_140bc8370();
    void w10m_ad_11_140bc82d0();
    void w10m_ad_12_140bc8220();
    void w10m_ad_13_140bc81c0();
    void w10m_ad_14_140bc8160();
    void w10m_ad_15_140bc8110();
    void w10m_ad_16_1407ad660();
    void w10m_ad_17_140bc8080();
    void w10m_ad_18_140bc7fe0();
    void w10m_ad_19_140bc7f60();
    void w10m_ad_1_140bc8950();
    void w10m_ad_20_140bc7ed0();
    void w10m_ad_21_140bc7e70();
    void w10m_ad_22_140bc7de0();
    void w10m_ad_23_140bc7d50();
    void w10m_ad_24_140bc7ce0();
    void w10m_ad_25_140bc7c20();
    void w10m_ad_26_140bc7b60();
    void w10m_ad_27_140bc7ad0();
    void w10m_ad_28_140bc7a70();
    void w10m_ad_29_140bc79c0();
    void w10m_ad_2_140bc88a0();
    void w10m_ad_30_140bc7900();
    void w10m_ad_31_140bc7850();
    void w10m_ad_32_140bc77a0();
    void w10m_ad_3_140bc87e0();
    void w10m_ad_4_140bc8720();
    void w10m_ad_5_140bc86a0();
    void w10m_ad_6_140bc8600();
    void w10m_ad_7_140bc8540();
    void w10m_ad_8_140bc8480();
    void w10m_ad_9_140bc8400();
}

void ParamVec::Reserve(int n) { w10m_vec_reserve(this, n); }
void ParamVec::Grow(s64 num) { w10m_vec_grow(this, num); }

ScriptFuncBindingDyn::ScriptFuncBindingDyn()
{
    w10m_utlmem_init(&m_ParamVec, 0, 0);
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

// @decomp va=0x140bb6af0 symbol=RegisterPlaylistScriptFunctions status=cleaned name=RegisterPlaylistScriptFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterPlaylistScriptFunctions(CSquirrelVM* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 5;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Returns the number of gamemodes in the current playlist";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "GetCurrentPlaylistGamemodesCount";
        s_bind_0.m_pszFunction = "GetCurrentPlaylistGamemodesCount";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pAdapter = (void*)&w10m_ad_1_140bc8950;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        w10m_reg_func(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Returns the number of gamemodes in the specified playlist";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "GetPlaylistGamemodesCount";
        s_bind_1.m_pszFunction = "GetPlaylistGamemodesCount";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 5;
        s_bind_1.m_ParamVec.SetCount(1);
        s_bind_1.m_ParamVec.AddToTail(34);
        s_bind_1.m_pAdapter = (void*)&w10m_ad_2_140bc88a0;
        w10m_reg_func(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Returns the name of the gamemode at the specified index in the current playlist";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndex";
        s_bind_2.m_pszFunction = "GetCurrentPlaylistGamemodeByIndex";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 34;
        s_bind_2.m_ParamVec.SetCount(1);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_pAdapter = (void*)&w10m_ad_3_140bc87e0;
        w10m_reg_func(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Returns the name of the gamemode at the specified index in the specified playlist";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "GetPlaylistGamemodeByIndex";
        s_bind_3.m_pszFunction = "GetPlaylistGamemodeByIndex";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 34;
        s_bind_3.m_ParamVec.SetCount(2);
        s_bind_3.m_ParamVec.AddToTail(34);
        s_bind_3.m_ParamVec.AddToTail(5);
        s_bind_3.m_pAdapter = (void*)&w10m_ad_4_140bc8720;
        w10m_reg_func(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszScriptName = "GetPlaylistGamemodeByIndexVar";
        s_bind_4.m_pszDescription = "";
        s_bind_4.m_pszFunction = "GetPlaylistGamemodeByIndexVar";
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
        s_bind_4.m_pAdapter = (void*)&w10m_ad_5_140bc86a0;
        w10m_reg_func(vm, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszDescription = "";
        s_bind_5.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexVar";
        s_bind_5.m_pszFunction = "GetCurrentPlaylistGamemodeByIndexVar";
        s_bind_5.m_ParamVec.m_Size = 0;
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
        s_bind_5.m_pAdapter = (void*)&w10m_ad_6_140bc8600;
        w10m_reg_func(vm, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszDescription = "Returns the number of maps for the gamemode at the specified index in the current playlist";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexMapsCount";
        s_bind_6.m_pszFunction = "GetCurrentPlaylistGamemodeByIndexMapsCount";
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = nullptr;
        s_bind_6.m_pszArgTypes = nullptr;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_nReturnType = 5;
        s_bind_6.m_ParamVec.SetCount(1);
        s_bind_6.m_ParamVec.AddToTail(5);
        s_bind_6.m_pAdapter = (void*)&w10m_ad_7_140bc8540;
        w10m_reg_func(vm, &s_bind_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszDescription = "Returns the number of maps for the gamemode at the specified index in the specified playlist";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_pszScriptName = "GetPlaylistGamemodeByIndexMapsCount";
        s_bind_7.m_pszFunction = "GetPlaylistGamemodeByIndexMapsCount";
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszReturnType = nullptr;
        s_bind_7.m_pszArgTypes = nullptr;
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_nReturnType = 5;
        s_bind_7.m_ParamVec.SetCount(2);
        s_bind_7.m_ParamVec.AddToTail(34);
        s_bind_7.m_ParamVec.AddToTail(5);
        s_bind_7.m_pAdapter = (void*)&w10m_ad_8_140bc8480;
        w10m_reg_func(vm, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszDescription = "Returns the name of the map at the specified gamemode and map indices in the current playlist";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexMapByIndex";
        s_bind_8.m_pszFunction = "GetCurrentPlaylistGamemodeByIndexMapByIndex";
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = nullptr;
        s_bind_8.m_pszArgTypes = nullptr;
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_nReturnType = 34;
        s_bind_8.m_ParamVec.SetCount(2);
        s_bind_8.m_ParamVec.AddToTail(5);
        s_bind_8.m_ParamVec.AddToTail(5);
        s_bind_8.m_pAdapter = (void*)&w10m_ad_9_140bc8400;
        w10m_reg_func(vm, &s_bind_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszDescription = "Returns the name of the map at the specified gamemode and map indices in the specified playlist";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszScriptName = "GetPlaylistGamemodeByIndexMapByIndex";
        s_bind_9.m_pszFunction = "GetPlaylistGamemodeByIndexMapByIndex";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_pszReturnType = nullptr;
        s_bind_9.m_pszArgTypes = nullptr;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_nReturnType = 34;
        s_bind_9.m_ParamVec.SetCount(3);
        s_bind_9.m_ParamVec.AddToTail(34);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_pAdapter = (void*)&w10m_ad_10_140bc8370;
        w10m_reg_func(vm, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszDescription = "Returns the total number of maps in current playlist";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_pszScriptName = "GetCurrentPlaylistMapsCount";
        s_bind_10.m_pszFunction = "GetCurrentPlaylistMapsCount";
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_pAdapter = (void*)&w10m_ad_11_140bc82d0;
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_pszReturnType = nullptr;
        s_bind_10.m_pszArgTypes = nullptr;
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_nReturnType = 5;
        w10m_reg_func(vm, &s_bind_10, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Returns the total number of maps in the specified playlist";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "GetPlaylistMapsCount";
        s_bind_11.m_pszFunction = "GetPlaylistMapsCount";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_nReturnType = 5;
        s_bind_11.m_ParamVec.SetCount(1);
        s_bind_11.m_ParamVec.AddToTail(34);
        s_bind_11.m_pAdapter = (void*)&w10m_ad_12_140bc8220;
        w10m_reg_func(vm, &s_bind_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_pszDescription = "";
        s_bind_12.m_pszScriptName = "IsPrivateMatch";
        s_bind_12.m_pszFunction = "IsPrivateMatch";
        s_bind_12.m_ParamVec.m_Size = 0;
        s_bind_12.m_pAdapter = (void*)&w10m_ad_13_140bc81c0;
        s_bind_12.m_pParamTypes = nullptr;
        s_bind_12.m_nParamCount = 0;
        s_bind_12.m_bIsStatic = 0;
        s_bind_12.m_pszReturnType = nullptr;
        s_bind_12.m_pszArgTypes = nullptr;
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_nReturnType = 6;
        w10m_reg_func(vm, &s_bind_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_pszDescription = "";
        s_bind_13.m_pszScriptName = "IsCoopMatch";
        s_bind_13.m_pszFunction = "IsCoopMatch";
        s_bind_13.m_ParamVec.m_Size = 0;
        s_bind_13.m_pAdapter = (void*)&w10m_ad_14_140bc8160;
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = nullptr;
        s_bind_13.m_pszArgTypes = nullptr;
        s_bind_13.m_nFlags = 0;
        s_bind_13.m_nReturnType = 6;
        w10m_reg_func(vm, &s_bind_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_pszDescription = "";
        s_bind_14.m_pszScriptName = "GetLobbyTeamsShowAsBalanced";
        s_bind_14.m_pszFunction = "GetLobbyTeamsShowAsBalanced";
        s_bind_14.m_ParamVec.m_Size = 0;
        s_bind_14.m_pAdapter = (void*)&w10m_ad_15_140bc8110;
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_nParamCount = 0;
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = nullptr;
        s_bind_14.m_pszArgTypes = nullptr;
        s_bind_14.m_nFlags = 0;
        s_bind_14.m_nReturnType = 6;
        w10m_reg_func(vm, &s_bind_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_pszDescription = "";
        s_bind_15.m_pszScriptName = "DevLobbyIsFrozen";
        s_bind_15.m_pszFunction = "DevLobbyIsFrozen";
        s_bind_15.m_ParamVec.m_Size = 0;
        s_bind_15.m_pAdapter = (void*)&w10m_ad_16_1407ad660;
        s_bind_15.m_pParamTypes = nullptr;
        s_bind_15.m_nParamCount = 0;
        s_bind_15.m_bIsStatic = 0;
        s_bind_15.m_pszReturnType = nullptr;
        s_bind_15.m_pszArgTypes = nullptr;
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_nReturnType = 6;
        w10m_reg_func(vm, &s_bind_15, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_16;
        s_bind_16.m_pszDescription = "";
        s_bind_16.m_pszScriptName = "GetGamemodeVarOrUseValue";
        s_bind_16.m_pszFunction = "GetGamemodeVarOrUseValue";
        s_bind_16.m_ParamVec.m_Size = 0;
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
        s_bind_16.m_pAdapter = (void*)&w10m_ad_17_140bc8080;
        w10m_reg_func(vm, &s_bind_16, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_17;
        s_bind_17.m_ParamVec.m_Size = 0;
        s_bind_17.m_pszDescription = "Returns the total number of playlists";
        s_bind_17.m_pParamTypes = nullptr;
        s_bind_17.m_pszScriptName = "GetPlaylistCount";
        s_bind_17.m_pszFunction = "GetPlaylistCount";
        s_bind_17.m_nParamCount = 0;
        s_bind_17.m_pAdapter = (void*)&w10m_ad_18_140bc7fe0;
        s_bind_17.m_bIsStatic = 0;
        s_bind_17.m_pszReturnType = nullptr;
        s_bind_17.m_pszArgTypes = nullptr;
        s_bind_17.m_nFlags = 0;
        s_bind_17.m_nReturnType = 5;
        w10m_reg_func(vm, &s_bind_17, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_18;
        s_bind_18.m_ParamVec.m_Size = 0;
        s_bind_18.m_pszDescription = "Gets the name of the playlist, by index";
        s_bind_18.m_pParamTypes = nullptr;
        s_bind_18.m_pszScriptName = "GetPlaylistName";
        s_bind_18.m_pszFunction = "GetPlaylistName";
        s_bind_18.m_nParamCount = 0;
        s_bind_18.m_bIsStatic = 0;
        s_bind_18.m_pszReturnType = nullptr;
        s_bind_18.m_pszArgTypes = nullptr;
        s_bind_18.m_nFlags = 0;
        s_bind_18.m_nReturnType = 42;
        s_bind_18.m_ParamVec.SetCount(1);
        s_bind_18.m_ParamVec.AddToTail(5);
        s_bind_18.m_pAdapter = (void*)&w10m_ad_19_140bc7f60;
        w10m_reg_func(vm, &s_bind_18, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_19;
        s_bind_19.m_ParamVec.m_Size = 0;
        s_bind_19.m_pszDescription = "Get the original value of a variable from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_19.m_pParamTypes = nullptr;
        s_bind_19.m_pszScriptName = "GetPlaylistVarOrUseValueOriginal";
        s_bind_19.m_pszFunction = "GetPlaylistVarOrUseValueOriginal";
        s_bind_19.m_nParamCount = 0;
        s_bind_19.m_bIsStatic = 0;
        s_bind_19.m_pszReturnType = nullptr;
        s_bind_19.m_pszArgTypes = nullptr;
        s_bind_19.m_nFlags = 0;
        s_bind_19.m_nReturnType = 34;
        s_bind_19.m_ParamVec.SetCount(3);
        s_bind_19.m_ParamVec.AddToTail(34);
        s_bind_19.m_ParamVec.AddToTail(34);
        s_bind_19.m_ParamVec.AddToTail(34);
        s_bind_19.m_pAdapter = (void*)&w10m_ad_20_140bc7ed0;
        w10m_reg_func(vm, &s_bind_19, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_20;
        s_bind_20.m_ParamVec.m_Size = 0;
        s_bind_20.m_pszDescription = "Get the name of the current playlist";
        s_bind_20.m_pParamTypes = nullptr;
        s_bind_20.m_pszScriptName = "GetCurrentPlaylistName";
        s_bind_20.m_pszFunction = "GetCurrentPlaylistName";
        s_bind_20.m_nParamCount = 0;
        s_bind_20.m_pAdapter = (void*)&w10m_ad_21_140bc7e70;
        s_bind_20.m_bIsStatic = 0;
        s_bind_20.m_pszReturnType = nullptr;
        s_bind_20.m_pszArgTypes = nullptr;
        s_bind_20.m_nFlags = 0;
        s_bind_20.m_nReturnType = 34;
        w10m_reg_func(vm, &s_bind_20, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_21;
        s_bind_21.m_ParamVec.m_Size = 0;
        s_bind_21.m_pszDescription = "Get the original value of a variable from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_21.m_pParamTypes = nullptr;
        s_bind_21.m_pszScriptName = "GetCurrentPlaylistVarOrUseValueOriginal";
        s_bind_21.m_pszFunction = "GetCurrentPlaylistVarOrUseValueOriginal";
        s_bind_21.m_nParamCount = 0;
        s_bind_21.m_bIsStatic = 0;
        s_bind_21.m_pszReturnType = nullptr;
        s_bind_21.m_pszArgTypes = nullptr;
        s_bind_21.m_nFlags = 0;
        s_bind_21.m_nReturnType = 34;
        s_bind_21.m_ParamVec.SetCount(2);
        s_bind_21.m_ParamVec.AddToTail(34);
        s_bind_21.m_ParamVec.AddToTail(34);
        s_bind_21.m_pAdapter = (void*)&w10m_ad_22_140bc7de0;
        w10m_reg_func(vm, &s_bind_21, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_22;
        s_bind_22.m_ParamVec.m_Size = 0;
        s_bind_22.m_pszDescription = "Get the value of a string from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_22.m_pParamTypes = nullptr;
        s_bind_22.m_pszScriptName = "GetPlaylistVarString";
        s_bind_22.m_pszFunction = "GetPlaylistVarString";
        s_bind_22.m_nParamCount = 0;
        s_bind_22.m_bIsStatic = 0;
        s_bind_22.m_pszReturnType = nullptr;
        s_bind_22.m_pszArgTypes = nullptr;
        s_bind_22.m_nFlags = 0;
        s_bind_22.m_nReturnType = 34;
        s_bind_22.m_ParamVec.SetCount(3);
        s_bind_22.m_ParamVec.AddToTail(34);
        s_bind_22.m_ParamVec.AddToTail(34);
        s_bind_22.m_ParamVec.AddToTail(34);
        s_bind_22.m_pAdapter = (void*)&w10m_ad_23_140bc7d50;
        w10m_reg_func(vm, &s_bind_22, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_23;
        s_bind_23.m_ParamVec.m_Size = 0;
        s_bind_23.m_pszDescription = "Get the value of a bool from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_23.m_pParamTypes = nullptr;
        s_bind_23.m_pszScriptName = "GetPlaylistVarBool";
        s_bind_23.m_pszFunction = "GetPlaylistVarBool";
        s_bind_23.m_nParamCount = 0;
        s_bind_23.m_bIsStatic = 0;
        s_bind_23.m_pszReturnType = nullptr;
        s_bind_23.m_pszArgTypes = nullptr;
        s_bind_23.m_nFlags = 0;
        s_bind_23.m_nReturnType = 6;
        s_bind_23.m_ParamVec.SetCount(3);
        s_bind_23.m_ParamVec.AddToTail(34);
        s_bind_23.m_ParamVec.AddToTail(34);
        s_bind_23.m_ParamVec.AddToTail(6);
        s_bind_23.m_pAdapter = (void*)&w10m_ad_24_140bc7ce0;
        w10m_reg_func(vm, &s_bind_23, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_24;
        s_bind_24.m_ParamVec.m_Size = 0;
        s_bind_24.m_pszDescription = "Get the value of an integer from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_24.m_pParamTypes = nullptr;
        s_bind_24.m_pszScriptName = "GetPlaylistVarInt";
        s_bind_24.m_pszFunction = "GetPlaylistVarInt";
        s_bind_24.m_nParamCount = 0;
        s_bind_24.m_bIsStatic = 0;
        s_bind_24.m_pszReturnType = nullptr;
        s_bind_24.m_pszArgTypes = nullptr;
        s_bind_24.m_nFlags = 0;
        s_bind_24.m_nReturnType = 5;
        s_bind_24.m_ParamVec.SetCount(3);
        s_bind_24.m_ParamVec.AddToTail(34);
        s_bind_24.m_ParamVec.AddToTail(34);
        s_bind_24.m_ParamVec.AddToTail(5);
        s_bind_24.m_pAdapter = (void*)&w10m_ad_25_140bc7c20;
        w10m_reg_func(vm, &s_bind_24, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_25;
        s_bind_25.m_ParamVec.m_Size = 0;
        s_bind_25.m_pszDescription = "Get the value of a float from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_25.m_pParamTypes = nullptr;
        s_bind_25.m_pszScriptName = "GetPlaylistVarFloat";
        s_bind_25.m_pszFunction = "GetPlaylistVarFloat";
        s_bind_25.m_nParamCount = 0;
        s_bind_25.m_bIsStatic = 0;
        s_bind_25.m_pszReturnType = nullptr;
        s_bind_25.m_pszArgTypes = nullptr;
        s_bind_25.m_nFlags = 0;
        s_bind_25.m_nReturnType = 1;
        s_bind_25.m_ParamVec.SetCount(3);
        s_bind_25.m_ParamVec.AddToTail(34);
        s_bind_25.m_ParamVec.AddToTail(34);
        s_bind_25.m_ParamVec.AddToTail(1);
        s_bind_25.m_pAdapter = (void*)&w10m_ad_26_140bc7b60;
        w10m_reg_func(vm, &s_bind_25, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_26;
        s_bind_26.m_ParamVec.m_Size = 0;
        s_bind_26.m_pszDescription = "Get the value of a string from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_26.m_pParamTypes = nullptr;
        s_bind_26.m_pszScriptName = "GetCurrentPlaylistVarString";
        s_bind_26.m_pszFunction = "GetCurrentPlaylistVarString";
        s_bind_26.m_nParamCount = 0;
        s_bind_26.m_bIsStatic = 0;
        s_bind_26.m_pszReturnType = nullptr;
        s_bind_26.m_pszArgTypes = nullptr;
        s_bind_26.m_nFlags = 0;
        s_bind_26.m_nReturnType = 34;
        s_bind_26.m_ParamVec.SetCount(2);
        s_bind_26.m_ParamVec.AddToTail(34);
        s_bind_26.m_ParamVec.AddToTail(34);
        s_bind_26.m_pAdapter = (void*)&w10m_ad_27_140bc7ad0;
        w10m_reg_func(vm, &s_bind_26, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_27;
        s_bind_27.m_ParamVec.m_Size = 0;
        s_bind_27.m_pszDescription = "Get the value of a bool from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_27.m_pParamTypes = nullptr;
        s_bind_27.m_pszScriptName = "GetCurrentPlaylistVarBool";
        s_bind_27.m_pszFunction = "GetCurrentPlaylistVarBool";
        s_bind_27.m_nParamCount = 0;
        s_bind_27.m_bIsStatic = 0;
        s_bind_27.m_pszReturnType = nullptr;
        s_bind_27.m_pszArgTypes = nullptr;
        s_bind_27.m_nFlags = 0;
        s_bind_27.m_nReturnType = 6;
        s_bind_27.m_ParamVec.SetCount(2);
        s_bind_27.m_ParamVec.AddToTail(34);
        s_bind_27.m_ParamVec.AddToTail(6);
        s_bind_27.m_pAdapter = (void*)&w10m_ad_28_140bc7a70;
        w10m_reg_func(vm, &s_bind_27, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_28;
        s_bind_28.m_ParamVec.m_Size = 0;
        s_bind_28.m_pszDescription = "Get the value of an integer from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_28.m_pParamTypes = nullptr;
        s_bind_28.m_pszScriptName = "GetCurrentPlaylistVarInt";
        s_bind_28.m_pszFunction = "GetCurrentPlaylistVarInt";
        s_bind_28.m_nParamCount = 0;
        s_bind_28.m_bIsStatic = 0;
        s_bind_28.m_pszReturnType = nullptr;
        s_bind_28.m_pszArgTypes = nullptr;
        s_bind_28.m_nFlags = 0;
        s_bind_28.m_nReturnType = 5;
        s_bind_28.m_ParamVec.SetCount(2);
        s_bind_28.m_ParamVec.AddToTail(34);
        s_bind_28.m_ParamVec.AddToTail(5);
        s_bind_28.m_pAdapter = (void*)&w10m_ad_29_140bc79c0;
        w10m_reg_func(vm, &s_bind_28, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_29;
        s_bind_29.m_ParamVec.m_Size = 0;
        s_bind_29.m_pszDescription = "Get the value of a float from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_29.m_pParamTypes = nullptr;
        s_bind_29.m_pszScriptName = "GetCurrentPlaylistVarFloat";
        s_bind_29.m_pszFunction = "GetCurrentPlaylistVarFloat";
        s_bind_29.m_nParamCount = 0;
        s_bind_29.m_bIsStatic = 0;
        s_bind_29.m_pszReturnType = nullptr;
        s_bind_29.m_pszArgTypes = nullptr;
        s_bind_29.m_nFlags = 0;
        s_bind_29.m_nReturnType = 1;
        s_bind_29.m_ParamVec.SetCount(2);
        s_bind_29.m_ParamVec.AddToTail(34);
        s_bind_29.m_ParamVec.AddToTail(1);
        s_bind_29.m_pAdapter = (void*)&w10m_ad_30_140bc7900;
        w10m_reg_func(vm, &s_bind_29, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_30;
        s_bind_30.m_ParamVec.m_Size = 0;
        s_bind_30.m_pszDescription = "Gets the max players for the specified playlist";
        s_bind_30.m_pParamTypes = nullptr;
        s_bind_30.m_pszScriptName = "GetMaxPlayersForPlaylistName";
        s_bind_30.m_pszFunction = "GetMaxPlayersForPlaylistName";
        s_bind_30.m_nParamCount = 0;
        s_bind_30.m_bIsStatic = 0;
        s_bind_30.m_pszReturnType = nullptr;
        s_bind_30.m_pszArgTypes = nullptr;
        s_bind_30.m_nFlags = 0;
        s_bind_30.m_nReturnType = 5;
        s_bind_30.m_ParamVec.SetCount(1);
        s_bind_30.m_ParamVec.AddToTail(34);
        s_bind_30.m_pAdapter = (void*)&w10m_ad_31_140bc7850;
        w10m_reg_func(vm, &s_bind_30, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_31;
        s_bind_31.m_ParamVec.m_Size = 0;
        s_bind_31.m_pszDescription = "Gets the max teams for the specified playlist";
        s_bind_31.m_pParamTypes = nullptr;
        s_bind_31.m_pszScriptName = "GetMaxTeamsForPlaylistName";
        s_bind_31.m_pszFunction = "GetMaxTeamsForPlaylistName";
        s_bind_31.m_nParamCount = 0;
        s_bind_31.m_bIsStatic = 0;
        s_bind_31.m_pszReturnType = nullptr;
        s_bind_31.m_pszArgTypes = nullptr;
        s_bind_31.m_nFlags = 0;
        s_bind_31.m_nReturnType = 5;
        s_bind_31.m_ParamVec.SetCount(1);
        s_bind_31.m_ParamVec.AddToTail(34);
        s_bind_31.m_pAdapter = (void*)&w10m_ad_32_140bc77a0;
        w10m_reg_func(vm, &s_bind_31, 0, false, false);
    }
}
