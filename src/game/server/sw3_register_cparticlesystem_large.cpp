// Server c particle system registration.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ServerClass_CParticleSystem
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

inline void ParamTypeVec::Reserve(s64 n) { ParamVec_Init_140317430(this, n); }
inline void ParamTypeVec::Grow(s64 num) { ParamVec_Grow_1401e9c50(this, num); }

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

} // namespace ServerClass_CParticleSystem

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ServerClass_CParticleSystem
{

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool growFirst>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (growFirst)
                _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
            else
            {
                s64 base = nNewSize - 1;
                _addcarry_u64(0, base - _mm_cvtsi128_si64(_mm_cvtsi64_si128(base)) % nGrowSize, nGrowSize, &result);
            }
            nAllocationCount = result;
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

    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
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

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(nAllocationRequested);
        m_nSize += num;
    }

    template<bool growFirst>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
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

extern "C" void RegisterDescriptor_1410987F0(u64, ScriptClassDesc*);
extern "C" bool g_Registered_16A32DDE0;
extern "C" ScriptClassDesc g_Class_14241EDA0;
extern "C" ScriptClassDesc g_Base_1423A29D0;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" void Adapter_140D86730();
extern "C" void Adapter_140D866E0();
extern "C" void Adapter_140D86690();
extern "C" void Adapter_140D86630();
extern "C" void Adapter_140D865A0();
}
using namespace ServerClass_CParticleSystem;

// @decomp va=0x140d73240 symbol=Register_CParticleSystem status=cleaned name=Register_CParticleSystem subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CParticleSystem()
{
    if (g_Registered_16A32DDE0)
        return;
    g_Registered_16A32DDE0 = true;
    ScriptClassDesc& desc = g_Class_14241EDA0;
    desc.m_pszDescription = "Particle System";
    desc.m_pszScriptName = "CParticleSystem";
    desc.m_pszClassName = "CParticleSystem";
    desc.m_pBaseClass = &g_Base_1423A29D0;
    desc.m_pNext = &g_Next_1423A31D8;

    u64 hash = 0;
    for (const char* p = "CParticleSystem"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Prevent the fx to be re-created on restore";
        b.m_pszScriptName = "DoNotCreateFXOnRestore";
        b.m_pszFunction = "ScriptDoNotCreateFXOnRestore";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_140D86730;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Set this entity to render always";
        b.m_pszScriptName = "FXEnableRenderAlways";
        b.m_pszFunction = "ScriptEnableRenderAlways";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_140D866E0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Set this entity to not render always";
        b.m_pszScriptName = "FXDisableRenderAlways";
        b.m_pszFunction = "ScriptDisableRenderAlways";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_140D86690;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Determines how the effect will end if you destroy the entity. Options are: \"normal\" (stops emission); \"destroyImmediately\" (stops emission and kills existing particles immediately); \"playEndcap\" (stops emission and play endcap). (default is \"playEndcap\".)";
        b.m_pszScriptName = "SetStopType";
        b.m_pszFunction = "SetStopType";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Adapter_140D86630;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Assign the given ent to the given control point index.";
        b.m_pszScriptName = "SetControlPointEnt";
        b.m_pszFunction = "ScriptSetControlPointEnt";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&Adapter_140D865A0;
    }
}
