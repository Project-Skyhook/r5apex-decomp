// Server world: registers the CPlayerDecoy entity script class description.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ServerClass_CPlayerDecoy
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

} // namespace ServerClass_CPlayerDecoy

namespace ServerClass_CPlayerDecoy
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
    FORCEINLINE T* AppendBinding(bool indexed)
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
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
        T* memory = m_pMemory;
        T::Init(&memory[idx]);
        return &m_pMemory[idx];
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
extern "C" ScriptClassDesc g_Class_142392920;
extern "C" ScriptClassDesc g_Class_1423A2C40;
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" bool g_Registered_16A315978;

extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" void Method_140C8D6E0();
extern "C" void Method_140C8D690();
extern "C" void Method_140C8D5F0();
extern "C" void Method_140C8D580();
extern "C" void Method_140C8D4E0();
extern "C" void Method_140C8D480();
extern "C" void Method_140C8D3F0();
extern "C" void Method_140C8D340();
extern "C" void Method_140C8D2C0();
extern "C" void Method_140C8D220();
extern "C" void Method_140C8D180();
extern "C" void Method_140C8D0E0();
extern "C" void Method_140C8D070();

}
using namespace ServerClass_CPlayerDecoy;


using Method = void (*)();
template<bool Indexed, bool Inline, bool UseAlternate, int type, int count, int... Args>
static FORCEINLINE void AddMethod(const char* methodName, const char* nativeName, const char* help,
                                  const char* ret, const char* params, Method callback)
{
    ScriptClassDesc& desc = g_Class_142392920;
    ScriptFuncBinding& b = Inline ? *desc.m_Functions.AppendBinding<!UseAlternate>(Indexed)
                                  : desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
    b.m_pszDescription = help;
    if (!ret)
    {
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
    }
    else
    {
        b.m_b28 = 0;
    }
    b.m_pszReturnType = ret;
    b.m_pszArgTypes = params;
    b.m_pszScriptName = methodName;
    b.m_pszFunction = nativeName;
    b.m_nFlags = count;
    if (type != 33)
        b.m_nReturnType = type;
    if (sizeof...(Args))
    {
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, sizeof...(Args));
        int added[] = { 0, (b.m_ParamVec.AddToTail(Args), 0)... };
    }
    b.m_pAdapter = reinterpret_cast<void*>(callback);
}

// @decomp va=0x140bd73a0 symbol=Register_CPlayerDecoy_140BD73A0 status=cleaned name=Script_RegisterServerPlayerDecoyClassFuncs subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CPlayerDecoy_140BD73A0()
{
    bool& initialized = g_Registered_16A315978;
    ScriptClassDesc& desc = g_Class_142392920;
    ScriptClassDesc& parent = g_Class_1423A2C40;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = "CPlayerDecoy";
    const char* description = "The player decoy entity.";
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

    AddMethod<false, true, false, 0, 0>("Decoy_Die", "Die", "Kill the player decoy and dissolve at the same time.", nullptr, nullptr, Method_140C8D6E0);
    AddMethod<false, true, false, 0, 0>("Decoy_Dissolve", "Dissolve", "Dissolve out the player decoy without killing it.", nullptr, nullptr, Method_140C8D690);
    AddMethod<true, true, true, 0, 0, 6>("SetFriendlyFire", "SetFriendlyFire", "Sets whether friendly fire is enabled or disabled for this player decoy (default enabled).", nullptr, nullptr, Method_140C8D5F0);
    AddMethod<true, true, true, 6, 0>("GetFriendlyFire", "GetFriendlyFire", "Returns true if friendly fire is enabled for this player decoy", nullptr, nullptr, Method_140C8D580);
    AddMethod<true, true, true, 0, 0, 6>("SetLandSplash", "SetLandSplash", "Sets whether splashes out when it lands from airborne state (default disabled).", nullptr, nullptr, Method_140C8D4E0);
    AddMethod<false, true, true, 6, 0>("GetLandSplash", "GetLandSplash", "Returns true if land splash is enabled for this player decoy", nullptr, nullptr, Method_140C8D480);
    AddMethod<false, true, false, 0, 0, 1>("SetTimeout", "SetTimeout", "Set timeout in seconds. When timeout finishes the decoy dies. Default is -1 (no timeout)", nullptr, nullptr, Method_140C8D3F0);
    AddMethod<false, true, false, 0, 0, 1>("SetJumpDelay", "SetJumpDelay", "Sets the delay for when the decoy jumps after created in air", nullptr, nullptr, Method_140C8D340);
    AddMethod<false, true, false, 0, 0, 1>("SetFlickerRate", "SetFlickerRate", "Sets the rate at which the decoy flickers after created", nullptr, nullptr, Method_140C8D2C0);
    AddMethod<false, true, false, 0, 0, 6>("SetEnableRandomLanding", "SetEnableRandomLanding", "Lets the decoy land in slide or sprint", nullptr, nullptr, Method_140C8D220);
    AddMethod<false, true, false, 0, 0, 6>("SetKillOnCollision", "SetKillOnCollision", "Sets whether or not the decoy dies on collisions", nullptr, nullptr, Method_140C8D180);
    AddMethod<false, false, false, 0, 0, 6>("SetPlayerOneHits", "SetPlayerOneHits", "Sets whether or not the decoy is killed in 1 shot by a player", nullptr, nullptr, Method_140C8D0E0);
    AddMethod<false, false, false, 0, 0, 1>("SetDecoyRandomPulseRateMax", "SetDecoyRandomPulseRateMax", "Sets max rate the decoy can pulse at. Randomly pulses at around this rate on the minimap", nullptr, nullptr, Method_140C8D070);
}
