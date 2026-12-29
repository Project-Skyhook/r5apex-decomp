// Server world: registers the CScriptProp entity script class description.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ServerClass_CScriptProp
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

} // namespace ServerClass_CScriptProp

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ServerClass_CScriptProp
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
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" ScriptClassDesc g_Class_1427BC280;
extern "C" ScriptClassDesc g_Class_1427BC300;
extern "C" bool g_Registered_16A3333B0;
extern "C" void Method_140E69390();
extern "C" void Method_140E69330();
extern "C" void Method_140E692C0();
extern "C" void Method_140E69210();
extern "C" void Method_140E691A0();
extern "C" void Method_140E690F0();
}
using namespace ServerClass_CScriptProp;

// @decomp va=0x140dfa720 symbol=Register_CScriptProp_140DFA720 status=cleaned name=sub_140dfa720 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CScriptProp_140DFA720()
{
    bool& initialized = g_Registered_16A3333B0;
    ScriptClassDesc& desc = g_Class_1427BC300;
    ScriptClassDesc& parent = g_Class_1427BC280;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = "CScriptProp";
    const char* description = "Script Prop";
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
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "SetArmorType";
        b.m_pszFunction = "SetArmorType";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Method_140E69390;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "Set custom footstep type to use";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "SetFootstepType";
        b.m_pszFunction = "SetFootstepType";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Method_140E69330;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "int flags";
        b.m_pszScriptName = "SetScriptPropFlags";
        b.m_pszFunction = "Script_SetScriptPropFlags";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Method_140E692C0;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<false>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetScriptPropFlags";
        b.m_pszFunction = "Script_GetScriptPropFlags";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Method_140E69210;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "Sets the type of custom smart ammo target this is";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "SetSmartAmmoLockType";
        b.m_pszFunction = "Script_SetSmartAmmoLockType";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        int elem = b.m_ParamVec.m_Size;
        s64 num = (s64)(b.m_ParamVec.m_Size + 1) - b.m_ParamVec.m_nCapacity;
        if (num > 0) UtlMem4_Grow(&b.m_ParamVec, num);
        b.m_ParamVec.m_Size++;
        b.m_ParamVec.m_pMemory[elem] = 5;
        b.m_pAdapter = (void*)&Method_140E691A0;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<false>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "Gets the type of custom smart ammo target this is";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetSmartAmmoLockType";
        b.m_pszFunction = "Script_GetSmartAmmoLockType";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Method_140E690F0;
    }

}
