// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <emmintrin.h>

namespace W10RegDyn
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

struct alignas(16) ScriptFuncBinding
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

    ScriptFuncBinding();
    ~ScriptFuncBinding();
};

struct CSquirrelVM;

} // namespace W10RegDyn

using namespace W10RegDyn;

extern "C"
{
    extern CSquirrelVM* g_pScriptVM;
    void w10a_vec_reserve(ParamVec* v, int n);
    void w10a_vec_grow(ParamVec* v, s64 num);
    void w10a_reg_func(CSquirrelVM* vm, ScriptFuncBinding* b, u32 r8, bool bServerOnly, bool bFlag);
    void w10a_reg_const(CSquirrelVM* vm, const char* name, int val);
    void w10a_call_140bb6af0(CSquirrelVM* vm);
    void w10a_ad_1_140bc76f0();
    void w10a_ad_2_140bc7670();
    void w10a_ad_3_140bc73a0();
    void w10a_ad_4_140bc7300();
    void w10a_ad_5_140bc75c0();
    void w10a_ad_6_140bc7560();
}

void ParamVec::Reserve(int n) { w10a_vec_reserve(this, n); }
void ParamVec::Grow(s64 num) { w10a_vec_grow(this, num); }

ScriptFuncBinding::ScriptFuncBinding()
{
    _mm_store_si128(reinterpret_cast<__m128i*>(&m_ParamVec.m_pMemory), _mm_setzero_si128());
    m_ParamVec.m_nGrowSize = 0;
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

// @decomp va=0x140bb97f0 symbol=RegisterPlaylistOverrideScriptFunctions status=cleaned name=RegisterPlaylistOverrideScriptFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterPlaylistOverrideScriptFunctions()
{
    CSquirrelVM* pVM = g_pScriptVM;
    w10a_call_140bb6af0(pVM);
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszScriptName = "SetPlaylistVarOverride";
        s_bind_0.m_pszDescription = "";
        s_bind_0.m_pszFunction = "SetPlaylistVarOverride";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_nReturnType = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.SetCount(2);
        s_bind_0.m_ParamVec.AddToTail(34);
        s_bind_0.m_ParamVec.AddToTail(34);
        s_bind_0.m_pAdapter = (void*)&w10a_ad_1_140bc76f0;
        w10a_reg_func(pVM, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_pszDescription = "";
        s_bind_1.m_pszScriptName = "ClearPlaylistVarOverrides";
        s_bind_1.m_pszFunction = "ClearPlaylistVarOverrides";
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pAdapter = (void*)&w10a_ad_2_140bc7670;
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_nReturnType = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        w10a_reg_func(pVM, &s_bind_1, 0, false, false);
    }
    w10a_reg_const(pVM, "MATCHVISIBILITY_PRIVATE", 2);
    w10a_reg_const(pVM, "MATCHVISIBILITY_LOCKED", 1);
    w10a_reg_const(pVM, "MATCHVISIBILITY_COUNT", 3);
}

// @decomp va=0x140bba250 symbol=RegisterPlayerLookupScriptFunctions status=cleaned name=RegisterPlayerLookupScriptFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterPlayerLookupScriptFunctions()
{
    CSquirrelVM* pVM = g_pScriptVM;
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Returns 'party' or 'game' lobby type";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "GetLobbyType";
        s_bind_2.m_pszFunction = "GetLobbyType";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pAdapter = (void*)&w10a_ad_3_140bc73a0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 34;
        w10a_reg_func(pVM, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Returns player entity n where n is in [0,maxPlayers-1].";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "GetPlayerByIndex";
        s_bind_3.m_pszFunction = "GetPlayerByIndex";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 13;
        s_bind_3.m_ParamVec.SetCount(1);
        s_bind_3.m_ParamVec.AddToTail(5);
        s_bind_3.m_pAdapter = (void*)&w10a_ad_4_140bc7300;
        w10a_reg_func(pVM, &s_bind_3, 0, false, false);
    }
}
