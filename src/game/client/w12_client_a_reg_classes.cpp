// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ClientClassScriptReg
{

struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
extern "C" void ParamVec_Init_140317430(void* vec, s64 cap);
extern "C" void ParamVec_Grow_1401e9c50(void* vec, s64 num);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct ParamTypeVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE void SetCount(s64 n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(s64 n);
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

void ParamTypeVec::Reserve(s64 n) { ParamVec_Init_140317430(this, n); }
void ParamTypeVec::Grow(s64 num) { ParamVec_Grow_1401e9c50(this, num); }

struct ScriptFuncBinding
{
    const char*  m_pszScriptName;
    const char*  m_pszFunction;
    const char*  m_pszDescription;
    const char*  m_pszReturnType;
    const char*  m_pszArgTypes;
    u8           m_b28;
    u8           m_bIsStatic;
    u8           pad_2a[2];
    s32          m_nFlags;
    const char*  m_pParamTypes;
    s32          m_nParamCount;
    s32          m_nReturnType;
    ParamTypeVec m_ParamVec;
    void*        m_pAdapter;

    FORCEINLINE ScriptFuncBinding()
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};

} // namespace ClientClassScriptReg

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ClientClassScriptReg
{

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity(nAllocationRequested);
        m_nSize += num;
    }

    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector(1);
        new (&m_pMemory[idx]) T();
        return idx;
    }
};

struct ScriptClassDesc
{
    const char*                   m_pszScriptName;
    const char*                   m_pszClassName;
    const char*                   m_pszDescription;
    ScriptClassDesc*              m_pBaseClass;
    CUtlVector<ScriptFuncBinding> m_Functions;
    CUtlVector<ScriptFuncBinding> m_ManualFunctions;
    u8                            m_pad60[0x10];
    void*                         m_pNext;
};

extern "C" bool g_reg_16A292860;
extern "C" bool g_reg_16A2A97DC;
extern "C" ScriptClassDesc g_class_141F1F350;
extern "C" ScriptClassDesc g_class_141F29760;
extern "C" ScriptClassDesc g_base_141F257B0;
extern "C" ScriptClassDesc g_base_141F2E810;
extern "C" void Adapter_14069CB80();
extern "C" void Adapter_1406A5F50();
extern "C" void Adapter_1406A5FB0();

} // namespace ClientClassScriptReg
using namespace ClientClassScriptReg;

// @decomp va=0x140694aa0 symbol=Script_Register_C_DynamicProp_ClassFuncs status=cleaned name=Script_Register_C_DynamicProp_ClassFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Register_C_DynamicProp_ClassFuncs()
{
    if (g_reg_16A2A97DC)
        return;
    g_reg_16A2A97DC = true;
    g_class_141F1F350.m_pszDescription = "Dynamic Prop";
    g_class_141F1F350.m_pszScriptName = "C_DynamicProp";
    g_class_141F1F350.m_pszClassName = "C_DynamicProp";
    g_class_141F1F350.m_pBaseClass = &g_base_141F2E810;
    g_class_141F1F350.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = g_class_141F1F350.m_Functions.m_pMemory[g_class_141F1F350.m_Functions.AddToTail()];
        b.m_pszDescription = "Sets the entity used for weapon hand IK";
        b.m_pszScriptName = "SetIKWeapon";
        b.m_pszFunction = "Script_SetIKWeapon";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&Adapter_14069CB80;
    }
}

// @decomp va=0x140640130 symbol=Script_Register_C_NPC_SentryTurret_ClassFuncs status=cleaned name=Script_Register_C_NPC_SentryTurret_ClassFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Register_C_NPC_SentryTurret_ClassFuncs()
{
    if (g_reg_16A292860)
        return;
    g_reg_16A292860 = true;
    g_class_141F29760.m_pszDescription = "Turret";
    g_class_141F29760.m_pszScriptName = "C_NPC_SentryTurret";
    g_class_141F29760.m_pszClassName = "C_NPC_SentryTurret";
    g_class_141F29760.m_pBaseClass = &g_base_141F257B0;
    g_class_141F29760.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = g_class_141F29760.m_Functions.m_pMemory[g_class_141F29760.m_Functions.AddToTail()];
        b.m_pszDescription = "Gets the turret's current state. Enum values under TURRET_***";
        b.m_pszScriptName = "GetTurretState";
        b.m_pszFunction = "GetTurretState";
        b.m_pAdapter = (void*)&Adapter_1406A5FB0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = g_class_141F29760.m_Functions.m_pMemory[g_class_141F29760.m_Functions.AddToTail()];
        b.m_pszDescription = "Gets the turret's control panel set on the server";
        b.m_pszScriptName = "GetControlPanel";
        b.m_pszFunction = "GetControlPanel";
        b.m_pAdapter = (void*)&Adapter_1406A5F50;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
    }
}
