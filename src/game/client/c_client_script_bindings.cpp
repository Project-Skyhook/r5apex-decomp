// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/memalloc.h"
#include <intrin.h>
#include <new>

namespace ClientScriptBindings
{
extern "C" void EnsureCapacity_140317430(void* storage, s64 count);
extern "C" void UtlMem4_Grow(void* storage, s64 count);
extern "C" void* InitIntVectorStorage_1401E9980(void* storage, int grow, s64 capacity);
extern "C" int ScriptFuncVec_AddToTail(void* vec);
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

// A binding reserves argument slots before appending the individual type codes.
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
            InitIntVectorStorage_1401E9980(this, 0, 0);
        else
        {
            m_pMemory = nullptr;
            m_nCapacity = 0;
            m_nGrowSize = 0;
        }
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
    u8           m_bAutoBind;
    u8           m_bIsStatic;
    u8           pad_2a[2];
    s32          m_nFlags;
    u64          m_nParamTypesAddress;
    s32          m_nParamCount;
    s32          m_nReturnType;
    ParamTypeVec m_ParamVec;
    void (*m_pAdapter)();

    FORCEINLINE ScriptFuncBinding(bool init = false) : m_ParamVec(init)
    {
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_bAutoBind = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_nParamTypesAddress = 0;
        m_nParamCount = 0;
    }
};

static_assert(sizeof(ScriptFuncBinding) == 0x68, "Script method layout");

static FORCEINLINE void ClearParamTypes(ScriptFuncBinding& binding)
{
    _addcarry_u64(0, 0, 0, &binding.m_nParamTypesAddress);
}

// A binding constructor can update the backing store, so reload it before returning a reference.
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

    template<bool growFirst, bool useRequest = false>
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
                {
                    if (useRequest)
                    {
                        u64 request;
                        _addcarry_u64(0, 0, nAllocationRequested, &request);
                        nNew = (s64(request) + nNew) / 2;
                    }
                    else
                        nNew = (nNew + nAllocationRequested) / 2;
                }
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->ReallocImpl(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->AllocImpl(nBytes);
        }
    }

    template<bool growFirst, bool useAddress = false>
    FORCEINLINE T& AppendIndexed()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        s64 offset = s64(idx) * sizeof(T);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &storage);
        if (useAddress)
        {
            u64 address;
            _addcarry_u64(0, 0, storage, &address);
            new (reinterpret_cast<void*>(address + offset)) T();
        }
        else
            new (reinterpret_cast<byte*>(storage) + offset) T();
        u64 currentStorage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &currentStorage);
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(currentStorage) + offset);
    }

    template<bool growFirst, bool useAddress = false>
    FORCEINLINE T& AppendArgument()
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(required);
        ++m_nSize;
        s64 offset = s64(idx) * sizeof(T);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(m_pMemory), &storage);
        new (reinterpret_cast<byte*>(storage) + offset) T(false);
        if (useAddress)
        {
            u64 address;
            _addcarry_u64(0, reinterpret_cast<u64>(m_pMemory), offset, &address);
            return *reinterpret_cast<T*>(address);
        }
        return m_pMemory[idx];
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(nAllocationRequested);
        m_nSize += num;
    }

    template<bool growFirst, bool useOffset = true, bool pin = false, bool useRequest = false>
    FORCEINLINE s32 AddToTail(bool init = false)
    {
        s32 idx = m_nSize;
        if (pin) idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(idx));
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<growFirst, useRequest>(required);
        if (pin) idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(idx));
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

    template<bool growFirst>
    FORCEINLINE s32 AppendDefault()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        new (&m_pMemory[idx]) T();
        return idx;
    }

    FORCEINLINE T& AppendInitialized()
    {
        s32 idx = AddToTail<false>(true);
        s64 offset = s64(idx) * sizeof(T);
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(m_pMemory), offset, &address);
        return *reinterpret_cast<T*>(address);
    }

    FORCEINLINE s32 AddToTailCall()
    {
        return ScriptFuncVec_AddToTail(this);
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

extern "C" bool g_reg_16A2DFD08;
extern "C" ScriptClassDesc g_class_1423204B0;
extern "C" ScriptClassDesc g_base_141F30CF0;
extern "C" void Adapter_1408FD720();
extern "C" void Adapter_14070D010();
extern "C" void Adapter_1408FD690();
extern "C" void Adapter_1408FD610();
extern "C" void Adapter_1408FD520();
extern "C" void Adapter_1408FD460();
extern "C" void Adapter_1408FD3A0();
extern "C" void Adapter_1408FD2E0();
extern "C" void Adapter_1408FD240();
extern "C" void Adapter_1408FD190();
extern "C" void Adapter_1408FD0E0();
extern "C" void Adapter_1408FD050();
extern "C" void Adapter_1408FCFA0();
extern "C" void Adapter_1408FCF50();
extern "C" void Adapter_1408FCF00();
extern "C" void Adapter_1408FCE50();
extern "C" void Adapter_1408FCDF0();
extern "C" void Adapter_1408FCD80();
extern "C" void Adapter_1408FCD10();
extern "C" void Adapter_1408FCC90();
extern "C" void Adapter_1408FCC20();
extern "C" void Adapter_1408FCB70();
extern "C" void Adapter_1408FCAC0();
extern "C" void Adapter_1408FCA10();
extern "C" void Adapter_1408FC960();
extern "C" void Adapter_1408FC8F0();
extern "C" void Adapter_1408FC890();
extern "C" void Adapter_1408FC830();
extern "C" void Adapter_1408FC760();
extern "C" void Adapter_1408FC700();
extern "C" void Adapter_1408FC6A0();
extern "C" void Adapter_1408FC5F0();
extern "C" void Adapter_1408FC580();

// @decomp va=0x14087d9c0 symbol=Register_C_PlayerWaypoint status=cleaned name=InitC_PlayerWaypointScriptDesc subsys=client_entities
extern "C" DECOMP_NOINLINE void Register_C_PlayerWaypoint()
{
    if (g_reg_16A2DFD08)
        return;
    g_reg_16A2DFD08 = true;
    ScriptClassDesc& desc = g_class_1423204B0;
    desc.m_pszDescription = "Player Waypoint";
    desc.m_pszScriptName = "C_PlayerWaypoint";
    desc.m_pszClassName = "C_PlayerWaypoint";
    desc.m_pBaseClass = &g_base_141F30CF0;
    desc.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<true>();
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointType";
        b.m_pszFunction = "GetWaypointType";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = &Adapter_1408FD720;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointBitfield";
        b.m_pszFunction = "GetWaypointBitfield";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = &Adapter_14070D010;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszReturnType = "string";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointCustomType";
        b.m_pszFunction = "GetWaypointCustomType";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = &Adapter_1408FD690;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendArgument<true, true>();
        b.m_pszReturnType = "entity";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointEntity";
        b.m_pszFunction = "GetWaypointEntity";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FD610;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true, true>()];
        b.m_pszReturnType = "vector";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointVector";
        b.m_pszFunction = "GetWaypointVector";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FD520;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true, true>()];
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetWaypointGametime";
        b.m_pszFunction = "GetWaypointGametime";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FD460;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true, true>()];
        b.m_pszReturnType = "int";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointInt";
        b.m_pszFunction = "GetWaypointInt";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FD3A0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true, true>()];
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetWaypointFloat";
        b.m_pszFunction = "GetWaypointFloat";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FD2E0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false, false, true>()];
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "string";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetWaypointString";
        b.m_pszFunction = "GetWaypointString";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FD240;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>(true)];
        b.m_pszReturnType = "asset";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointAsset";
        b.m_pszFunction = "GetWaypointAsset";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 41;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FD190;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointObjectivePackedInt";
        b.m_pszFunction = "GetWaypointObjectivePackedInt";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = &Adapter_1408FD0E0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointGroupName";
        b.m_pszFunction = "GetWaypointGroupName";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "string";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = &Adapter_1408FD050;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointGroupFlags";
        b.m_pszFunction = "GetWaypointGroupFlags";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = &Adapter_1408FCFA0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "WaypointFocusTracking_Register";
        b.m_pszFunction = "WaypointFocusTracking_Register";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = &Adapter_1408FCF50;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "";
        b.m_pszScriptName = "WaypointFocusTracking_Deregister";
        b.m_pszFunction = "WaypointFocusTracking_Deregister";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = &Adapter_1408FCF00;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszArgTypes = "entity trackEnt, int trackProp, int customInt";
        b.m_pszDescription = "";
        b.m_pszScriptName = "WaypointFocusTracking_TrackPos";
        b.m_pszFunction = "WaypointFocusTracking_TrackPos";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(3);
        b.m_ParamVec.AddToTail(13);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FCE50;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszArgTypes = "bool isTrackingDisabled";
        b.m_pszDescription = "";
        b.m_pszScriptName = "WaypointFocusTracking_SetDisabled";
        b.m_pszFunction = "WaypointFocusTracking_SetDisabled";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = &Adapter_1408FCDF0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "Adds a waypoint flag to a waypoint";
        b.m_pszScriptName = "WaypointAddFlag";
        b.m_pszFunction = "Script_WaypointAddFlag";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FCD80;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "Removes a waypoint flag";
        b.m_pszScriptName = "WaypointRemoveFlag";
        b.m_pszFunction = "Script_WaypointRemoveFlag";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FCD10;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "Whether or not a waypoint flag is set";
        ClearParamTypes(b);
        b.m_pszArgTypes = "int flag";
        b.m_nParamCount = 0;
        b.m_pszScriptName = "WaypointIsFlagSet";
        b.m_pszFunction = "WaypointIsFlagSet";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "bool";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FCC90;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "The distance at which this waypoint can be seen";
        b.m_pszArgTypes = "float dist";
        b.m_pszScriptName = "WaypointSetCheckDist";
        b.m_pszFunction = "WaypointSetCheckDist";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = &Adapter_1408FCC20;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "gets the valid check distance for a waypoint";
        b.m_pszScriptName = "WaypointGetCheckDist";
        b.m_pszFunction = "WaypointGetCheckDist";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = &Adapter_1408FCB70;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "gets the lifetime for a waypoint";
        b.m_pszScriptName = "WaypointGetLifetime";
        b.m_pszFunction = "WaypointGetLifetime";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = &Adapter_1408FCAC0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "gets the creation time for a waypoint";
        b.m_pszScriptName = "WaypointGetCreationTime";
        b.m_pszFunction = "WaypointGetCreationTime";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = &Adapter_1408FCA10;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "gets the id for a waypoint";
        b.m_pszReturnType = "int";
        b.m_pszScriptName = "WaypointGetID";
        b.m_pszFunction = "WaypointGetID";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = &Adapter_1408FC960;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "sets the id for a waypoint";
        b.m_pszArgTypes = "int id";
        b.m_pszScriptName = "WaypointSetID";
        b.m_pszFunction = "WaypointSetID";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = &Adapter_1408FC8F0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "gets if the given waypoint is visible this frame";
        b.m_pszScriptName = "WaypointIsVisible";
        b.m_pszFunction = "WaypointIsVisible";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = &Adapter_1408FC890;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "gets the entity this waypoint is attached to";
        b.m_pszReturnType = "entity";
        b.m_pszScriptName = "WaypointGetAttachedPOIEnt";
        b.m_pszFunction = "WaypointGetAttachedPOIEnt";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = &Adapter_1408FC830;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "gets the waypoint position";
        b.m_pszReturnType = "vector";
        b.m_pszScriptName = "WaypointGetPOIPosition";
        b.m_pszFunction = "WaypointGetPOIPosition";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        b.m_pAdapter = &Adapter_1408FC760;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "is this waypoint in focus";
        b.m_pszScriptName = "WaypointIsInFocus";
        b.m_pszFunction = "WaypointIsInFocus";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = &Adapter_1408FC700;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "was this waypoint in focus last frame too";
        b.m_pszScriptName = "WaypointInFocusPrevFrame";
        b.m_pszFunction = "WaypointInFocusPrevFrame";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = &Adapter_1408FC6A0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "Gets the poi type of this waypoint";
        b.m_pszScriptName = "WaypointGetPOIType";
        b.m_pszFunction = "WaypointGetPOIType";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = &Adapter_1408FC5F0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCall()];
        b.m_pszDescription = "Sets the waypoint to not trace for visibility for a certain time";
        b.m_pszArgTypes = "float endTime";
        b.m_pszScriptName = "WaypointSetAlwaysVisibleEndTime";
        b.m_pszFunction = "WaypointSetAlwaysVisibleEndTime";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = &Adapter_1408FC580;
    }
}

extern "C" bool g_bProjClientRegistered_16A2FEEED;
extern "C" ScriptClassDesc g_Desc_14233B4B0;
extern "C" ScriptClassDesc g_Desc_141F2E810;
extern "C" void Fn_140A1ADE0();
extern "C" void Fn_140A1AE30();
extern "C" void Fn_140A1AE80();
extern "C" void Fn_140A1AED0();
extern "C" void Fn_140A1AF20();
extern "C" void Fn_140A1AF70();
extern "C" void Fn_140A1AFC0();
extern "C" void Fn_140A1C880();
extern "C" void Fn_140A1C8E0();
extern "C" void Fn_140A1C990();
extern "C" void Fn_140A1CA00();
extern "C" void Fn_140A1CA70();
extern "C" void Fn_140A1CAC0();
extern "C" void Fn_140A1CB20();
extern "C" void Fn_140A1CBD0();
extern "C" void Fn_140A1CC40();
extern "C" void Fn_140A1CCB0();
extern "C" void Fn_140A1CD20();
extern "C" void Fn_140A1CDD0();
extern "C" void Fn_140A1CE80();
extern "C" void Fn_140A1CEE0();
extern "C" void Fn_140A1CF90();
extern "C" void Fn_140A1D040();
extern "C" void Fn_140A1D0E0();
extern "C" void Fn_140A1D1B0();
extern "C" void Fn_140A1D210();
extern "C" void Fn_140A1D270();

// @decomp va=0x1409dfe00 symbol=Script_RegisterClientProjectileClassFuncs status=cleaned name=Script_RegisterClientProjectileClassFuncs subsys=client_entities
extern "C" void Script_RegisterClientProjectileClassFuncs()
{
    if (g_bProjClientRegistered_16A2FEEED)
        return;
    g_bProjClientRegistered_16A2FEEED = true;
    ScriptClassDesc& desc = g_Desc_14233B4B0;
    desc.m_pszDescription = "Projectile";
    desc.m_pszScriptName = "C_Projectile";
    desc.m_pszClassName = "C_Projectile";
    desc.m_pBaseClass = &g_Desc_141F2E810;
    desc.m_pNext = nullptr;

    {
        s32 i = desc.m_ManualFunctions.AppendDefault<true>();
        ScriptFuncBinding& e = desc.m_ManualFunctions.m_pMemory[i];
        e.m_pszDescription = "Get an array of mods active on the weapon that shot this projectile.";
        e.m_pszReturnType = "array< string >";
        e.m_pszArgTypes = "";
        e.m_pszScriptName = "ProjectileGetMods";
        e.m_pszFunction = "ProjectileGetMods_Script";
        e.m_bAutoBind = 0;
        e.m_nFlags = 0;
        e.m_pAdapter = Fn_140A1ADE0;
    }
    {
        s32 i = desc.m_Functions.AppendDefault<true>();
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Gets the weapon classname that fired this projectile.";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "ProjectileGetWeaponClassName";
        e.m_pszFunction = "ProjectileGetWeaponClassName_Script";
        e.m_nFlags = 0;
        e.m_nReturnType = 34;
        e.m_pAdapter = Fn_140A1D270;
    }
    {
        s32 i = desc.m_Functions.AppendDefault<true>();
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Sets whether the projectile has been refired from the vortex; affects which script is run.";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "SetVortexRefired";
        e.m_pszFunction = "SetVortexRefired";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(6);
        e.m_pAdapter = Fn_140A1D210;
    }
    {
        ScriptFuncBinding& e = desc.m_Functions.AppendArgument<true>();
        e.m_pszDescription = "Set whether projectile should do damage to alive entities only";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "DamageAliveOnly";
        e.m_pszFunction = "DamageAliveOnly";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(6);
        e.m_pAdapter = Fn_140A1D1B0;
    }
    {
        ScriptFuncBinding& e = desc.m_Functions.AppendArgument<true>();
        e.m_pszDescription = "Resolves a string key to its value in this weapons info file.";
        ClearParamTypes(e);
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "ProjectileGetWeaponInfoFileKeyField";
        e.m_pszFunction = "Script_ProjectileGetWeaponInfoFileKeyField";
        e.m_nFlags = 0;
        e.m_nReturnType = 36;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(34);
        e.m_pAdapter = Fn_140A1D0E0;
    }
    {
        ScriptFuncBinding& e = desc.m_Functions.AppendArgument<false>();
        e.m_pszDescription = "Resolves a string key to its asset in this weapons info file.";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = "asset";
        e.m_pszArgTypes = "string";
        e.m_pszScriptName = "ProjectileGetWeaponInfoFileKeyFieldAsset";
        e.m_pszFunction = "ProjectileGetWeaponInfoFileKeyFieldAsset";
        e.m_nFlags = 0;
        e.m_nReturnType = 41;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(34);
        e.m_pAdapter = Fn_140A1D040;
    }
    {
        ScriptFuncBinding& e = desc.m_Functions.AppendIndexed<false>();
        e.m_pszDescription = "Gets a weapons charge level returns 0 if not a charge weapon or has 0 charge";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "ProjectileGetWeaponChargeLevel";
        e.m_pszFunction = "ProjectileGetWeaponChargeLevel";
        e.m_nFlags = 0;
        e.m_nReturnType = 5;
        e.m_pAdapter = Fn_140A1CF90;
    }
    {
        ScriptFuncBinding& e = desc.m_Functions.AppendIndexed<false, true>();
        e.m_pszDescription = "Get the damage amount this projectile's weapon should do to a titan that the player is rodeoing.";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "ProjectileGetRodeoDamage";
        e.m_pszFunction = "ProjectileGetRodeoDamage_Script";
        e.m_nFlags = 0;
        e.m_nReturnType = 5;
        e.m_pAdapter = Fn_140A1CEE0;
    }
    {
        ScriptFuncBinding& e = desc.m_Functions.AppendArgument<false>();
        e.m_pszDescription = "Force projectile to act as if the 'adjust_to_gun_barrel' weapon setting had been set to false.";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "ForceAdjustToGunBarrelDisabled";
        e.m_pszFunction = "ForceAdjustToGunBarrelDisabled_Script";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(6);
        e.m_pAdapter = Fn_140A1CE80;
    }
    {
        s32 i = desc.m_Functions.AppendDefault<false>();
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Returns the time the projectile was created by the player";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "GetProjectileCreationTime";
        e.m_pszFunction = "GetProjectileCreationTime";
        e.m_nFlags = 0;
        e.m_nReturnType = 1;
        e.m_pAdapter = Fn_140A1CDD0;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Return the time the projectile was created on the server";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "GetProjectileCreationTimeServer";
        e.m_pszFunction = "GetProjectileCreationTimeServer";
        e.m_nFlags = 0;
        e.m_nReturnType = 1;
        e.m_pAdapter = Fn_140A1CD20;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Specify which of the weapon's \"projectile_trail_effect_#\" settings this projectile should use.";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "SetProjectilTrailEffectIndex";
        e.m_pszFunction = "SetProjectilTrailEffectIndex_Script";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(5);
        e.m_pAdapter = Fn_140A1CCB0;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Sets how long the projectile is alive for 0 is infinite or until it collides";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "SetProjectileLifetime";
        e.m_pszFunction = "SetProjectileLifetime_Script";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(1);
        e.m_pAdapter = Fn_140A1CC40;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Sets how far the projectile can travel for 0 is infinite or until it collides";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "SetProjectileDestructionDistance";
        e.m_pszFunction = "SetProjectileDestructionDistance_Script";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(1);
        e.m_pAdapter = Fn_140A1CBD0;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Gets how long before the lifetime of the projectile is up.";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "GetTimeToProjectileDeath";
        e.m_pszFunction = "GetTimeToProjectileDeath_Script";
        e.m_nFlags = 0;
        e.m_nReturnType = 1;
        e.m_pAdapter = Fn_140A1CB20;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Gets whether or not this projectile allows headshots";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "GetProjectileAllowHeadShots";
        e.m_pszFunction = "Script_GetAllowHeadShots";
        e.m_nFlags = 0;
        e.m_nReturnType = 6;
        e.m_pAdapter = Fn_140A1CAC0;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_ManualFunctions);
        ScriptFuncBinding& e = desc.m_ManualFunctions.m_pMemory[i];
        e.m_pszDescription = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.m_pszReturnType = "int";
        e.m_pszArgTypes = "int eWeaponVar";
        e.m_pszScriptName = "GetProjectileWeaponSettingInt";
        e.m_pszFunction = "Script_GetProjectileWeaponSettingInt";
        e.m_bAutoBind = 0;
        e.m_nFlags = 0;
        e.m_pAdapter = Fn_140A1AE30;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_ManualFunctions);
        ScriptFuncBinding& e = desc.m_ManualFunctions.m_pMemory[i];
        e.m_pszDescription = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.m_pszReturnType = "float";
        e.m_pszArgTypes = "int eWeaponVar";
        e.m_pszScriptName = "GetProjectileWeaponSettingFloat";
        e.m_pszFunction = "Script_GetProjectileWeaponSettingFloat";
        e.m_bAutoBind = 0;
        e.m_nFlags = 0;
        e.m_pAdapter = Fn_140A1AE80;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_ManualFunctions);
        ScriptFuncBinding& e = desc.m_ManualFunctions.m_pMemory[i];
        e.m_pszDescription = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.m_pszReturnType = "bool";
        e.m_pszArgTypes = "int eWeaponVar";
        e.m_pszScriptName = "GetProjectileWeaponSettingBool";
        e.m_pszFunction = "Script_GetProjectileWeaponSettingBool";
        e.m_bAutoBind = 0;
        e.m_nFlags = 0;
        e.m_pAdapter = Fn_140A1AED0;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_ManualFunctions);
        ScriptFuncBinding& e = desc.m_ManualFunctions.m_pMemory[i];
        e.m_pszDescription = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.m_pszReturnType = "vector";
        e.m_pszArgTypes = "int eWeaponVar";
        e.m_pszScriptName = "GetProjectileWeaponSettingVector";
        e.m_pszFunction = "Script_GetProjectileWeaponSettingVector";
        e.m_bAutoBind = 0;
        e.m_nFlags = 0;
        e.m_pAdapter = Fn_140A1AF20;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_ManualFunctions);
        ScriptFuncBinding& e = desc.m_ManualFunctions.m_pMemory[i];
        e.m_pszDescription = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.m_pszReturnType = "string";
        e.m_pszArgTypes = "int eWeaponVar";
        e.m_pszScriptName = "GetProjectileWeaponSettingString";
        e.m_pszFunction = "Script_GetProjectileWeaponSettingString";
        e.m_bAutoBind = 0;
        e.m_nFlags = 0;
        e.m_pAdapter = Fn_140A1AF70;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_ManualFunctions);
        ScriptFuncBinding& e = desc.m_ManualFunctions.m_pMemory[i];
        e.m_pszDescription = "Retrieve a weapon's current setting. Must be a valid modable eWeaponVar.* value.";
        e.m_pszReturnType = "asset";
        e.m_pszArgTypes = "int eWeaponVar";
        e.m_pszScriptName = "GetProjectileWeaponSettingAsset";
        e.m_pszFunction = "Script_GetProjectileWeaponSettingAsset";
        e.m_bAutoBind = 0;
        e.m_nFlags = 0;
        e.m_pAdapter = Fn_140A1AFC0;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = "void";
        e.m_pszArgTypes = "";
        e.m_pszScriptName = "SetReducedEffects";
        e.m_pszFunction = "Script_SetReducedEffects";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_pAdapter = Fn_140A1CA70;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Set the impact FX table to use for collisions.";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "SetImpactEffectTable";
        e.m_pszFunction = "SetImpactEffectTable_Script";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(5);
        e.m_pAdapter = Fn_140A1CA00;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Set projectile's speed";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "SetProjectileSpeed";
        e.m_pszFunction = "SetProjectileSpeed";
        e.m_nFlags = 0;
        e.m_nReturnType = 0;
        e.m_ParamVec.SetCount(1);
        e.m_ParamVec.AddToTail(1);
        e.m_pAdapter = Fn_140A1C990;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Get projectile's speed";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "GetProjectileSpeed";
        e.m_pszFunction = "GetProjectileSpeed";
        e.m_nFlags = 0;
        e.m_nReturnType = 1;
        e.m_pAdapter = Fn_140A1C8E0;
    }
    {
        s32 i = ScriptFuncVec_AddToTail(&desc.m_Functions);
        ScriptFuncBinding& e = desc.m_Functions.m_pMemory[i];
        e.m_pszDescription = "Returns reference to the weapon that fired this projectile";
        e.m_nParamTypesAddress = 0;
        e.m_nParamCount = 0;
        e.m_bIsStatic = 0;
        e.m_pszReturnType = nullptr;
        e.m_pszArgTypes = nullptr;
        e.m_pszScriptName = "GetWeaponSource";
        e.m_pszFunction = "GetWeaponSource";
        e.m_nFlags = 0;
        e.m_nReturnType = 13;
        e.m_pAdapter = Fn_140A1C880;
    }
}

extern "C" bool g_Registered_16A2A9878;
extern "C" ScriptClassDesc g_TitanSoul_141F309D0;
extern "C" void Method_1406B1C60();
extern "C" void Method_1406B1BB0();
extern "C" void Method_1406B1B20();
extern "C" void Method_1406B1AC0();
extern "C" void Method_1406B1A60();
extern "C" void Method_1406B1A00();
extern "C" void Method_1406B19A0();
extern "C" void Method_1406B1940();
extern "C" void Method_1406B1890();
extern "C" void Method_1406B17E0();
extern "C" void Method_1406B1730();
extern "C" void Method_1406B16C0();
extern "C" void Method_1406B1600();
extern "C" void Method_1406B1540();
extern "C" void Method_1406B1480();
extern "C" void Method_1406B1410();


// @decomp va=0x1405ddb60 symbol=Script_RegisterClientTitanSoulClassFuncs status=cleaned name=Script_RegisterClientTitanSoulClassFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_RegisterClientTitanSoulClassFuncs()
{
    if (g_Registered_16A2A9878)
        return;
    g_Registered_16A2A9878 = true;
    g_TitanSoul_141F309D0.m_pszDescription = "Titan Soul";
    g_TitanSoul_141F309D0.m_pszScriptName = "C_TitanSoul";
    g_TitanSoul_141F309D0.m_pszClassName = "C_TitanSoul";
    g_TitanSoul_141F309D0.m_pBaseClass = &g_base_141F30CF0;
    g_TitanSoul_141F309D0.m_pNext = nullptr;
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.AppendIndexed<false>();
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "GetLastRodeoHitTime";
        binding.m_pszFunction = "GetLastRodeoHitTime";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 1;
        binding.m_pAdapter = &Method_1406B1C60;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.AppendIndexed<false>();
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "GetStance";
        binding.m_pszFunction = "GetStance";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 5;
        binding.m_pAdapter = &Method_1406B1BB0;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.AppendIndexed<false>();
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "GetPlayerSettingsName";
        binding.m_pszFunction = "GetPlayerSettingsName";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 41;
        binding.m_pAdapter = &Method_1406B1B20;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.AppendIndexed<true>();
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "IsDoomed";
        binding.m_pszFunction = "IsDoomed";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 6;
        binding.m_pAdapter = &Method_1406B1AC0;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AppendDefault<true>()];
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "GetInvalidHealthBarEnt";
        binding.m_pszFunction = "GetInvalidHealthBarEnt";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 6;
        binding.m_pAdapter = &Method_1406B1A60;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AppendDefault<true>()];
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "IsEjecting";
        binding.m_pszFunction = "IsEjecting";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 6;
        binding.m_pAdapter = &Method_1406B1A00;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AppendDefault<false>()];
        binding.m_pszDescription = "Returns if the titanSoul has a valid titan";
        binding.m_pszScriptName = "HasValidTitan";
        binding.m_pszFunction = "Script_HasValidTitan";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 6;
        binding.m_pAdapter = &Method_1406B19A0;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AppendDefault<true>()];
        binding.m_pszDescription = "Gets the titan for this titanSoul entity";
        binding.m_pszScriptName = "GetTitan";
        binding.m_pszFunction = "Script_GetTitan";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 13;
        binding.m_pAdapter = &Method_1406B1940;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AppendDefault<true>()];
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "GetNextCoreChargeAvailable";
        binding.m_pszFunction = "GetNextCoreChargeAvailable";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 1;
        binding.m_pAdapter = &Method_1406B1890;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AppendDefault<true>()];
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "GetCoreChargeExpireTime";
        binding.m_pszFunction = "GetCoreChargeExpireTime";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 1;
        binding.m_pAdapter = &Method_1406B17E0;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AppendDefault<true>()];
        binding.m_pszDescription = "";
        binding.m_pszScriptName = "GetCoreChargeStartTime";
        binding.m_pszFunction = "GetCoreChargeStartTime";
        binding.m_nParamTypesAddress = 0;
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 1;
        binding.m_pAdapter = &Method_1406B1730;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.AppendInitialized();
        binding.m_pszDescription = "Gets a bool network variable on the titan soul (see RegisterNetworkedVariable)";
        ClearParamTypes(binding);
        binding.m_pszScriptName = "GetTitanSoulNetBool";
        binding.m_pszFunction = "Script_GetTitanSoulNetBool";
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 6;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(34);
        binding.m_pAdapter = &Method_1406B16C0;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AddToTailCall()];
        binding.m_pszDescription = "Gets an int network variable on the titan soul (see RegisterNetworkedVariable)";
        ClearParamTypes(binding);
        binding.m_pszScriptName = "GetTitanSoulNetInt";
        binding.m_pszFunction = "Script_GetTitanSoulNetInt";
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 5;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(34);
        binding.m_pAdapter = &Method_1406B1600;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AddToTailCall()];
        binding.m_pszDescription = "Gets a float network variable on the titan soul (see RegisterNetworkedVariable)";
        ClearParamTypes(binding);
        binding.m_pszScriptName = "GetTitanSoulNetFloat";
        binding.m_pszFunction = "Script_GetTitanSoulNetFloat";
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 1;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(34);
        binding.m_pAdapter = &Method_1406B1540;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AddToTailCall()];
        binding.m_pszDescription = "Gets a time (float) network variable on the titan soul (see RegisterNetworkedVariable)";
        ClearParamTypes(binding);
        binding.m_pszScriptName = "GetTitanSoulNetTime";
        binding.m_pszFunction = "Script_GetTitanSoulNetTime";
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 1;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(34);
        binding.m_pAdapter = &Method_1406B1480;
    }
    {
        ScriptFuncBinding& binding = g_TitanSoul_141F309D0.m_Functions.m_pMemory[
            g_TitanSoul_141F309D0.m_Functions.AddToTailCall()];
        binding.m_pszDescription = "Gets an entity network variable on the titan soul (see RegisterNetworkedVariable)";
        ClearParamTypes(binding);
        binding.m_pszScriptName = "GetTitanSoulNetEnt";
        binding.m_pszFunction = "Script_GetTitanSoulNetEnt";
        binding.m_nParamCount = 0;
        binding.m_bIsStatic = 0;
        binding.m_pszReturnType = nullptr;
        binding.m_pszArgTypes = nullptr;
        binding.m_nFlags = 0;
        binding.m_nReturnType = 13;
        binding.m_ParamVec.SetCount(1);
        binding.m_ParamVec.AddToTail(34);
        binding.m_pAdapter = &Method_1406B1410;
    }
}

} // namespace ClientScriptBindings
