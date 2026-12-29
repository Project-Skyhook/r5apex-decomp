// Shared/server: registers CNPC_SentryTurret, CNPC_Titan, and CScriptTraceVolume script classes.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace CombatClassBindings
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

} // namespace CombatClassBindings

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace CombatClassBindings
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

extern "C" bool g_Registered_16A35EC3C;
extern "C" ScriptClassDesc g_Class_1427D6DE0;
extern "C" ScriptClassDesc g_Base_1427C3F70;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" void RegisterDescriptor_1410987F0(u64, ScriptClassDesc*);
extern "C" void Method_14103D400();
extern "C" void Method_14103D3B0();
extern "C" void Method_14103D300();
extern "C" void Method_14103D280();
extern "C" void Method_14103D220();
extern "C" void Method_14103D1D0();
extern "C" void Method_14103D170();
extern "C" void Method_14103D110();
extern "C" bool g_Registered_16A35DD20;
extern "C" ScriptClassDesc g_Class_1427D6810;
extern "C" void Method_141038140();
extern "C" void Method_1410380E0();
extern "C" void Method_141038070();
extern "C" bool g_Registered_16A357289;
extern "C" ScriptClassDesc g_Class_1427D1140;
extern "C" ScriptClassDesc g_Base_1423A29D0;
extern "C" void Method_140FE20F0();
extern "C" void Method_140FE2090();
}

using namespace CombatClassBindings;

// @decomp va=0x1410390c0 symbol=Register_CNPC_SentryTurret_1410390C0 status=cleaned name=Register_CNPC_SentryTurret subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Register_CNPC_SentryTurret_1410390C0()
{
    if (g_Registered_16A35EC3C)
        return;
    g_Registered_16A35EC3C = true;
    ScriptClassDesc& desc = g_Class_1427D6DE0;
    desc.m_pszDescription = "Turret";
    desc.m_pszScriptName = "CNPC_SentryTurret";
    desc.m_pszClassName = "CNPC_SentryTurret";
    desc.m_pBaseClass = &g_Base_1427C3F70;
    desc.m_pNext = &g_Next_1423A31D8;
    u64 hash = 0;
    for (const char* p = "CNPC_SentryTurret"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Enable the turret";
        b.m_pszScriptName = "EnableTurret";
        b.m_pszFunction = "Enable";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_14103D400;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Disable the turret";
        b.m_pszScriptName = "DisableTurret";
        b.m_pszFunction = "Disable";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_14103D3B0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Gets the turret's current state. Enum values under TURRET_***";
        b.m_pszScriptName = "GetTurretState";
        b.m_pszFunction = "GetTurretState";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Method_14103D300;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Sets the control panel for this turret.";
        b.m_pszScriptName = "SetControlPanel";
        b.m_pszFunction = "SetControlPanel";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&Method_14103D280;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Gets the control panel for this turret.";
        b.m_pszScriptName = "GetControlPanel";
        b.m_pszFunction = "GetControlPanel";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&Method_14103D220;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "starts the turret searching";
        b.m_pszScriptName = "StartDeployed";
        b.m_pszFunction = "StartDeployed";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_14103D1D0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "lets the turrets shoot at glass if a player is behind it";
        b.m_pszScriptName = "SetDumbFireMode";
        b.m_pszFunction = "SetDumbFireMode";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&Method_14103D170;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Force fires a turret weapon given a shot direction";
        b.m_pszScriptName = "TurretForceFireWeapon";
        b.m_pszFunction = "TurretForceFireWeapon";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&Method_14103D110;
    }
}

// @decomp va=0x141031a30 symbol=Register_CNPC_Titan_141031A30 status=cleaned name=Register_CNPC_Titan subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Register_CNPC_Titan_141031A30()
{
    if (g_Registered_16A35DD20)
        return;
    g_Registered_16A35DD20 = true;
    ScriptClassDesc& desc = g_Class_1427D6810;
    desc.m_pszDescription = "Titan AI";
    desc.m_pszScriptName = "CNPC_Titan";
    desc.m_pszClassName = "CNPC_Titan";
    desc.m_pBaseClass = &g_Base_1427C3F70;
    desc.m_pNext = &g_Next_1423A31D8;
    u64 hash = 0;
    for (const char* p = "CNPC_Titan"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Let client know that the titan could stand when checked.";
        b.m_pszScriptName = "SetCanStand";
        b.m_pszFunction = "SetCanStand";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&Method_141038140;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Is the titan able to stand";
        b.m_pszScriptName = "GetCanStand";
        b.m_pszFunction = "GetCanStand";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = (void*)&Method_1410380E0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Launch grapple";
        b.m_pszScriptName = "GrappleNPC";
        b.m_pszFunction = "GrappleNPC";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&Method_141038070;
    }
}

// @decomp va=0x140fb2290 symbol=Register_CScriptTraceVolume_140FB2290 status=cleaned name=Register_CScriptTraceVolume subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Register_CScriptTraceVolume_140FB2290()
{
    if (g_Registered_16A357289)
        return;
    g_Registered_16A357289 = true;
    ScriptClassDesc& desc = g_Class_1427D1140;
    desc.m_pszDescription = "Trace Volume";
    desc.m_pszScriptName = "CScriptTraceVolume";
    desc.m_pszClassName = "CScriptTraceVolume";
    desc.m_pBaseClass = &g_Base_1423A29D0;
    desc.m_pNext = &g_Next_1423A31D8;
    u64 hash = 0;
    for (const char* p = "CScriptTraceVolume"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Set the collision volume to a sphere shape.";
        b.m_pszScriptName = "SetSphere";
        b.m_pszFunction = "ScriptSetSphere";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Method_140FE20F0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Set the collision volume to an obb shape.";
        b.m_pszScriptName = "SetBox";
        b.m_pszFunction = "ScriptSetBox";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(3);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&Method_140FE2090;
    }
}
