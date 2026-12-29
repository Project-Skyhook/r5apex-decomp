#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ClientPointCamera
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

} // namespace ClientPointCamera

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ClientPointCamera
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

extern "C" bool g_reg_16A29CD20;
extern "C" ScriptClassDesc g_class_141F2BCF0;
extern "C" ScriptClassDesc g_base_141F30CF0;
extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" void Adapter_14069D370();
extern "C" void Adapter_14069D300();
extern "C" void Adapter_14069D2A0();
extern "C" void Adapter_14069D230();
extern "C" void Adapter_14069D1C0();
extern "C" void Adapter_14069D150();
extern "C" void Adapter_14069D0E0();
extern "C" void Adapter_14069D090();
extern "C" void Adapter_14069CFC0();
extern "C" void Adapter_14069CF20();
extern "C" void Adapter_14069CE70();
extern "C" void Adapter_14069CDD0();

} // namespace ClientPointCamera
using namespace ClientPointCamera;

// @decomp va=0x14068ddc0 symbol=Register_C_PointCamera status=cleaned name=Register_C_PointCamera subsys=client_entities
extern "C" DECOMP_NOINLINE void Register_C_PointCamera()
{
    if (g_reg_16A29CD20)
        return;
    g_reg_16A29CD20 = true;
    g_class_141F2BCF0.m_pszDescription = "Point Camera Client Entity";
    g_class_141F2BCF0.m_pszScriptName = "C_PointCamera";
    g_class_141F2BCF0.m_pszClassName = "C_PointCamera";
    g_class_141F2BCF0.m_pBaseClass = &g_base_141F30CF0;
    g_class_141F2BCF0.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Sets whether this point camera should be active";
        b.m_pszScriptName = "SetActive";
        b.m_pszFunction = "ScriptSetActive";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AppendParameter(6);
        b.m_pAdapter = (void*)&Adapter_14069D370;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.AppendIndexed<true>();
        b.m_pszDescription = "Sets the FOV of this point camera";
        b.m_pszScriptName = "SetFOV";
        b.m_pszFunction = "ScriptSetFOV";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AppendParameter(1);
        b.m_pAdapter = (void*)&Adapter_14069D300;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.AppendIndexed<true>();
        b.m_pszDescription = "Enable or disable fog on this point camera";
        b.m_pszScriptName = "SetFogEnable";
        b.m_pszFunction = "ScriptSetFogEnable";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AppendParameter(6);
        b.m_pAdapter = (void*)&Adapter_14069D2A0;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[g_class_141F2BCF0.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "Render to this render texture id slot when camera is active. Set to -1 to disable.";
        b.m_pszScriptName = "SetMonitorId";
        b.m_pszFunction = "ScriptSetMonitorId";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_14069D230;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[g_class_141F2BCF0.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Sets the exposure override for this camera when used as a monitor.";
        b.m_pszScriptName = "SetMonitorExposure";
        b.m_pszFunction = "ScriptSetMonitorExposure";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_14069D1C0;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[g_class_141F2BCF0.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Sets the far clipping plane distance for this camera when used as a monitor.";
        b.m_pszScriptName = "SetMonitorZFar";
        b.m_pszFunction = "ScriptSetMonitorZFar";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_14069D150;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[g_class_141F2BCF0.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Queues a snapshot of the monitor to the designated render texture id. Calls ClientCodeCallback_MonitorSnapshotDone on completion.";
        b.m_pszScriptName = "QueueMonitorSnapshot";
        b.m_pszFunction = "ScriptQueueMonitorSnapshot";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_14069D0E0;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[g_class_141F2BCF0.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "Dequeues the queued monitor snapshot.";
        b.m_pszScriptName = "DequeueMonitorSnapshot";
        b.m_pszFunction = "ScriptDequeueMonitorSnapshot";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069D090;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[g_class_141F2BCF0.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "Sets the interp target of the camera";
        b.m_pszScriptName = "SetTarget";
        b.m_pszFunction = "Script_SetTarget";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(5);
        b.m_ParamVec.AddToTail(13);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(6);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_14069CFC0;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[g_class_141F2BCF0.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Sets the position target of the camera";
        b.m_pszScriptName = "SetTargetPosition";
        b.m_pszFunction = "Script_SetTargetPosition";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(4);
        b.m_ParamVec.AddToTail(3);
        b.m_ParamVec.AddToTail(6);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_14069CF20;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[Append_140697E40(&g_class_141F2BCF0.m_Functions)];
        b.m_pszDescription = "Sets the interp FOV of the camera";
        b.m_pszScriptName = "SetTargetFOV";
        b.m_pszFunction = "Script_SetTargetFOV";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(4);
        b.m_ParamVec.AddToTail(1);
        b.m_ParamVec.AddToTail(6);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_14069CE70;
    }

    {
        ScriptFuncBinding& b = g_class_141F2BCF0.m_Functions.m_pMemory[Append_140697E40(&g_class_141F2BCF0.m_Functions)];
        b.m_pszDescription = "Sets the interp Angles of the camera";
        b.m_pszScriptName = "SetTargetAngles";
        b.m_pszFunction = "Script_SetTargetAngles";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(4);
        b.m_ParamVec.AddToTail(3);
        b.m_ParamVec.AddToTail(6);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = (void*)&Adapter_14069CDD0;
    }
}
