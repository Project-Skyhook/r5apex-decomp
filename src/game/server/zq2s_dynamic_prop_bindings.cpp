// Server world: registers the CDynamicProp entity script class description.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ServerClass_CDynamicProp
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

    FORCEINLINE ParamTypeVec()
    {
        m_pMemory = nullptr;
        m_nCapacity = 0;
        m_nGrowSize = 0;
        m_Size = 0;
    }

    FORCEINLINE void SetCount(s64 n) { m_nGrowSize = 1; Reserve(n); }
    FORCEINLINE void Reserve(s64 n) { EnsureCapacity_140317430(this, n); }
    FORCEINLINE void Grow(s64 num) { UtlMem4_Grow(this, num); }
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(m_Size + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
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

} // namespace ServerClass_CDynamicProp

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ServerClass_CDynamicProp
{

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool alignRemainder>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            unsigned __int64 result;
            if (alignRemainder)
            {
                nAllocationCount = nGrowSize - (nNewSize - 1) % nGrowSize;
                _addcarry_u64(0, nAllocationCount, nNewSize - 1, &result);
            }
            else
            {
                nAllocationCount = nNewSize - 1;
                nAllocationCount -= nAllocationCount % nGrowSize;
                _addcarry_u64(0, nAllocationCount, nGrowSize, &result);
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

    template<bool alignRemainder>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<alignRemainder>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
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

    template<bool alignRemainder>
    FORCEINLINE u64 AppendAtByteOffset()
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        ++m_nSize;
        u64 offset = u64(idx) * sizeof(T);
        byte* base = (byte*)ByteOffset((u64)m_pMemory);
        new (base + offset) T();
        return offset;
    }

    template<bool alignRemainder>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        T* location = &m_pMemory[idx];
        ++m_nSize;
        new (location) T();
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
extern "C" ScriptClassDesc g_Class_1427BC280;
extern "C" ScriptClassDesc g_Class_1423A2C40;
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" bool g_Registered_16A342C08;
extern "C" void Method_140E5CE60();
extern "C" void Method_140E69C10();
extern "C" void Method_140E69C60();
extern "C" void Method_140E69CB0();
extern "C" void Method_140E69D00();
extern "C" void Method_140E69D60();
}
using namespace ServerClass_CDynamicProp;

// @decomp va=0x140df3ef0 symbol=Register_CDynamicProp_140DF3EF0 status=cleaned name=Register_CDynamicProp subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CDynamicProp_140DF3EF0()
{
    bool& initialized = g_Registered_16A342C08;
    ScriptClassDesc& desc = g_Class_1427BC280;
    ScriptClassDesc& parent = g_Class_1423A2C40;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = "CDynamicProp";
    const char* description = "Prop dynamic";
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
        ScriptFuncBinding& b = desc.m_ManualFunctions.m_pMemory[desc.m_ManualFunctions.AddToTail<false>()];
        b.m_pszDescription = "Gets an array of all of this prop's bone followers";
        b.m_pszReturnType = "array< entity >";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetBoneFollowers";
        b.m_pszFunction = "GetBoneFollowers";
        b.m_b28 = 0;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Method_140E5CE60;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<false>();
        byte* base = (byte*)(u64)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);

        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetBoneFollowerForBone";
        b.m_pszFunction = "GetBoneFollowerForBone";
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Method_140E69D60;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<false>();
        byte* base = (byte*)(u64)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);

        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "SetBoneFollowersSolid";
        b.m_pszFunction = "SetBoneFollowersSolid";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&Method_140E69D00;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)ByteOffset((u64)desc.m_Functions.m_pMemory);
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);

        b.m_pszDescription = "Remove ourselves if we move more than one unit from our current position";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "RemoveOnMovement";
        b.m_pszFunction = "RemoveOnMovement";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_140E69CB0;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)ByteOffset((u64)desc.m_Functions.m_pMemory);
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);

        b.m_pszDescription = "Lets the prop be highlighted by threat scopes";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "EnablePropScopeHighlight";
        b.m_pszFunction = "EnablePropScopeHighlight";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_140E69C60;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)ByteOffset((u64)desc.m_Functions.m_pMemory);
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);

        b.m_pszDescription = "Disables the threat scope highlight on a prop";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "DisablePropScopeHighlight";
        b.m_pszFunction = "DisablePropScopeHighlight";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_140E69C10;
    }
}
