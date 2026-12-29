// Weapons and combat: registers the CMissile server entity class description.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ServerMissileBindings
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

extern "C" void InitVec_1401E9980(void*, s64, s64);

struct ParamTypeVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE ParamTypeVec(bool init)
    {
        if (init)
            InitVec_1401E9980(this, 0, 0);
        else
        {
            m_pMemory = nullptr;
            m_nCapacity = 0;
            m_nGrowSize = 0;
        }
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

    FORCEINLINE ScriptFuncBinding(bool init = false) : m_ParamVec(init)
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

} // namespace ServerMissileBindings

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ServerMissileBindings
{

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<int alignRemainder>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            unsigned __int64 result;
            if (alignRemainder == 2)
            {
                return (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
            }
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

    template<int alignRemainder>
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

    template<int alignRemainder, bool useOffset = false, bool first = false>
    FORCEINLINE s32 AddToTail(bool init = false)
    {
        s32 idx = m_nSize;
        if (first)
            idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(idx));
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        if (first)
            idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(idx));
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
        new (location) T(init);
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

extern "C" bool g_Registered_16A351C8C;
extern "C" ScriptClassDesc g_Class_1427D13C0;
extern "C" ScriptClassDesc g_Base_1427D11C0;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" void RegisterDescriptor_1410987F0(u64, ScriptClassDesc*);
extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" void Bind_140A1B5C0(ScriptFuncBinding*);
extern "C" void Bind_140A1B7A0(ScriptFuncBinding*);
extern "C" void Bind_140FE0030(ScriptFuncBinding*);
extern "C" void Method_140FE1370();
extern "C" void Method_140FE12E0();
extern "C" void Method_140FE1250();
extern "C" void Method_140BCA010();
extern "C" void Method_140FE11A0();
extern "C" void Method_140FE1020();
extern "C" void Method_140FE0F90();
extern "C" void Method_140FE0F30();
extern "C" void Method_140FE0ED0();
extern "C" void Method_140FE0E40();
extern "C" void Method_140FE0DE0();
extern "C" void Method_140FE0D80();
extern "C" void Method_140FE0BA0();
extern "C" void Method_140FE0AB0();
extern "C" void Method_140FE0940();
extern "C" void Method_140FE08B0();
}

using namespace ServerMissileBindings;

// @decomp va=0x140fc6410 symbol=Register_CMissile_140FC6410 status=cleaned name=Register_CMissile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Register_CMissile_140FC6410()
{
    if (g_Registered_16A351C8C)
        return;
    g_Registered_16A351C8C = true;
    ScriptClassDesc& desc = g_Class_1427D13C0;
    desc.m_pszDescription = "Missile Class";
    desc.m_pszScriptName = "CMissile";
    desc.m_pszClassName = "CMissile";
    desc.m_pBaseClass = &g_Base_1427D11C0;
    desc.m_pNext = &g_Next_1423A31D8;
    u64 hash = 0;
    for (const char* p = "CMissile"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true, true>()];
        b.m_pszDescription = "Set missile's damage";
        b.m_pszScriptName = "SetDamage";
        b.m_pszFunction = "SetDamage";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Method_140FE1370;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Set missile's inner and outer explosion radius";
        b.m_pszScriptName = "SetExplosionRadius";
        b.m_pszFunction = "SetExplosionRadius";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Method_140FE12E0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Set missile's homing speed";
        b.m_pszScriptName = "SetHomingSpeeds";
        b.m_pszFunction = "SetHomingSpeeds";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Method_140FE1250;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true>()];
        b.m_pszDescription = "Get missile's homing speed";
        b.m_pszScriptName = "GetHomingSpeed";
        b.m_pszFunction = "GetHomingSpeed";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Method_140BCA010;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true>()];
        b.m_pszDescription = "Get missile's homing speed -vs- dodging players.";
        b.m_pszScriptName = "GetHomingSpeedAtDodgingPlayer";
        b.m_pszFunction = "GetHomingSpeedAtDodgingPlayer";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Method_140FE11A0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Set missile's homing target. If the missile's target position is set that will be used instead.";
        b.m_pszScriptName = "SetMissileTarget";
        b.m_pszFunction = "SetTarget_Script";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(13);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&Method_140FE1020;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Get missile's homing target";
        b.m_pszScriptName = "GetMissileTarget";
        b.m_pszFunction = "GetMissileTarget";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&Method_140FE0F90;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Sets the missile's target homing position. This will override any target entity.";
        b.m_pszScriptName = "SetMissileTargetPosition";
        b.m_pszFunction = "SetTargetPosition";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&Method_140FE0F30;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Gets the missile's target homing position. This may be garbage if not at first set.";
        b.m_pszScriptName = "GetMissileTargetPosition";
        b.m_pszFunction = "GetTargetPosition";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        b.m_pAdapter = (void*)&Method_140FE0ED0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Clears the missile's target homing position.";
        b.m_pszScriptName = "ClearMissileTargetPosition";
        b.m_pszFunction = "ClearTargetPosition";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_140FE0E40;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Self-destruct.";
        b.m_pszScriptName = "MissileExplode";
        b.m_pszFunction = "MissileExplode_Script";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Method_140FE0DE0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Init missile drift settings from weapon settings";
        b.m_pszScriptName = "InitMissileForRandomDriftFromWeaponSettings";
        b.m_pszFunction = "InitMissileForRandomDriftFromWeaponSettings";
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
        b.m_pAdapter = (void*)&Method_140FE0D80;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Init missile drift with custom settings";
        b.m_pszScriptName = "InitMissileForRandomDrift";
        b.m_pszFunction = "InitMissileForRandomDrift";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Bind_140A1B5C0(&b);
        b.m_pAdapter = (void*)&Method_140FE0BA0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Init missile path expand contract settings";
        b.m_pszScriptName = "InitMissileExpandContract";
        b.m_pszFunction = "InitMissileExpandContract";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Bind_140A1B7A0(&b);
        b.m_pAdapter = (void*)&Method_140FE0AB0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Apply missile drift to velocity";
        b.m_pszScriptName = "ApplyMissileControlledDrift";
        b.m_pszFunction = "ApplyMissileControlledDrift";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Method_140FE0940;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Init spiraling missile";
        b.m_pszScriptName = "InitMissileSpiral";
        b.m_pszFunction = "InitMissileSpiral";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Bind_140FE0030(&b);
        b.m_pAdapter = (void*)&Method_140FE08B0;
    }
}


