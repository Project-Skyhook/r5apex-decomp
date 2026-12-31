#include "tier0/pointer_bits.h"
// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"
#include <new>

// --- Merged from zq2c_trigger_heavy.cpp ---
namespace src_m0 {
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
} // namespace src_m0

// --- Merged from zq2r_grenade.cpp ---
namespace src_m1 {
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
} // namespace src_m1

// --- Merged from zq2r_hud_bindings.cpp ---
namespace src_m2 {
namespace HudScript
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct UtlVectorInt
{
    int* m_pMemory;          // +0x00
    s64  m_nAllocationCount; // +0x08
    s64  m_nGrowSize;        // +0x10
    int  m_Size;             // +0x18
    int  m_pad1c;            // +0x1c
};

struct ScriptFuncBinding
{
    const char*  m_pszScriptName;   // +0x00
    const char*  m_pszFunction;     // +0x08
    const char*  m_pszDescription;  // +0x10
    const char*  m_pszReturnType;   // +0x18
    const char*  m_pszArgTypes;     // +0x20
    u8           m_b28;             // +0x28
    u8           m_bIsStatic;       // +0x29
    u8           pad_2a[2];
    int          m_nFlags;          // +0x2c
    const char*  m_pParamTypes;     // +0x30
    int          m_nParamCount;     // +0x38
    int          m_nReturnType;     // +0x3c
    UtlVectorInt m_Params;          // +0x40
    void*        m_pAdapter;        // +0x60
};
static_assert(sizeof(ScriptFuncBinding) == 0x68, "ScriptFuncBinding must be 0x68 bytes");

struct ScriptFuncVec
{
    ScriptFuncBinding* m_pMemory;          // +0x00
    s64                m_nAllocationCount; // +0x08
    s64                m_nGrowSize;        // +0x10
    int                m_Size;             // +0x18
    int                m_pad1c;            // +0x1c
};

struct ScriptClassDesc
{
    const char*   m_pszScriptName;    // +0x00
    const char*   m_pszClassname;     // +0x08
    const char*   m_pszDescription;   // +0x10
    void*         m_pBaseDesc;        // +0x18
    ScriptFuncVec m_FunctionBindings; // +0x20
    u8            pad_40[0x30];       // +0x40
    void*         m_pNext;            // +0x70
};

} // namespace HudScript

using namespace HudScript;

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_14D40B538;
    IMemAlloc* CreateGlobalMemAlloc_140462930(void);
    int AddFuncBindingIdx_140697E40(ScriptFuncVec* vec);
    void EnsureCapacity_140317430(UtlVectorInt* vec, s64 num);
    void GrowVectorInt_1401E9C50(UtlVectorInt* vec, s64 delta);

    extern ScriptClassDesc g_desc_Hud_1423376F0;
    extern bool g_HudRegistered_16A2EC3A4;

    void Hud_HudElement_1409C3C00(void);
    void Hud_GetOrCreateHudElement_1409C3B90(void);
    void Hud_RunAnimationScript_1409C3B30(void);
    void Hud_GetScreenSize_1409C3A60(void);
    void Hud_ToScreenSpace_1409C3990(void);
    void Hud_ToScreenSpaceClamped_1409C38C0(void);
    void Hud_ToScreenSpaceClampedWithBounds_1409C37B0(void);
    void Hud_ToScreenSpaceApproximate_1409C36E0(void);
    void Hud_ClipScreenPositionToBox_1409C3580(void);
    void Hud_ToScreenSpaceApproximateWithBounds_1409C3470(void);
    void Hud_WarpEnable_1409C3420(void);
    void Hud_WarpGlobalSettings_1409C3340(void);
    void Hud_WarpDisable_1409C32F0(void);

}

static FORCEINLINE void InitFuncBinding(ScriptFuncBinding* b)
{
    b->m_Params.m_pMemory = 0;
    b->m_Params.m_nAllocationCount = 0;
    b->m_Params.m_nGrowSize = 0;
    b->m_Params.m_Size = 0;
    b->m_pszFunction = 0;
    b->m_pszDescription = 0;
    b->m_pszReturnType = 0;
    b->m_pszArgTypes = 0;
    b->m_b28 = 1;
    b->m_bIsStatic = 0;
    b->m_nReturnType = 0x21;
    b->m_pParamTypes = 0;
    b->m_nParamCount = 0;
}

template <bool AlignFromRemainder, bool indexed = false>
static FORCEINLINE ScriptFuncBinding* AddFuncBindingInline(ScriptFuncVec* vec)
{
    int idx = vec->m_Size;
    s64 needed = (s64)(idx + 1);
    s64 nAlloc = vec->m_nAllocationCount;
    if (needed - nAlloc > 0 && vec->m_nGrowSize >= 0)
    {
        s64 nGrowSize = vec->m_nGrowSize;
        if (nGrowSize)
        {
            unsigned __int64 result;
            if (AlignFromRemainder)
            {
                nAlloc = nGrowSize - (needed - 1) % nGrowSize;
                _addcarry_u64(0, nAlloc, needed - 1, &result);
            }
            else
            {
                nAlloc = needed - 1;
                nAlloc -= nAlloc % nGrowSize;
                _addcarry_u64(0, nAlloc, nGrowSize, &result);
            }
            nAlloc = result;
        }
        else
        {
            if (!nAlloc)
                nAlloc = 1;
            if (nAlloc < needed)
            {
                do { nAlloc *= 2; } while (nAlloc < needed);
                _ReadWriteBarrier();
            }
        }
        if (nAlloc < needed)
        {
            if (nAlloc == 0 && needed < 0)
                nAlloc = -1;
            else
            {
                while (nAlloc < needed)
                    nAlloc = (nAlloc + needed) / 2;
            }
        }
        vec->m_nAllocationCount = nAlloc;
        if (vec->m_pMemory)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            vec->m_pMemory = (ScriptFuncBinding*)g_pMemAlloc_14D40B538->Realloc(
                vec->m_pMemory, (size_t)vec->m_nAllocationCount * sizeof(ScriptFuncBinding));
        }
        else
        {
            size_t bytes = (size_t)vec->m_nAllocationCount * sizeof(ScriptFuncBinding);
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            vec->m_pMemory = (ScriptFuncBinding*)g_pMemAlloc_14D40B538->Alloc(bytes);
        }
    }
    ++vec->m_Size;
    if (indexed)
    {
        size_t offset = size_t(idx) * sizeof(ScriptFuncBinding);
        u64 storage;
        _addcarry_u64(0, 0, u64(vec->m_pMemory), &storage);
        InitFuncBinding(reinterpret_cast<ScriptFuncBinding*>(storage + offset));
        u64 current;
        current = u64(vec->m_pMemory);
        return reinterpret_cast<ScriptFuncBinding*>(current + offset);
    }
    InitFuncBinding(&vec->m_pMemory[idx]);
    return &vec->m_pMemory[idx];
}

static FORCEINLINE void AddParam(UtlVectorInt* vec, int paramType)
{
    int idx = vec->m_Size;
    s64 diff = (s64)(idx + 1) - vec->m_nAllocationCount;
    if (diff > 0)
        GrowVectorInt_1401E9C50(vec, diff);
    vec->m_Size = vec->m_Size + 1;
    vec->m_pMemory[idx] = paramType;
}

// @decomp va=0x14097b720 symbol=RegisterHudScriptBindings status=cleaned name=RegisterHudScriptBindings subsys=hud_and_rui
extern "C" void RegisterHudScriptBindings()
{
    if (!g_HudRegistered_16A2EC3A4)
    {
        g_HudRegistered_16A2EC3A4 = true;
        g_desc_Hud_1423376F0.m_pszDescription = "Hud Control";
        g_desc_Hud_1423376F0.m_pszScriptName = "CHud";
        g_desc_Hud_1423376F0.m_pszClassname = "CClientScriptHud";
        g_desc_Hud_1423376F0.m_pBaseDesc = 0;
        g_desc_Hud_1423376F0.m_pNext = 0;

        {
            ScriptFuncBinding* b = AddFuncBindingInline<false>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            new (&b->m_pszDescription) const char*("Get a class instance of a named hud element.");
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "HudElement";
            b->m_pszFunction = "HudElement";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x23;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 0x22);
            b->m_pAdapter = (void*)&Hud_HudElement_1409C3C00;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszScriptName = "GetOrCreateHudElement";
            new (&b->m_pszDescription) const char*("Get a class instance of a named hud element.");
            b->m_pszFunction = "ScriptGetOrCreateHudElement";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_nReturnType = 0x23;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 0x22);
            b->m_pAdapter = (void*)&Hud_GetOrCreateHudElement_1409C3B90;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Run the specified animation script from hudanimations.txt.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "RunAnimationScript";
            b->m_pszFunction = "RunAnimationScript";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 0x22);
            b->m_pAdapter = (void*)&Hud_RunAnimationScript_1409C3B30;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Get the size of the screen in pixels, as an array with two elements.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = "array< int >";
            b->m_pszArgTypes = "";
            b->m_pszScriptName = "GetScreenSize";
            b->m_pszFunction = "GetScreenSize";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_pAdapter = (void*)&Hud_GetScreenSize_1409C3A60;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Convert vector (in world space) to screen coordinates. Returns an array with x, y, and a bool. Bool is false if the coordinate is not on-screen.";
            new (&b->m_pParamTypes) const char*(0);
            b->m_pszScriptName = "ToScreenSpace";
            b->m_pszFunction = "ToScreenSpace_Script";
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 3);
            b->m_pAdapter = (void*)&Hud_ToScreenSpace_1409C3990;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false, true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Convert a vector (in world space) to clamped screen coordinates. Returns an array with x and y values. Meant to be followed up with Hud.ClipScreenPositionToBox()";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = "array< int >";
            b->m_pszArgTypes = "vector pos";
            b->m_pszScriptName = "ToScreenSpaceClamped";
            b->m_pszFunction = "ToScreenSpaceClamped";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 3);
            b->m_pAdapter = (void*)&Hud_ToScreenSpaceClamped_1409C38C0;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false, true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszScriptName = "ToScreenSpaceClampedWithBounds";
            new (&b->m_pszDescription) const char*("Convert a vector (in world space) to clamped screen coordinates. Returns an array with x and y values. Meant to be followed up with Hud.ClipScreenPositionToBox()");
            b->m_pszFunction = "Script_ToScreenSpaceClampedWithBounds";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 3);
            AddParam(&b->m_Params, 3);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Hud_ToScreenSpaceClampedWithBounds_1409C37B0;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false, true>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            new (&b->m_pszDescription) const char*("Convert a vector (in world space) to coordinates in or on an ellipse on screen giving the player a hint which direction to look to see the target. Returns an array with x and y values.");
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "ToScreenSpaceApproximate";
            b->m_pszFunction = "ToScreenSpaceApproximate";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 1);
            AddParam(&b->m_Params, 3);
            b->m_pAdapter = (void*)&Hud_ToScreenSpaceApproximate_1409C36E0;
        }
        {
            ScriptFuncBinding* b = AddFuncBindingInline<false>(&g_desc_Hud_1423376F0.m_FunctionBindings);
            b->m_pszDescription = "Given x-y, and left-right-top-bottom boundaries, clamp the X & Y. Returns an array with x and y values.";
            new (&b->m_pParamTypes) const char*(0);
            b->m_pszArgTypes = "int x, int y, int left, int right, int top, int bottom";
            b->m_pszScriptName = "ClipScreenPositionToBox";
            b->m_pszFunction = "ClipScreenPositionToBox";
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = "array< int >";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 6);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            AddParam(&b->m_Params, 5);
            b->m_pAdapter = (void*)&Hud_ClipScreenPositionToBox_1409C3580;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_desc_Hud_1423376F0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_Hud_1423376F0.m_FunctionBindings.m_pMemory[i];
            new (&b->m_pszDescription) const char*("Convert a vector (in world space) to coordinates in or on an ellipse on screen giving the player a hint which direction to look to see the target. Returns an array with x and y values.");
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "ToScreenSpaceApproximateWithBounds";
            b->m_pszFunction = "ToScreenSpaceApproximateWithBounds";
            b->m_nFlags = 0;
            b->m_nReturnType = 0x24;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 3);
            AddParam(&b->m_Params, 3);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Hud_ToScreenSpaceApproximateWithBounds_1409C3470;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_desc_Hud_1423376F0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_Hud_1423376F0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Enable spherical warp distortion.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "WarpEnable";
            b->m_pszFunction = "WarpEnable";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_pAdapter = (void*)&Hud_WarpEnable_1409C3420;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_desc_Hud_1423376F0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_Hud_1423376F0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Set global spherical warp settings (xWarp, xScale, yWarp, yScale, viewDist).";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "WarpGlobalSettings";
            b->m_pszFunction = "WarpGlobalSettings";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_Params.m_nGrowSize = 1;
            EnsureCapacity_140317430(&b->m_Params, 5);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            AddParam(&b->m_Params, 1);
            b->m_pAdapter = (void*)&Hud_WarpGlobalSettings_1409C3340;
        }
        {
            int i = AddFuncBindingIdx_140697E40(&g_desc_Hud_1423376F0.m_FunctionBindings);
            ScriptFuncBinding* b = &g_desc_Hud_1423376F0.m_FunctionBindings.m_pMemory[i];
            b->m_pszDescription = "Disable spherical warp distortion.";
            b->m_pParamTypes = 0;
            b->m_nParamCount = 0;
            b->m_bIsStatic = 0;
            b->m_pszReturnType = 0;
            b->m_pszArgTypes = 0;
            b->m_pszScriptName = "WarpDisable";
            b->m_pszFunction = "WarpDisable";
            b->m_nFlags = 0;
            b->m_nReturnType = 0;
            b->m_pAdapter = (void*)&Hud_WarpDisable_1409C32F0;
        }
    }
}
} // namespace src_m2

// --- Merged from zq2r_waypoint.cpp ---
namespace src_m3 {
namespace WaypointScript
{

struct VM { void* methods; void* vm; };
extern "C" VM* g_Script_14D4D9700;
extern "C" byte g_Waypoint_1423204B0[];
extern "C" byte g_Entity_141F30CF0[];
extern "C" void RegisterClass_141062CB0(void*, const char*, const char*, void*, void*);
extern "C" void Callback_1408FC510();
extern "C" void Callback_1408FC470();
extern "C" void Callback_1408FC430();
extern "C" void Callback_1408EBA50();
extern "C" void Callback_1408FC3F0();

static FORCEINLINE void Append(ScriptRegistration::ParamVec& args, int type)
{
    int index = args.m_Size;
    s64 growth = s64(index + 1) - args.m_Memory.m_nAllocationCount;
    if (growth > 0)
        UtlMem4_Grow(&args, growth);
    u64 slot;
    _addcarry_u64(0, (s64)index, 0, &slot);
    ++args.m_Size;
    args.m_Memory[slot] = type;
}
}

// @decomp va=0x14087feb0 symbol=Client_RegisterPlayerWaypointScript status=cleaned name=Client_RegisterPlayerWaypointScript subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_RegisterPlayerWaypointScript()
{
    using namespace WaypointScript;
    VM* vm = g_Script_14D4D9700;
    RegisterClass_141062CB0(vm->vm, "ClientPlayerWaypoint", "wp", g_Waypoint_1423204B0, g_Entity_141F30CF0);
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_nReturnType = 13;
        entry.m_pszReturnType = "entity";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "";
        entry.m_pszScriptName = "GetFocusedWaypointEnt";
        entry.m_pszFunction = "Script_GetFocusedWaypointEnt";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszArgTypes = "";
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_1408FC510;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_pszArgTypes = "entity wp";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "SetFocusedWaypointForced";
        entry.m_pszFunction = "Script_SetFocusedWaypointForced";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        Append(entry.m_ParamVec, 13);
        entry.m_pAdapter = (void*)&Callback_1408FC470;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "SetFocusedWaypointForcedClear";
        entry.m_pszFunction = "Script_SetFocusedWaypointForcedClear";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = (void*)&Callback_1408FC430;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Gets all the poi player waypoints within range of the player";
        entry.m_pszArgTypes = "";
        entry.m_pszReturnType = "array< entity >";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetNearbyPlayerWaypointPOIs";
        entry.m_pszFunction = "Script_GetNearbyPlayerWaypointPOIs";
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_1408EBA50;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Resets all the poi player waypoints to not visible";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "ResetWaypointVisibilities";
        entry.m_pszFunction = "Script_ResetWaypointVisibilities";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = (void*)&Callback_1408FC3F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_m3

// --- Merged from zqsp_moviekeys.cpp ---
namespace src_m4 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    FORCEINLINE void Init(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
        {
            auto* missing = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
            object = reinterpret_cast<IConVar*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(missing))));
        }
        variable = reinterpret_cast<ConVar*>(reinterpret_cast<char*>(object) - sizeof(Base));
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

extern "C" int Guard_16A2B2BA0;
extern "C" ConVarRef Console_16A2CC6C0;
extern "C" void InitHeader_14117F8E4(int*);
extern "C" void InitFooter_14117F884(int*);

struct Panel
{
    void** methods;
    byte pad[0x468 - 8];
    int mode, state;
};
extern "C" int Normalize_1402298B0(int);
extern "C" void BaseKey_1404C72B0(Panel*, int);
extern "C" void* Listener_1417200E8;
extern "C" void* Client_14D4151F0;
extern "C" void Notify_141055BF0(void*, void*, int, int, void*, void*);
}

extern "C" int Guard_16A2B3768;
extern "C" ConVarRef Console_16A2C8E50;
extern "C" void BaseKey_14049EA60(Panel*, int);

// @decomp va=0x140751350 symbol=MovieCancel_140751350 status=cleaned name=MoviePanel::MovieCancel subsys=client_entities
extern "C" DECOMP_NOINLINE void MovieCancel_140751350(Panel* self, int key)
{
    auto& console = Console_16A2C8E50;
    if (Guard_16A2B3768 > _Init_thread_epoch)
    {
        InitHeader_14117F8E4(&Guard_16A2B3768);
        if (Guard_16A2B3768 == -1)
        {
            console.Init("con_enable");
            InitFooter_14117F884(&Guard_16A2B3768);
        }
    }
    auto* empty = PointerOps::ThroughSimd(static_cast<IConVar*>(&g_EmptyCvar_141F0A360));
    _ReadWriteBarrier();
    bool canCancel = console.object != empty && console.variable->value;
    bool accept = (canCancel && self->mode == 2 ? key == 70 : (self->mode == 1 && key == 70));
    if (accept)
    {
        Call<0x130, void>(self, false);
        self->state = 1;
        if (Listener_1417200E8)
            Notify_141055BF0(Client_14D4151F0, Listener_1417200E8, 0, 0, nullptr, nullptr);
    }
    else
        BaseKey_14049EA60(self, key);
}

// @decomp va=0x1407514c0 symbol=MovieKey_1407514C0 status=cleaned name=MoviePanel::OnKeyCodePressed subsys=client_entities
extern "C" DECOMP_NOINLINE void MovieKey_1407514C0(Panel* self, int key)
{
    int code = Normalize_1402298B0(key);
    bool cancel = code == 70 || code == 57;
    bool skip = cancel || code == 64 || code == 65 || code == 115 || code == 116 ||
                code == 117 || code == 118 || code == 121 || code == 122;
    auto& console = Console_16A2CC6C0;
    if (Guard_16A2B2BA0 > _Init_thread_epoch)
    {
        InitHeader_14117F8E4(&Guard_16A2B2BA0);
        if (Guard_16A2B2BA0 == -1)
        {
            console.Init("con_enable");
            InitFooter_14117F884(&Guard_16A2B2BA0);
        }
    }
    bool canCancel = console.object != static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && console.variable->value;
    bool accept = canCancel && self->mode == 2 ? cancel : (self->mode == 1 && skip);
    if (accept)
    {
        Call<0x130, void>(self, false);
        self->state = 1;
        if (Listener_1417200E8)
            Notify_141055BF0(Client_14D4151F0, Listener_1417200E8, 0, 0, nullptr, nullptr);
    }
    else
        BaseKey_1404C72B0(self, key);
}
} // namespace src_m4
