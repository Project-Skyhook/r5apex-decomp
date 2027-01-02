// Registers the CPropDoor entity script class.
#include <intrin.h>
#include <new>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/memalloc.h"
#include "tier0/wide_bits.h"
#include "tier1/utl_int_memory.h"

namespace ScriptNumeric { struct VM; }
struct SQVMPart;

namespace ScriptClass_CPropDoor
{


extern "C" IMemAlloc* CreateGlobalMemAlloc();
static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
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
            while (WideOps::ThroughSimd(nAllocationCount) < nNewSize)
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
            m_pMemory = (T*)GetMemAlloc()->ReallocImpl(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->AllocImpl(nBytes);
        }
    }

    template<bool alignRemainder>
    FORCEINLINE u64 AppendAtByteOffset()
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        ++m_nSize;
        u64 offset = u64(idx) * sizeof(T);
        byte* base = (byte*)WideOps::ThroughCarry((u64)m_pMemory);
        new (base + offset) T();
        return offset;
    }

    template<bool alignRemainder>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        T* location = &m_pMemory[idx];
        ++m_nSize;
        new (location) T();
        return idx;
    }
};

static_assert(sizeof(ScriptFuncBinding) == 0x68, "Script binding size");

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

extern "C" void SQ_InsertHashPair(u64, u64);
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" ScriptClassDesc g_Class_1427BC280;
extern "C" ScriptClassDesc g_Class_142364D00;
extern "C" bool g_Registered_16A30B258;
extern "C" s32 SQ_ApplyInstance_140BC9990(ScriptNumeric::VM*);
extern "C" s32 SQ_ApplyInstance_140BC9910(ScriptNumeric::VM*);
extern "C" s32 SQBind_EntityCallB7E6A0(SQVMPart*);
extern "C" s32 SQBind_EntityCheckB7E870(SQVMPart*);
extern "C" s32 SQBind_EntityCheckB7E360(SQVMPart*);
extern "C" s32 SQBind_EntityGetOwnerB7E380(SQVMPart*);
}
using namespace ScriptClass_CPropDoor;

// @decomp va=0x140b7e890 symbol=Register_CPropDoor_140B7E890 status=cleaned name=sub_140b7e890 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CPropDoor_140B7E890()
{
    bool& initialized = g_Registered_16A30B258;
    ScriptClassDesc& desc = g_Class_142364D00;
    ScriptClassDesc& parent = g_Class_1427BC280;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = "CPropDoor";
    const char* description = "Code Door Entity";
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
        SQ_InsertHashPair(hash, reinterpret_cast<u64>(&desc));
    }

    {
        const s32 index = desc.m_Functions.AddToTail<false>();
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[index];
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "entity activatorOrNull";
        b.m_pszScriptName = "OpenDoor";
        b.m_pszFunction = "Script_OpenDoor";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(0xd);
        b.m_pAdapter = (void*)&SQ_ApplyInstance_140BC9990;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<false>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "entity activatorOrNull";
        b.m_pszScriptName = "CloseDoor";
        b.m_pszFunction = "Script_CloseDoor";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(0xd);
        b.m_pAdapter = (void*)&SQ_ApplyInstance_140BC9910;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "bool state";
        b.m_pszScriptName = "SetDoorLocked";
        b.m_pszFunction = "Script_SetDoorLocked";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&SQBind_EntityCallB7E6A0;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<false>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetDoorIsLocked";
        b.m_pszFunction = "Script_GetDoorIsLocked";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = (void*)&SQBind_EntityCheckB7E870;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "bool";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "IsDoorOpen";
        b.m_pszFunction = "Script_IsDoorOpen";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = (void*)&SQBind_EntityCheckB7E360;
    }

    {
        u64 offset = desc.m_Functions.AppendAtByteOffset<true>();
        byte* base = (byte*)desc.m_Functions.m_pMemory;
        ScriptFuncBinding& b = *reinterpret_cast<ScriptFuncBinding*>(base + offset);
        b.m_pszDescription = "Get the attached door on a double door";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "entity";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetOppositeDoor";
        b.m_pszFunction = "Script_GetOppositeDoor";
        b.m_nFlags = 0;
        b.m_nReturnType = 0xd;
        b.m_pAdapter = (void*)&SQBind_EntityGetOwnerB7E380;
    }
}
