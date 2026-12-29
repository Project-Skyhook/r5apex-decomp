#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ClientAIClass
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
    FORCEINLINE void AppendParameter(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(elem + 1) - m_nCapacity;
        int count = elem;
        if (num > 0)
        {
            Grow(num);
            count = m_Size;
        }
        m_Size = count + 1;
        m_pMemory[elem] = v;
    }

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

extern "C" void InitStorage_1401E9980(void**, s64, s64);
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
        ResetBinding();
    }

    struct InitParamStorage {};

    FORCEINLINE explicit ScriptFuncBinding(InitParamStorage)
    {
        InitStorage_1401E9980(reinterpret_cast<void**>(&m_ParamVec), 0, 0);
        m_ParamVec.m_Size = 0;
    }

    FORCEINLINE void ResetBinding()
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

} // namespace ClientAIClass

#include <new>

namespace ClientAIClass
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

    FORCEINLINE T& AppendWithStorage()
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<true>(required);
        ++m_nSize;
        u64 base = reinterpret_cast<u64>(m_pMemory);
        u64 offset = s64(idx) * sizeof(T);
        _addcarry_u64(0, 0, offset, &offset);
        u64 address;
        _addcarry_u64(0, 0, base + offset, &address);
        new (reinterpret_cast<void*>(address)) T(typename T::InitParamStorage{});
        _subborrow_u64(0, offset, 0, &offset);
        auto* entry = reinterpret_cast<T*>(offset + base);
        entry->ResetBinding();
        u64 memory = reinterpret_cast<u64>(m_pMemory);
        return *reinterpret_cast<T*>(offset + memory);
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

extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" bool g_Registered_16A2A2201;
extern "C" ScriptClassDesc g_Class_141F257B0;
extern "C" ScriptClassDesc g_Class_1422B4510;
extern "C" void Method_1406B2640();
extern "C" void Method_1406B2590();
extern "C" void Method_1406B2500();
extern "C" void Method_1406B24A0();
extern "C" void Method_1406B23F0();
extern "C" void Method_1406B2390();
extern "C" void Method_1406B2330();
extern "C" void Method_1406B22D0();
extern "C" void Method_1406B2240();
extern "C" void Method_1406B2190();
extern "C" void Method_1406B2100();
extern "C" void Method_1406B2070();
extern "C" void Method_1406B1FE0();
extern "C" void Method_1406B1F50();
extern "C" void Method_1406B1E80();
extern "C" void Method_1406B1DB0();
extern "C" void Method_1406B1D10();

}

using namespace ClientAIClass;

// @decomp va=0x1405dbac0 symbol=Script_RegisterClientAIClassFuncs status=cleaned name=Script_RegisterClientAIClassFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_RegisterClientAIClassFuncs()
{
    if (g_Registered_16A2A2201)
        return;
    g_Registered_16A2A2201 = true;
    ScriptClassDesc& desc = g_Class_141F257B0;
    desc.m_pszDescription = "The AI";
    desc.m_pszScriptName = "C_AI_BaseNPC";
    desc.m_pszClassName = "C_AI_BaseNPC";
    desc.m_pBaseClass = &g_Class_1422B4510;
    desc.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Gets the AI body type";
        b.m_pszScriptName = "GetBodyType";
        b.m_pszFunction = "GetBodyType";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2640);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Gets the AI Class";
        b.m_pszScriptName = "GetAIClass";
        b.m_pszFunction = "Script_GetAIClass";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2590);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Gets the AI Class by name";
        b.m_pszScriptName = "GetAIClassName";
        b.m_pszFunction = "Script_GetAIClassName";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2500);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Returns if AI is in a state that can be interrupted";
        b.m_pszScriptName = "IsInterruptable";
        b.m_pszFunction = "IsInterruptable";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B24A0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<true>();
        b.m_pszDescription = "Gets the AI's subclass type";
        b.m_pszScriptName = "GetSubclass";
        b.m_pszFunction = "GetSubclass";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B23F0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<true>();
        b.m_pszDescription = "Returns if AI can be melee executed";
        b.m_pszScriptName = "CanBeMeleeExecuted";
        b.m_pszFunction = "CanBeMeleeExecuted";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2390);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Returns if AI can be ground executed";
        b.m_pszScriptName = "CanBeGroundExecuted";
        b.m_pszFunction = "CanBeGroundExecuted";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2330);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Returns if AI is a non-combat AI";
        b.m_pszScriptName = "IsNonCombatAI";
        b.m_pszFunction = "IsNonCombatAI";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B22D0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Gets the AI settings name";
        b.m_pszScriptName = "GetAISettingsName";
        b.m_pszFunction = "GetAISettingsName";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2240);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "AISetting_MaxFlyingSpeed";
        b.m_pszFunction = "AISetting_MaxFlyingSpeed";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2190);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "AISetting_MeleeChargeSet";
        b.m_pszFunction = "AISetting_MeleeChargeSet";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2100);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendWithStorage();
        b.m_pszDescription = "";
        b.m_pszScriptName = "AISetting_LeechAnimSet";
        b.m_pszFunction = "AISetting_LeechAnimSet";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B2070);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "";
        b.m_pszScriptName = "AISetting_LeechAnimTag";
        b.m_pszFunction = "AISetting_LeechAnimTag";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B1FE0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "";
        b.m_pszScriptName = "AISetting_LeechDataKnifeTag";
        b.m_pszFunction = "AISetting_LeechDataKnifeTag";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B1F50);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetMeleeDamageMaxForTarget";
        b.m_pszFunction = "GetMeleeDamageMaxForTarget";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_ParamVec.m_nGrowSize = 1;
        b.m_ParamVec.Reserve(1);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B1E80);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Get AI setting key field.";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszScriptName) decltype(b.m_pszScriptName)("Dev_GetAISettingByKeyField");
        b.m_pszFunction = "Script_GetAISettingByKeyField";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 2;
        b.m_nReturnType = 36;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AppendParameter(34);
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B1DB0);
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Get AI setting key field. Assume return type is an asset";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszReturnType) decltype(b.m_pszReturnType)("asset");
        b.m_pszArgTypes = "string";
        b.m_pszScriptName = "Dev_GetAISettingAssetByKeyField";
        b.m_pszFunction = "Script_GetAISettingAssetByKeyField";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_nFlags = 2;
        b.m_nReturnType = 41;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AppendParameter(34);
        b.m_pAdapter = reinterpret_cast<void*>(&Method_1406B1D10);
    }
}
