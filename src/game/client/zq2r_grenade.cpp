#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ClientGrenade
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

    FORCEINLINE ParamTypeVec()
    {
        m_pMemory = nullptr;
        m_nCapacity = 0;
        m_nGrowSize = 0;
        m_Size = 0;
    }

    FORCEINLINE void SetCount(s64 n) { m_nGrowSize = 1; Reserve(n); }
    FORCEINLINE void Reserve(s64 n) { ParamVec_Init_140317430(this, n); }
    FORCEINLINE void Grow(s64 num) { ParamVec_Grow_1401e9c50(this, num); }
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

} // namespace ClientGrenade

#include <new>

namespace ClientGrenade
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
    FORCEINLINE T& AppendIndexed()
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        ++m_nSize;
        s64 offset = s64(idx) * sizeof(T);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &storage);
        new (reinterpret_cast<byte*>(storage) + offset) T();
        u64 currentStorage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &currentStorage);
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(currentStorage) + offset);
    }

    template<bool alignRemainder, bool useOffset = false>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        void* location;
        if (useOffset)
        {
            T* ptr = m_pMemory;
            u64 off = (u64)idx * sizeof(T);
            location = (void*)((s64)ptr + off);
        }
        else
            location = &m_pMemory[idx];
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

extern "C" ScriptClassDesc g_Class_1422E5050;
extern "C" ScriptClassDesc g_Class_14233B4B0;
extern "C" bool g_Registered_16A2D6E5C;

extern "C" int Append_140697E40(ScriptFuncBinding**);
extern "C" void Method_14084A450();
extern "C" void Method_14084A3F0();
extern "C" void Method_14084A390();
extern "C" void Method_14084A330();
extern "C" void Method_14084A280();
extern "C" void Method_14084A1D0();
extern "C" void Method_14084A110();
extern "C" void Method_14084A060();
extern "C" void Method_140849FB0();
extern "C" void Method_140849F60();
extern "C" void Method_140849F00();
extern "C" void Method_140849EA0();
extern "C" void Method_140849E20();
}
using namespace ClientGrenade;

// @decomp va=0x1407ddf00 symbol=Register_C_BaseGrenade_1407DDF00 status=cleaned name=Register_C_BaseGrenade_1407DDF00 subsys=animation
extern "C" DECOMP_NOINLINE void Register_C_BaseGrenade_1407DDF00()
{
    bool& initialized = g_Registered_16A2D6E5C;
    ScriptClassDesc& desc = g_Class_1422E5050;
    ScriptClassDesc& parent = g_Class_14233B4B0;
    ScriptClassDesc* next = nullptr;
    const char* className = "C_BaseGrenade";
    const char* description = "CBaseGrenade client class";
    if (initialized)
        return;
    initialized = true;
    desc.m_pszDescription = description;
    desc.m_pszScriptName = className;
    desc.m_pszClassName = className;
    desc.m_pBaseClass = &parent;
    desc.m_pNext = next;

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Forces the grenade to ignite immediately.";
        b.m_pszReturnType = "void";
        b.m_pszScriptName = "GrenadeIgnite";
        b.m_pszFunction = "Script_GrenadeIgnite";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_14084A450;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "";
        b.m_pszReturnType = "bool";
        b.m_pszScriptName = "GrenadeHasIgnited";
        b.m_pszFunction = "Script_GrenadeHasIgnited";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = (void*)&Method_14084A3F0;
    }
    {
        s32 index = desc.m_Functions.AddToTail<true>();
        u64 address;
        _addcarry_u64(0, u64(&desc.m_Functions.m_pMemory[index]), 0, &address);
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(address);
        b.m_pszDescription = "Forces the grenade to explode immediately.";
        b.m_pszScriptName = "GrenadeExplode";
        b.m_pszFunction = "Script_GrenadeExplode";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&Method_14084A390;
    }
    {
        s32 index = desc.m_Functions.AddToTail<true>();
        u64 address;
        _addcarry_u64(0, u64(&desc.m_Functions.m_pMemory[index]), 0, &address);
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(address);
        b.m_pszDescription = "Forces the grenade to explode immediately.";
        b.m_pszScriptName = "ExplodeForCollisionCallback";
        b.m_pszFunction = "Script_GrenadeExplodeForCollisionCallback";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&Method_14084A330;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Gets the damage radius";
        b.m_pszScriptName = "GetDamageRadius";
        b.m_pszFunction = "Script_GetDamageRadius";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Method_14084A280;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Gets the explosion radius";
        b.m_pszScriptName = "GetExplosionRadius";
        b.m_pszFunction = "Script_GetExplosionRadius";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Method_14084A1D0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true>()];
        b.m_pszDescription = "Gets the maximum damage amount";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszScriptName) const char*("GetDamageAmount");
        b.m_pszFunction = "Script_GetDamageAmount";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Method_14084A110;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Gets the time this grenade was created.";
        b.m_pszScriptName = "GetCreationTime";
        b.m_pszFunction = "Script_GetCreationTime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Method_14084A060;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<true>();
        b.m_pszDescription = "Gets the fuse time of the grenade";
        b.m_pszScriptName = "GetFuseTime";
        b.m_pszFunction = "Script_GetFuseTime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Method_140849FB0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "MarkAsAttached";
        b.m_pszFunction = "Script_MarkAsAttached";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_140849F60;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Gets who through the grenade.";
        b.m_pszScriptName = "GetThrower";
        b.m_pszFunction = "Script_GetThrower";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&Method_140849F00;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions.m_pMemory)];
        b.m_pszDescription = "Sets whether or not the grenade explodes";
        b.m_pszScriptName = "SetDoesExplode";
        b.m_pszFunction = "Script_SetDoesExplode";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&Method_140849EA0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions.m_pMemory)];
        b.m_pszDescription = "Init magnetic grenade parameters";
        b.m_pszScriptName = "InitMagnetic";
        b.m_pszFunction = "InitMagnetic";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Method_140849E20;
    }
}

