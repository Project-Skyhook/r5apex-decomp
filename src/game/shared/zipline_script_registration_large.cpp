// @decomp-flags /GA
// @decomp-remove-flags /GT
// Squirrel class registration for C_Zipline client script methods.
#include "tier0/platform.h"

namespace CombatRegistration_140A0BCF0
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

};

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

} // namespace CombatRegistration_140A0BCF0

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace CombatRegistration_140A0BCF0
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

    template<bool growByCount>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            {
            if (growByCount)
                EnsureCapacity(m_nAllocCount + (nAllocationRequested - m_nAllocCount));
            else
                EnsureCapacity(nAllocationRequested);
        }
        m_nSize += num;
    }

    template<bool growByCount>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector<growByCount>(1);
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

extern "C" ScriptClassDesc g_Parent_141F30CF0;
extern "C" ScriptClassDesc g_Class_142341E50;
extern "C" bool g_Registered_16A2FB4DC;
extern "C" void Zipline_DetachEnd_140A1BA70();
extern "C" void Zipline_IsEnabled_140A1BA10();
extern "C" void Zipline_IsEndDetached_140A1B9B0();
extern "C" void Zipline_IsVertical_140A1B950();

}

using namespace CombatRegistration_140A0BCF0;

// @decomp va=0x140a0bcf0 symbol=Zipline_RegisterClass_140A0BCF0 status=cleaned name=Zipline_RegisterClass_140A0BCF0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Zipline_RegisterClass_140A0BCF0()
{
    if (g_Registered_16A2FB4DC)
        return;

    g_Registered_16A2FB4DC = true;
    auto& desc = g_Class_142341E50;
    desc.m_pszDescription = "";
    desc.m_pszScriptName = "C_Zipline";
    desc.m_pszClassName = "C_Zipline";
    desc.m_pBaseClass = &g_Parent_141F30CF0;
    desc.m_pNext = nullptr;

    {
        auto& binding = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        binding.m_pszDescription = "Detach the end of the zipline (so it becomes a vine)";
        binding.m_pszScriptName = "Zipline_DetachEnd";
        binding.m_pszFunction = "Zipline_DetachEnd";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_pAdapter = reinterpret_cast<void*>(Zipline_DetachEnd_140A1BA70);
        binding.m_nReturnType = 0;
    }
    {
        auto& binding = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        binding.m_pszDescription = "Whether the zipline is usable";
        binding.m_pszScriptName = "Zipline_IsEnabled";
        binding.m_pszFunction = "Zipline_IsEnabled";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_pAdapter = reinterpret_cast<void*>(Zipline_IsEnabled_140A1BA10);
        binding.m_nReturnType = 6;
    }
    {
        auto& binding = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        binding.m_pszDescription = "Whether the end of the zipline is detached (or will be if used)";
        binding.m_pszScriptName = "Zipline_IsEndDetached";
        binding.m_pszFunction = "Zipline_IsEndDetachedScript";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_pAdapter = reinterpret_cast<void*>(Zipline_IsEndDetached_140A1B9B0);
        binding.m_nReturnType = 6;
    }
    {
        auto& binding = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "Zipline_IsVertical";
        binding.m_pszFunction = "Zipline_IsVertical";
        binding.m_pParamTypes = nullptr;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_pAdapter = reinterpret_cast<void*>(Zipline_IsVertical_140A1B950);
        binding.m_nReturnType = 6;
    }
}
