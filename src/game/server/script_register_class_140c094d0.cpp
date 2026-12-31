#include "tier0/pointer_bits.h"
#include "tier0/wide_bits.h"
// Registers CPlayerWaypoint script class and methods.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

inline void* operator new(size_t, void* p) noexcept { return p; }
inline void operator delete(void*, void*) noexcept {}

namespace AgSReg_140C094D0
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
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = WideOps::ThroughCarry<s64>((s64)(m_Size + 1) - m_nCapacity);
        if (num > 0) ParamVec_Grow_1401e9c50(this, num);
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
                nAllocationCount += nAllocationCount;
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
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }
    template<bool growFirst>
    FORCEINLINE s32 AddToTailCarry()
    {
        s32 idx = m_nSize;
        s64 required = (s64)(idx + 1);
        if (required - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(required);
        ++m_nSize;
        u64 off = (u64)idx * sizeof(T);
        byte* base = reinterpret_cast<byte*>(PointerOps::ThroughCarry(m_pMemory));
        new (base + off) T();
        return idx;
    }

    template<bool growFirst, bool useOffset = false>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        s64 req = (s64)(idx + 1);
        if (req - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(req);
        void* loc;
        if (useOffset)
        {
            T* ptr = m_pMemory;
            u64 off = (u64)idx * sizeof(T);
            loc = (void*)((s64)ptr + off);
        }
        else
            loc = &m_pMemory[idx];
        ++m_nSize;
        new (loc) T();
        return idx;
    }
};

struct ScriptClassDesc
{
    const char* m_pszScriptName;
    const char* m_pszClassName;
    const char* m_pszDescription;
    ScriptClassDesc* m_pBaseClass;
    CUtlVector<ScriptFuncBinding> m_Functions;
    CUtlVector<ScriptFuncBinding> m_ManualFunctions;
    u8 m_pad60[0x10];
    void* m_pNext;
};

extern "C" bool g_Registered_16A315CD0;
extern "C" ScriptClassDesc g_Class_142391D40;
extern "C" ScriptClassDesc g_Base_1423A29D0;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" void RegisterDescriptor_1410987F0(u64, ScriptClassDesc*);
extern "C" s32 AddToTail_140697E40(CUtlVector<ScriptFuncBinding>* vec);
extern "C" void Adapter_140C8A6D0();
extern "C" void Adapter_140C8A780();
extern "C" void Adapter_140C8A810();
extern "C" void Adapter_140C8A8C0();
extern "C" void Adapter_140C8A990();
extern "C" void Adapter_140C8AA60();
extern "C" void Adapter_140C8AB50();
extern "C" void Adapter_140C8AC30();
extern "C" void Adapter_140C8AD20();
extern "C" void Adapter_140C8AE40();
extern "C" void Adapter_140C8AF00();
extern "C" void Adapter_140C8AF90();
extern "C" void Adapter_140C8B040();
extern "C" void Adapter_140C8B0F0();
extern "C" void Adapter_140C8B190();
extern "C" void Adapter_140C8B230();
extern "C" void Adapter_140C8B2D0();
extern "C" void Adapter_140C8B350();
extern "C" void Adapter_140C8B3D0();
extern "C" void Adapter_140C8B450();
extern "C" void Adapter_140C8B4D0();
extern "C" void Adapter_140C8B550();
extern "C" void Adapter_140C8B5C0();
extern "C" void Adapter_140C8B650();
extern "C" void Adapter_140C8B6F0();
extern "C" void Adapter_140C8B790();
extern "C" void Adapter_140C8B840();
} // namespace AgSReg_140C094D0
using namespace AgSReg_140C094D0;

// @decomp va=0x140c094d0 symbol=Script_RegisterClass_140C094D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Script_RegisterClass_140C094D0()
{
    if (g_Registered_16A315CD0)
        return;
    g_Registered_16A315CD0 = true;
    ScriptClassDesc& desc = g_Class_142391D40;
    desc.m_pszDescription = "Player Waypoint";
    desc.m_pszScriptName = "CPlayerWaypoint";
    desc.m_pszClassName = "CPlayerWaypoint";
    desc.m_pBaseClass = &g_Base_1423A29D0;
    desc.m_pNext = &g_Next_1423A31D8;
    u64 hash = 0;
    for (const char* p = "CPlayerWaypoint"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true>()];
        b.m_pszArgTypes = "int teamNum";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetOnlyTransmitToSingleTeam";
        b.m_pszFunction = "SetOnlyTransmitToSingleTeam";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8B840;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true>()];
        b.m_pszArgTypes = "entity player";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetOnlyTransmitToOnePlayer";
        b.m_pszFunction = "SetOnlyTransmitToOnePlayer";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&Adapter_140C8B790;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszArgTypes = "int bitfield";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointBitfield";
        b.m_pszFunction = "SetWaypointBitfield";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8B6F0;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszArgTypes = "string customType";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointCustomType";
        b.m_pszFunction = "SetWaypointCustomType";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Adapter_140C8B650;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, true>()];
        b.m_pszArgTypes = "int index, entity ent";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointEntity";
        b.m_pszFunction = "SetWaypointEntity";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&Adapter_140C8B5C0;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCarry<true>()];
        b.m_pszArgTypes = "int index, vector vec";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointVector";
        b.m_pszFunction = "SetWaypointVector";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&Adapter_140C8B550;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTailCarry<false>()];
        b.m_pszArgTypes = "int index, float gametimeVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointGametime";
        b.m_pszFunction = "SetWaypointGametime";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_140C8B4D0;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true>()];
        b.m_pszArgTypes = "int index, int intVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointInt";
        b.m_pszFunction = "SetWaypointInt";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8B450;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, true>()];
        b.m_pszArgTypes = "int index, float floatVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointFloat";
        b.m_pszFunction = "SetWaypointFloat";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_140C8B3D0;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszArgTypes = "int index, string stringVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointString";
        b.m_pszFunction = "SetWaypointString";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Adapter_140C8B350;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszArgTypes = "int index, asset assetVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointAsset";
        b.m_pszFunction = "SetWaypointAsset";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Adapter_140C8B2D0;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszArgTypes = "int packedVal";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointObjectivePackedInt";
        b.m_pszFunction = "SetWaypointObjectivePackedInt";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8B230;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszArgTypes = "string groupName";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointGroupName";
        b.m_pszFunction = "SetWaypointGroupName";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Adapter_140C8B190;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszArgTypes = "int flags";
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetWaypointGroupFlags";
        b.m_pszFunction = "SetWaypointGroupFlags";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8B0F0;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszScriptName = "GetWaypointType";
        b.m_pszFunction = "GetWaypointType";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Adapter_140C8B040;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszScriptName = "GetWaypointBitfield";
        b.m_pszFunction = "GetWaypointBitfield";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Adapter_140C8AF90;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszReturnType = "string";
        b.m_pszScriptName = "GetWaypointCustomType";
        b.m_pszFunction = "GetWaypointCustomType";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = (void*)&Adapter_140C8AF00;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszReturnType = "entity";
        b.m_pszScriptName = "GetWaypointEntity";
        b.m_pszFunction = "GetWaypointEntity";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8AE40;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszReturnType = "vector";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointVector";
        b.m_pszFunction = "GetWaypointVector";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8AD20;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetWaypointGametime";
        b.m_pszFunction = "GetWaypointGametime";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8AC30;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszReturnType = "int";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointInt";
        b.m_pszFunction = "GetWaypointInt";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8AB50;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "float";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetWaypointFloat";
        b.m_pszFunction = "GetWaypointFloat";
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8AA60;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "string";
        b.m_pszArgTypes = "int index";
        b.m_pszScriptName = "GetWaypointString";
        b.m_pszFunction = "GetWaypointString";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8A990;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszReturnType = "asset";
        b.m_pszDescription = "";
        b.m_pszScriptName = "GetWaypointAsset";
        b.m_pszFunction = "GetWaypointAsset";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "int index";
        b.m_nFlags = 0;
        b.m_nReturnType = 41;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        ParamVec_Init_140317430(pv, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_140C8A8C0;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszScriptName = "GetWaypointObjectivePackedInt";
        b.m_pszFunction = "GetWaypointObjectivePackedInt";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Adapter_140C8A810;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszScriptName = "GetWaypointGroupName";
        b.m_pszFunction = "GetWaypointGroupName";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "string";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = (void*)&Adapter_140C8A780;
    }
    { ScriptFuncBinding& b = desc.m_Functions.m_pMemory[AddToTail_140697E40(&desc.m_Functions)];
        b.m_pszScriptName = "GetWaypointGroupFlags";
        b.m_pszFunction = "GetWaypointGroupFlags";
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "int";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Adapter_140C8A6D0;
    }
}
