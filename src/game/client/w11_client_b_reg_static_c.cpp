// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <emmintrin.h>

namespace ClientStaticScriptRegC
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
        s64 elem = m_Size;
        s64 num = (s64)(m_Size + 1) - m_nCapacity;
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

} // namespace ClientStaticScriptRegC

using namespace ClientStaticScriptRegC;

extern "C"
{
    extern void* g_W11RegStaticC_VM_14D4D9700;
    void UtlMem_Init(ParamVec* v, int nGrow, s64 nInit);
    void ScriptVec_Reserve(ParamVec* v, int n);
    void ScriptVec_Grow(ParamVec* v, s64 num);
    void Script_RegisterFunc(void* vm, void* b, u32 r8, bool r9, bool bFlag);
    void Adapter_ScriptMover_UseNewTrain();
    void Adapter_CreateClientsideScriptMover();
    void ClientAdapter_Unused_1408FE670();
}

void ParamVec::Reserve(int n) { ScriptVec_Reserve(this, n); }
void ParamVec::Grow(s64 num) { ScriptVec_Grow(this, num); }

ScriptFuncBindingDyn::ScriptFuncBindingDyn()
{
    UtlMem_Init(&m_ParamVec, 0, 0);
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

// @decomp va=0x140893c30 symbol=RegisterClientScriptFuncs_140893C30 status=cleaned name=RegisterClientScriptFuncs_893C30 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_140893C30(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 6;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "ScriptMover_UseNewTrain";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "ScriptMover_UseNewTrain_Client";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&Adapter_ScriptMover_UseNewTrain;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Spawns a client-side script-mover entity.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszReturnType = "entity";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszArgTypes = "asset modelName, vector pos, vector angles";
        s_bind_1.m_pszScriptName = "CreateClientsideScriptMover";
        s_bind_1.m_pszFunction = "Script_CreateClientsideScriptMover";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 13;
        s_bind_1.m_ParamVec.SetCount(3);
        s_bind_1.m_ParamVec.AddToTail(34);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_ParamVec.AddToTail(3);
        s_bind_1.m_pAdapter = (void*)&Adapter_CreateClientsideScriptMover;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
    }
}

