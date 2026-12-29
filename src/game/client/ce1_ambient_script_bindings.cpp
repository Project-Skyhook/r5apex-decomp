#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: InitC_AmbientGenericScriptDesc.
// ---------------------------------------------------------------------------

namespace Bindings_C_AmbientGeneric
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

} // namespace Bindings_C_AmbientGeneric

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Bindings_C_AmbientGeneric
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

extern "C" void Adapter_1406B13B0();
extern "C" void Adapter_1406B1350();
extern "C" void Adapter_1406B12F0();
extern "C" void Adapter_1406B12A0();
extern "C" void Adapter_1406B1230();
extern "C" void Adapter_1406B11B0();
extern "C" bool g_Registered_16A297FC9;
extern "C" ScriptClassDesc g_AmbientClass_141F29420;
extern "C" ScriptClassDesc g_BaseClass_141F30CF0;
}

using namespace Bindings_C_AmbientGeneric;

// @decomp va=0x1405e3020 symbol=InitC_AmbientGenericScriptDesc status=cleaned name=InitC_AmbientGenericScriptDesc subsys=client_entities
extern "C" DECOMP_NOINLINE void InitC_AmbientGenericScriptDesc()
{
    if (g_Registered_16A297FC9)
        return;
    g_Registered_16A297FC9 = true;
    g_AmbientClass_141F29420.m_pszDescription = "AmbientGeneric";
    g_AmbientClass_141F29420.m_pszScriptName = "C_AmbientGeneric";
    g_AmbientClass_141F29420.m_pszClassName = "C_AmbientGeneric";
    g_AmbientClass_141F29420.m_pBaseClass = &g_BaseClass_141F30CF0;
    g_AmbientClass_141F29420.m_pNext = nullptr;

    {
        ScriptFuncBinding& binding = g_AmbientClass_141F29420.m_Functions.m_pMemory[
            g_AmbientClass_141F29420.m_Functions.AddToTail<true>()];
        binding.m_pszDescription = "Set whether this ambientgeneric is enabled.";
        binding.m_pszScriptName = "SetEnabled";
        binding.m_pszFunction = "SetEnabled";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_nReturnType = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(6);
        binding.m_pAdapter = reinterpret_cast<void*>(&Adapter_1406B13B0);
    }

    {
        ScriptFuncBinding& binding = g_AmbientClass_141F29420.m_Functions.m_pMemory[
            g_AmbientClass_141F29420.m_Functions.AddToTail<true>()];
        binding.m_pszDescription = "Set the sound event name for this ambientgeneric.";
        binding.m_pszScriptName = "SetSoundName";
        binding.m_pszFunction = "ScriptSetSoundName";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_nReturnType = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(34);
        binding.m_pAdapter = reinterpret_cast<void*>(&Adapter_1406B1350);
    }

    {
        ScriptFuncBinding& binding = g_AmbientClass_141F29420.m_Functions.m_pMemory[
            g_AmbientClass_141F29420.m_Functions.AddToTail<true>()];
        binding.m_pszDescription = "Set the endpoints for the line segment along which this ambientgeneric will play.";
        binding.m_pszScriptName = "SetSegmentEndpoints";
        binding.m_pszFunction = "ScriptSetSegmentEndpoints";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_nReturnType = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_ParamVec.SetCount(2);
        binding.m_ParamVec.AddToTail(3);
        binding.m_ParamVec.AddToTail(3);
        binding.m_pAdapter = reinterpret_cast<void*>(&Adapter_1406B12F0);
    }

    {
        ScriptFuncBinding& binding = g_AmbientClass_141F29420.m_Functions.m_pMemory[
            g_AmbientClass_141F29420.m_Functions.AddToTail<false>()];
        binding.m_pszDescription = "Remove the line segment along which this ambientgeneric played.";
        binding.m_pszScriptName = "RemoveSegmentEndpoints";
        binding.m_pszFunction = "ScriptRemoveSegmentEndpoints";
        binding.m_pAdapter = reinterpret_cast<void*>(&Adapter_1406B12A0);
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_nReturnType = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
    }

    {
        ScriptFuncBinding& binding = g_AmbientClass_141F29420.m_Functions.m_pMemory[
            g_AmbientClass_141F29420.m_Functions.AddToTail<true>()];
        binding.m_pszDescription = "Set the radius (in world units) within which this AmbientGeneric should be audible.";
        binding.m_pszScriptName = "SetAudibleRadius";
        binding.m_pszFunction = "ScriptSetRadius";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_nReturnType = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(1);
        binding.m_pAdapter = reinterpret_cast<void*>(&Adapter_1406B1230);
    }

    {
        ScriptFuncBinding& binding = g_AmbientClass_141F29420.m_Functions.m_pMemory[
            g_AmbientClass_141F29420.m_Functions.AddToTail<false>()];
        binding.m_pszDescription = "Set the entity from which this AmbientGeneric derives its CodeValue controller value.";
        binding.m_pszScriptName = "SetSoundCodeControllerEntity";
        binding.m_pszFunction = "ScriptSetSoundCodeControllerEntity";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_nReturnType = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(13);
        binding.m_pAdapter = reinterpret_cast<void*>(&Adapter_1406B11B0);
    }
}
