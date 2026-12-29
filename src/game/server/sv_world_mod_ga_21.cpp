// Server world: registers the CTeamSpawnPoint entity script class description.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ServerClass_CTeamSpawnPoint
{

static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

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
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void EnsureCapacity_140317430(void* vec, s64 cap);
extern "C" void UtlMem4_Grow(void* vec, s64 num);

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

    static FORCEINLINE void Init(ScriptFuncBinding* entry)
    {
        entry->m_ParamVec.m_pMemory = nullptr;
        entry->m_ParamVec.m_nCapacity = 0;
        entry->m_ParamVec.m_nGrowSize = 0;
        entry->m_ParamVec.m_Size = 0;
        entry->m_pszFunction = nullptr;
        entry->m_pszDescription = nullptr;
        entry->m_pszReturnType = nullptr;
        entry->m_pszArgTypes = nullptr;
        entry->m_b28 = 1;
        entry->m_bIsStatic = 0;
        entry->m_nReturnType = 0x21;
        entry->m_pParamTypes = nullptr;
        entry->m_nParamCount = 0;
    }
};

} // namespace ServerClass_CTeamSpawnPoint

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ServerClass_CTeamSpawnPoint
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
            u64 nBytes = ByteOffset((u64)m_nAllocCount * sizeof(T));
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool alignRemainder>
    FORCEINLINE T* AppendBinding(bool indexed)
    {
        const s32 idx = m_nSize;
        s64 required = m_nSize + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        ++m_nSize;
        if (indexed)
        {
            size_t offset = size_t(idx) * sizeof(T);
            u64 storage;
            _addcarry_u64(0, 0, u64(m_pMemory), &storage);
            T::Init(reinterpret_cast<T*>(storage + offset));
            u64 current;
            _addcarry_u64(0, 0, u64(m_pMemory), &current);
            return reinterpret_cast<T*>(current + offset);
        }
        T::Init(reinterpret_cast<T*>(size_t(idx) * sizeof(T) + u64(m_pMemory)));
        return reinterpret_cast<T*>(size_t(idx) * sizeof(T) + u64(m_pMemory));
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

extern "C" void SQ_InsertHashPair(u64, ScriptClassDesc*);
extern "C" ScriptClassDesc g_Class_1423A29D0;
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" ScriptClassDesc g_Class_1427BC380;
extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" bool g_Registered_16A335790;
extern "C" void Method_140E67300();
extern "C" void Method_140E67230();
extern "C" void Method_140E67160();
extern "C" void Method_140E67090();
extern "C" void Method_140E66FC0();
extern "C" void Method_140E5D410();
extern "C" void Method_140E66EB0();
extern "C" void Method_140E66DA0();
extern "C" void Method_140E66CF0();
extern "C" void Method_140E66C90();
}
using namespace ServerClass_CTeamSpawnPoint;


using Method = void (*)();
template<bool Indexed, bool Inline, bool UseAlternate, int type, int count, int... Args>
static FORCEINLINE void AddMethod(const char* methodName, const char* nativeName, const char* help,
                                  const char* ret, const char* params, Method callback)
{
    ScriptClassDesc& desc = g_Class_1427BC380;
    auto& functions = ret ? desc.m_ManualFunctions : desc.m_Functions;
    ScriptFuncBinding& b = Inline ? *functions.AppendBinding<!UseAlternate>(Indexed)
                                  : functions.m_pMemory[Append_140697E40(&functions)];
    new (&b.m_pszDescription) const char*(help);
    b.m_pParamTypes = ret ? "." : nullptr;
    b.m_nParamCount = 0;
    b.m_bIsStatic = 0;
    b.m_pszReturnType = ret;
    b.m_pszArgTypes = params;
    b.m_pszScriptName = methodName;
    b.m_pszFunction = nativeName;
    b.m_nFlags = count;
    if (type != 33)
        b.m_nReturnType = type;
    if (sizeof...(Args))
    {
        b.m_ParamVec.SetCount(sizeof...(Args));
        int added[] = { 0, (b.m_ParamVec.AddToTail(Args), 0)... };
    }
    b.m_pAdapter = reinterpret_cast<void*>(callback);
}

// @decomp va=0x140e14330 symbol=Register_CTeamSpawnPoint_140E14330 status=cleaned name=Script_RegisterServerSpawnpointClassFuncs subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CTeamSpawnPoint_140E14330()
{
    bool& initialized = g_Registered_16A335790;
    ScriptClassDesc& desc = g_Class_1427BC380;
    ScriptClassDesc& parent = g_Class_1423A29D0;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = "CTeamSpawnPoint";
    const char* description = "Spawnpoint";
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
        SQ_InsertHashPair(hash, &desc);
    }

    {
        ScriptFuncBinding& b = *desc.m_Functions.AppendBinding<true>(false);
        b.m_pszDescription = "Determines whether the spawnpoint is visible to any enemy players of the given team";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszScriptName) const char*("IsVisibleToEnemies");
        b.m_pszFunction = "ScriptIsVisibleToEnemies";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Method_140E67300;
    }
    {
        ScriptFuncBinding& b = *desc.m_Functions.AppendBinding<true>(false);
        b.m_pszDescription = "Returns the nearby enemies scored by distance using spawnpoint_near_dist and spawnpoint_far_dist";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszScriptName) const char*("NearbyEnemyScore");
        b.m_pszFunction = "ScriptNearbyEnemyScore";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Method_140E67230;
    }
    {
        ScriptFuncBinding& b = *desc.m_Functions.AppendBinding<false>(false);
        b.m_pszDescription = "Returns the distance of the nearest enemy";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszScriptName) const char*("NearbyEnemyDistance");
        b.m_pszFunction = "ScriptNearestEnemyDistance";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Method_140E67160;
    }
    {
        ScriptFuncBinding& b = *desc.m_Functions.AppendBinding<false>(true);
        b.m_pszDescription = "Returns the nearby allies scored by distance using spawnpoint_near_dist and spawnpoint_far_dist";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszScriptName) const char*("NearbyAllyScore");
        b.m_pszFunction = "ScriptNearbyAllyScore";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Method_140E67090;
    }
    {
        ScriptFuncBinding& b = *desc.m_Functions.AppendBinding<false>(true);
        b.m_pszDescription = "Returns the distance of the nearest ally";
        b.m_pParamTypes = nullptr;
        new (&b.m_pszScriptName) const char*("NearbyAllyDistance");
        b.m_pszFunction = "ScriptNearestAllyDistance";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
        b.m_ParamVec.SetCount(2);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Method_140E66FC0;
    }
    AddMethod<false, true, false, 39, 0>("GetRatingData", "ScriptGetRatingData", "Returns table of spawn point rating data", "table", "", Method_140E5D410);
    AddMethod<false, true, false, 1, 0, 5, 5, 1, 1>("CalculateRating", "CalculateRating", "Calculate the final rating and with additional value from script", nullptr, nullptr, Method_140E66EB0);
    AddMethod<false, true, false, 1, 0, 5, 5, 1, 1>("CalculateRatingDontCache", "CalculateRatingDontCache", "Calculate the final rating, but don't use or modify saved state from earlier calls this frame", nullptr, nullptr, Method_140E66DA0);
    AddMethod<false, true, false, 1, 0>("CalculateFrontlineRating", "CalculateFrontlineRating", "Calculate frontline rating", nullptr, nullptr, Method_140E66CF0);
    AddMethod<false, false, false, 6, 0>("IsOccupied", "ScriptIsOccupied", "Determines whether any entities are inside of this spawnpoint", nullptr, nullptr, Method_140E66C90);
}
