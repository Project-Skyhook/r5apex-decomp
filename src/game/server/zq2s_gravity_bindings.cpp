// Server world: registers the CTriggerPointGravity entity script class description.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ServerClass_CTriggerPointGravity
{

static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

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
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void EnsureCapacity_140317430(void* vec, s64 cap);
extern "C" void UtlMem4_Grow(void* vec, s64 num);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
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

inline void ParamTypeVec::Reserve(s64 n) { EnsureCapacity_140317430(this, n); }
inline void ParamTypeVec::Grow(s64 num) { UtlMem4_Grow(this, num); }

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

} // namespace ServerClass_CTriggerPointGravity

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ServerClass_CTriggerPointGravity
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
        T* memory = m_pMemory;
        new (&memory[idx]) T();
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

extern "C" void SQ_InsertHashPair(u64, ScriptClassDesc*);
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" ScriptClassDesc g_Class_1427BC680;
extern "C" ScriptClassDesc g_Class_1427BC700;
extern "C" bool g_Registered_16A334278;
extern "C" void Method_140E65D80();
}
using namespace ServerClass_CTriggerPointGravity;

// @decomp va=0x140e35b20 symbol=Register_CTriggerPointGravity_140E35B20 status=cleaned name=sub_140e35b20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CTriggerPointGravity_140E35B20()
{
    bool& initialized = g_Registered_16A334278;
    ScriptClassDesc& desc = g_Class_1427BC700;
    ScriptClassDesc& parent = g_Class_1427BC680;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = "CTriggerPointGravity";
    const char* description = "TriggerPointGravity";
    if (initialized)
        return;
    initialized = true;
    desc.m_pszDescription = description;
    desc.m_pszScriptName = className;
    desc.m_pszClassName = className;
    desc.m_pBaseClass = &parent;
    desc.m_pNext = next;

    {
        u64 hash = 0;
        for (const char* p = className; *p; ++p)
        {
            hash += *p;
            hash += hash << 10;
            hash ^= hash >> 6;
        }
        SQ_InsertHashPair(hash, &desc);
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Set gravity parameters. (pull inner radius, pull outer radius, reduce speed inner radius, reduce speed outer radius, pull accel, pull speed)";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "SetParams";
        b.m_pszFunction = "SetParams";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 6);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Method_140E65D80;
    }

}
