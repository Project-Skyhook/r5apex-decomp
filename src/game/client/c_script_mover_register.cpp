#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace MoverBindings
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

} // namespace MoverBindings

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace MoverBindings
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

    template<int alignRemainder>
    FORCEINLINE T& AddToTailCarry(bool init = false)
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        u64 off = (u64)idx * sizeof(T);
        byte* base = reinterpret_cast<byte*>(PointerOps::ThroughCarry(m_pMemory));
        ++m_nSize;
        new (base + off) T(init);
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(PointerOps::ThroughCarry(m_pMemory)) + off);
    }

    template<int alignRemainder, bool useOffset = false>
    FORCEINLINE s32 AddToTail(bool init = false)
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

extern "C" bool g_registered_16A2DEDB8;
extern "C" ScriptClassDesc g_mover_14231FF90;
extern "C" ScriptClassDesc g_parent_141F336F0;
extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" void Adapter_1408FC070();
extern "C" void Adapter_1408FC010();
extern "C" void Adapter_1408FBFC0();
extern "C" void Adapter_1408FBF10();
extern "C" void Adapter_1408FBE60();
extern "C" void Adapter_1408FBE00();
extern "C" void Adapter_1408FBD50();
extern "C" void Adapter_1408FBCE0();
extern "C" void Adapter_1408FBC80();
extern "C" void Adapter_1408FBC20();
extern "C" void Adapter_1408FBB70();
extern "C" void Adapter_1408FBAC0();
extern "C" void Adapter_1408FBA10();
extern "C" void Adapter_1408FB9B0();
extern "C" void Adapter_1408FB900();
extern "C" void Adapter_1408FB850();
}

using namespace MoverBindings;

// @decomp va=0x140892600 symbol=RegisterMover_140892600 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterMover_140892600()
{
    if (g_registered_16A2DEDB8)
        return;
    g_registered_16A2DEDB8 = true;
    auto& desc = g_mover_14231FF90;
    desc.m_pszDescription = "Script Mover";
    desc.m_pszScriptName = "C_ScriptMover";
    desc.m_pszClassName = "C_ScriptMover";
    desc.m_pBaseClass = &g_parent_141F336F0;
    desc.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Get node the train is currently set to stop at";
        b.m_pszScriptName = "Train_GetStopNode";
        b.m_pszFunction = "Script_Train_GetStopNode";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&Adapter_1408FC070;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Returns true if the train is currently moving to a train node";
        b.m_pszScriptName = "Train_IsMovingToTrainNode";
        b.m_pszFunction = "Train_IsMovingToTrainNode";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = (void*)&Adapter_1408FC010;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Stop all movement/rotation immediately";
        b.m_pszScriptName = "NonPhysicsStop";
        b.m_pszFunction = "Script_NonPhysicsStop";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&Adapter_1408FBFC0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Move to a given point over time. Specify total travel time, acceleration time, and deceleration time.";
        b.m_pszScriptName = "NonPhysicsMoveTo";
        b.m_pszFunction = "Script_NonPhysicsMoveTo";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(4);
        b.m_ParamVec.AddToTail(3);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_1408FBF10;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Move to a given point over time. The point is specified in the local space (i.e. relative to our parent), but the movement is linear in world space.";
        b.m_pszScriptName = "NonPhysicsMoveInWorldSpaceToLocalPos";
        b.m_pszFunction = "Script_NonPhysicsMoveInWorldSpaceToLocalPos";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(4);
        b.m_ParamVec.AddToTail(3);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_1408FBE60;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Move with a given starting velocity and apply the given gravity over time";
        b.m_pszScriptName = "NonPhysicsMoveWithGravity";
        b.m_pszFunction = "Script_NonPhysicsMoveWithGravity";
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
        b.m_pAdapter = (void*)&Adapter_1408FBE00;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Rotate to given angles over time. Specify total travel time.";
        b.m_pszScriptName = "NonPhysicsRotateTo";
        b.m_pszFunction = "Script_NonPhysicsRotateTo";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(4);
        b.m_ParamVec.AddToTail(3);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_1408FBD50;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AddToTailCarry<true>();
        b.m_pszDescription = "Rotate around the given axis with the given speed. Use an axis or speed of 0 to stop.";
        b.m_pszScriptName = "NonPhysicsRotate";
        b.m_pszFunction = "Script_NonPhysicsRotate";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(3);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_1408FBCE0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AddToTailCarry<true>();
        b.m_pszDescription = "When set true, will use local positions.";
        b.m_pszScriptName = "NonPhysicsSetMoveModeLocal";
        b.m_pszFunction = "Script_NonPhysicsSetMoveModeLocal";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&Adapter_1408FBC80;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "When set true, will use local rotation.";
        b.m_pszScriptName = "NonPhysicsSetRotateModeLocal";
        b.m_pszFunction = "Script_NonPhysicsSetRotateModeLocal";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&Adapter_1408FBC20;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Get speed train is trying to go at.";
        b.m_pszScriptName = "Train_GetGoalSpeed";
        b.m_pszFunction = "Script_Train_GetGoalSpeed";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Adapter_1408FBB70;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Get time until the train reaches its goal speed.";
        b.m_pszScriptName = "Train_GetTotalTimeToGoalSpeed";
        b.m_pszFunction = "Script_Train_GetTotalTimeToGoalSpeed";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Adapter_1408FBAC0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Get current speed moving to train node.";
        b.m_pszScriptName = "Train_GetCurrentSpeed";
        b.m_pszFunction = "Train_GetCurrentSpeed";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Adapter_1408FBA10;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Get the script_mover_train_node the train was traveling on before it stopped.";
        b.m_pszScriptName = "Train_GetLastNode";
        b.m_pszFunction = "Script_Train_GetLastNode";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&Adapter_1408FB9B0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Get the distance the train was at before it stopped.";
        b.m_pszScriptName = "Train_GetLastDistance";
        b.m_pszFunction = "Script_Train_GetLastDistance";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Adapter_1408FB900;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
        b.m_pszDescription = "Get the speed the train was moving at before it stopped.";
        b.m_pszScriptName = "Train_GetLastSpeed";
        b.m_pszFunction = "Train_GetLastSpeed";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_pAdapter = (void*)&Adapter_1408FB850;
    }
}
