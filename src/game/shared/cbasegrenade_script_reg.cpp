#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ParticleBindings_CBaseGrenade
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

} // namespace ParticleBindings_CBaseGrenade

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ParticleBindings_CBaseGrenade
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

    template<bool growFirst, bool useOffset = false, bool carryNew = false>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        u64 off = (u64)idx * sizeof(T);
        void* location = carryNew ? (void*)(reinterpret_cast<byte*>(PointerOps::ThroughCarry(m_pMemory)) + off) : (useOffset ? &m_pMemory[idx] : (void*)((s64)m_pMemory + off));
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

extern "C" ScriptClassDesc g_Class_14236D7B0;
extern "C" ScriptClassDesc g_Class_1427D11C0;
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" bool g_Registered_16A3080A0;

extern "C" int Append_140697E40(ScriptFuncBinding**);
extern "C" void Method_140BCA410();
extern "C" void Method_140BCA3B0();
extern "C" void Method_140BCA350();
extern "C" void Method_140BCA2F0();
extern "C" void Method_140BCA240();
extern "C" void Method_140BCA180();
extern "C" void Method_140BCA0C0();
extern "C" void Method_140BCA010();
extern "C" void Method_140BC9F60();
extern "C" void Method_140BC9ED0();
extern "C" void Method_140BC9E70();
extern "C" void Method_140BC9DE0();
extern "C" void Method_140BC9D30();
extern "C" void Method_140BC9CA0();
extern "C" void Method_140BC9C00();
extern "C" void Method_140BC9B90();

extern "C" void RegisterDescriptor_1410987F0(u64, ScriptClassDesc*);
}
using namespace ParticleBindings_CBaseGrenade;

// @decomp va=0x140b63dd0 symbol=Register_CBaseGrenade_140B63DD0 status=cleaned name=Register_CBaseGrenade_140B63DD0 subsys=particles
extern "C" DECOMP_NOINLINE void Register_CBaseGrenade_140B63DD0()
{
    bool& initialized = g_Registered_16A3080A0;
    ScriptClassDesc& desc = g_Class_14236D7B0;
    ScriptClassDesc& parent = g_Class_1427D11C0;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = "CBaseGrenade";
    const char* description = "CBaseGrenade server class";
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
        RegisterDescriptor_1410987F0(hash, &desc);
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Forces the grenade to ignite immediately.";
        b.m_pszScriptName = "GrenadeIgnite";
        b.m_pszFunction = "Script_GrenadeIgnite";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BCA410);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "";
        b.m_pszReturnType = "bool";
        b.m_pszScriptName = "GrenadeHasIgnited";
        b.m_pszFunction = "Script_GrenadeHasIgnited";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BCA3B0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false, true>()];
        b.m_pszDescription = "Forces the grenade to explode immediately.";
        b.m_pszScriptName = "GrenadeExplode";
        b.m_pszFunction = "Script_GrenadeExplode";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BCA350);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Forces the grenade to explode immediately.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "ExplodeForCollisionCallback";
        b.m_pszFunction = "Script_GrenadeExplodeForCollisionCallback";
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BCA2F0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Gets the damage radius";
        b.m_pszScriptName = "GetDamageRadius";
        b.m_pszFunction = "Script_GetDamageRadius";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BCA240);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Gets the explosion radius";
        b.m_pszScriptName = "GetExplosionRadius";
        b.m_pszFunction = "Script_GetExplosionRadius";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BCA180);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Gets the maximum damage amount";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszScriptName) const char*("GetDamageAmount");
        b.m_pszFunction = "Script_GetDamageAmount";
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BCA0C0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Gets the time this grenade was created.";
        b.m_pszScriptName = "GetCreationTime";
        b.m_pszFunction = "Script_GetCreationTime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BCA010);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Gets the fuse time of the grenade";
        b.m_pszScriptName = "GetFuseTime";
        b.m_pszFunction = "Script_GetFuseTime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BC9F60);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "MarkAsAttached";
        b.m_pszFunction = "Script_MarkAsAttached";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BC9ED0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Gets who through the grenade.";
        b.m_pszScriptName = "GetThrower";
        b.m_pszFunction = "Script_GetThrower";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BC9E70);
    }
    {
        ScriptFuncBinding& b = *PointerOps::ThroughSimd(&desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions.m_pMemory)]);
        b.m_pszDescription = "Sets whether or not the grenade explodes";
        b.m_pszScriptName = "SetDoesExplode";
        b.m_pszFunction = "Script_SetDoesExplode";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BC9DE0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions.m_pMemory)];
        b.m_pszDescription = "Init magnetic grenade parameters";
        b.m_pszScriptName = "InitMagnetic";
        b.m_pszFunction = "InitMagnetic";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BC9D30);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions.m_pMemory)];
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetLauncherOwner";
        b.m_pszFunction = "Script_SetLauncherOwner";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BC9CA0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions.m_pMemory)];
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "float";
        b.m_pszScriptName = "SetGrenadeTimer";
        b.m_pszFunction = "SetGrenadeTimer";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BC9C00);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions.m_pMemory)];
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = false;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "float";
        b.m_pszScriptName = "SetGrenadeIgnitionDuration";
        b.m_pszFunction = "SetGrenadeIgnitionDuration";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(Method_140BC9B90);
    }
}
