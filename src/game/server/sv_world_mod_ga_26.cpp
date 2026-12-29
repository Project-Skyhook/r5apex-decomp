// Server world: registers the CSpawner entity script class description.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

extern "C" const char SpawnerName_1415761A0[];
namespace ServerClass_CSpawner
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

} // namespace ServerClass_CSpawner

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ServerClass_CSpawner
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

extern "C" void RegisterDescriptor_1410987F0(u64, ScriptClassDesc*);
extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" ScriptClassDesc g_Class_1427BC480;
extern "C" ScriptClassDesc g_Class_1423A29D0;
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" bool g_Registered_16A335FB4;
extern "C" void Method_140C8B040();
extern "C" void Method_140E67FA0();
extern "C" void Method_140E68030();
extern "C" void Method_140E68100();
extern "C" void Method_140E681A0();
extern "C" void Method_140E68220();
}
using namespace ServerClass_CSpawner;

// @decomp va=0x140e0b1a0 symbol=Register_CSpawner_140E0B1A0 status=cleaned name=Register_CSpawner subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CSpawner_140E0B1A0()
{
    bool& initialized = g_Registered_16A335FB4;
    ScriptClassDesc& desc = g_Class_1427BC480;
    ScriptClassDesc& parent = g_Class_1423A29D0;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = SpawnerName_1415761A0;
    const char* description = "";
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
        RegisterDescriptor_1410987F0(hash, &desc);
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Spawn the entity associated with this spawner";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "SpawnEntity";
        b.m_pszFunction = "SpawnEntity";
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&Method_140E68220;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Return the number of times SpawnEntity() has been called";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetSpawnCount";
        b.m_pszFunction = "GetSpawnCount";
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&Method_140C8B040;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false>()];
        b.m_pszDescription = "Set a script callback that will be called each time this spawner spawns something";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "void functionref( entity spawned ) spawnCallback";
        b.m_pszScriptName = "SetSpawnCallback";
        b.m_pszFunction = "SetSpawnCallback";
        b.m_nFlags = 0;
        b.m_nReturnType = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(35);
        b.m_pAdapter = (void*)&Method_140E681A0;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Return the class name of the entity that will be spawned by this spawner";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetSpawnEntityClassName";
        b.m_pszFunction = "GetSpawnEntityClassName";
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        b.m_pAdapter = (void*)&Method_140E68100;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Return a table of the key-values that will be applied to the spawned entity";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "table";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetSpawnEntityKeyValues";
        b.m_pszFunction = "GetSpawnEntityKeyValues";
        b.m_nFlags = 0;
        b.m_nReturnType = 36;
        b.m_pAdapter = (void*)&Method_140E68030;
    }

    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true>()];
        b.m_pszDescription = "Return the model key as an asset.";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "asset";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetSpawnerModelName";
        b.m_pszFunction = "GetSpawnerModelName";
        b.m_nFlags = 0;
        b.m_nReturnType = 41;
        b.m_pAdapter = (void*)&Method_140E67FA0;
    }
}
