#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace Bindings_C_TriggerCylinderHeavy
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

} // namespace Bindings_C_TriggerCylinderHeavy

#include <new>

namespace Bindings_C_TriggerCylinderHeavy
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
    FORCEINLINE T& AppendIndexed()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        s64 offset = s64(idx) * sizeof(T);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &storage);
        new (reinterpret_cast<byte*>(storage) + offset) T();
        u64 currentStorage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &currentStorage);
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(currentStorage) + offset);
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

extern "C" bool g_reg_16A2AC924;
extern "C" ScriptClassDesc g_class_1422CFC50;
extern "C" ScriptClassDesc g_base_141F30CF0;
extern "C" void Adapter_140709D90();
extern "C" void Adapter_14070CAB0();
extern "C" void Adapter_14070CA40();
extern "C" void Adapter_14070C990();
extern "C" void Adapter_14070C8E0();
extern "C" void Adapter_14070C870();
extern "C" void Adapter_14070C7C0();
extern "C" void Adapter_14070C760();
extern "C" void Adapter_14070C700();
extern "C" void Adapter_14070C6A0();
} // namespace Bindings_C_TriggerCylinderHeavy
using namespace Bindings_C_TriggerCylinderHeavy;

// @decomp va=0x1406d7890 symbol=Register_C_TriggerCylinderHeavy_1406D7890 status=cleaned name=Register_C_TriggerCylinderHeavy subsys=client_entities
extern "C" DECOMP_NOINLINE void Register_C_TriggerCylinderHeavy_1406D7890()
{
    if (g_reg_16A2AC924)
        return;
    g_reg_16A2AC924 = true;
    g_class_1422CFC50.m_pszDescription = "TriggerCylinderHeavy";
    g_class_1422CFC50.m_pszScriptName = "C_TriggerCylinderHeavy";
    g_class_1422CFC50.m_pszClassName = "C_TriggerCylinderHeavy";
    g_class_1422CFC50.m_pBaseClass = &g_base_141F30CF0;
    g_class_1422CFC50.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_ManualFunctions.m_pMemory[g_class_1422CFC50.m_ManualFunctions.AddToTail<true>()];
        b.m_pszDescription = "Sets a function to be called when an entity enters the trigger.";
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "void functionref( entity trig, entity ent )";
        b.m_pszScriptName = "SetClientEnterCallback";
        b.m_pszFunction = "Script_SetEnterCallback";
        b.m_b28 = 0;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_140709D90;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.m_pMemory[g_class_1422CFC50.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Grabs the current trigger type of a given heavy trigger";
        b.m_pszScriptName = "GetTriggerType";
        b.m_pszFunction = "Script_GetTriggerType";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Adapter_14070CAB0;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.m_pMemory[g_class_1422CFC50.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Sets how long the trap is obstructed for";
        b.m_pszScriptName = "SetObstructedEndTime";
        b.m_pszFunction = "Script_SetObstructedEndTime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_14070CA40;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.m_pMemory[g_class_1422CFC50.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Gets when the trap will stop being obstructed for";
        b.m_pszScriptName = "GetObstructedEndTime";
        b.m_pszFunction = "Script_GetObstructedEndTime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Adapter_14070C990;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.m_pMemory[g_class_1422CFC50.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Gets the Height of the trap";
        b.m_pszScriptName = "GetTeslaTrapHeight";
        b.m_pszFunction = "Script_GetTeslaTrapHeight";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Adapter_14070C8E0;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.m_pMemory[g_class_1422CFC50.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Sets the index for effects used by the tesla trap";
        b.m_pszScriptName = "SetTeslaLinkFXIdx";
        b.m_pszFunction = "Script_SetTeslaLinkFXIdx";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_14070C870;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Grabs the fx index used by script";
        b.m_pszScriptName = "GetTeslaLinkFXIdx";
        b.m_pszFunction = "Script_GetTeslaLinkFXIdx";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Adapter_14070C7C0;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "";
        b.m_pszScriptName = "IsTeslaTrapObstructed";
        b.m_pszFunction = "Script_IsTeslaTrapObstructed";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = (void*)&Adapter_14070C760;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetTeslaTrapStart";
        b.m_pszFunction = "Script_GetTeslaTrapStart";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&Adapter_14070C700;
    }
    {
        ScriptFuncBinding& b = g_class_1422CFC50.m_Functions.m_pMemory[g_class_1422CFC50.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetTeslaTrapEnd";
        b.m_pszFunction = "Script_GetTeslaTrapEnd";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&Adapter_14070C6A0;
    }
}
