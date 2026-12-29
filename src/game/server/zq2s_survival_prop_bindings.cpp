// Server world: registers the CPropSurvival entity script class description.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ServerClass_CPropSurvival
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

} // namespace ServerClass_CPropSurvival

namespace ServerClass_CPropSurvival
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
extern "C" ScriptClassDesc g_Class_1423A31D8;
extern "C" ScriptClassDesc g_Class_1427A6D60;
extern "C" ScriptClassDesc g_Class_1427BC280;
extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" bool g_Registered_16A334558;
extern "C" void Method_140E69A50();
extern "C" void Method_140E699A0();
extern "C" void Method_140E69910();
extern "C" void Method_140E69850();
extern "C" void Method_140E697F0();
extern "C" void Method_140E5CEB0();
extern "C" void Method_140E5CF00();
extern "C" void Method_140E69740();
extern "C" void Method_140E696A0();
extern "C" void Method_140E69600();
extern "C" void Method_140E69550();
extern "C" void Method_140E694A0();
extern "C" void Method_140E69400();
}
using namespace ServerClass_CPropSurvival;


using Method = void (*)();
template<bool Indexed, bool Inline, bool UseAlternate, int type, int count, int... Args>
static FORCEINLINE void AddMethod(const char* methodName, const char* nativeName, const char* help,
                                  const char* ret, const char* params, Method callback)
{
    ScriptClassDesc& desc = g_Class_1427A6D60;
    auto& functions = type == 33 ? desc.m_ManualFunctions : desc.m_Functions;
    ScriptFuncBinding& b = Inline ? *functions.AppendBinding<!UseAlternate>(Indexed)
                                  : functions.m_pMemory[Append_140697E40(&functions)];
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
        b.m_ParamVec.SetCount(sizeof...(Args));
        int added[] = { 0, (b.m_ParamVec.AddToTail(Args), 0)... };
    }
    b.m_pAdapter = reinterpret_cast<void*>(callback);
}

// @decomp va=0x140df5ca0 symbol=Register_CPropSurvival_140DF5CA0 status=cleaned name=sub_140df5ca0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CPropSurvival_140DF5CA0()
{
    bool& initialized = g_Registered_16A334558;
    ScriptClassDesc& desc = g_Class_1427A6D60;
    ScriptClassDesc& parent = g_Class_1427BC280;
    ScriptClassDesc* next = &g_Class_1423A31D8;
    const char* className = "CPropSurvival";
    const char* description = "Prop for survival pickups";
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

    AddMethod<false, true, false, 0, 0, 5>("SetSurvivalInt", "Script_SetSurvivalInt", "Sets the custom int script can put on survival props", nullptr, nullptr, Method_140E69A50);
    AddMethod<false, true, false, 5, 0>("GetSurvivalInt", "Script_GetSurvivalInt", "Gets the custom int script can put on survival props", nullptr, nullptr, Method_140E699A0);
    AddMethod<false, true, false, 0, 0, 6>("SetNetworkDistanceCull", "Script_SetNetworkDistanceCull", "Sets whether this survival prop can be culled for network transmit. See sv_distanceCull", nullptr, nullptr, Method_140E69910);
    AddMethod<false, true, true, 34, 0>("GetWeaponName", "GetWeaponName", "Gets the weapon name for a survival pickup", nullptr, nullptr, Method_140E69850);
    AddMethod<false, true, true, 0, 0, 34>("SetWeaponName", "SetWeaponName", "Sets the weapon name for a survival pickup", nullptr, nullptr, Method_140E697F0);
    AddMethod<false, true, true, 33, 0>("GetWeaponMods", "Script_GetMods", "Get an array of mods on this weapon pickup", "array< string >", "", Method_140E5CEB0);
    AddMethod<true, true, true, 33, 0>("SetWeaponMods", "Script_SetMods", "Set an array of mods on this weapon pickup", "void", "array< string > mods", Method_140E5CF00);
    AddMethod<true, true, true, 5, 0>("GetClipCount", "GetClipCount", "Gets the clip count for a survival weapon pickup", nullptr, nullptr, Method_140E69740);
    AddMethod<true, true, false, 0, 0, 5>("SetClipCount", "SetClipCount", "Sets the clip count for a survival weapon pickup", nullptr, nullptr, Method_140E696A0);
    AddMethod<false, true, false, 0, 0, 5>("SetWeaponModBitField", "Script_SetModBitField", "Sets mods bit field", nullptr, nullptr, Method_140E69600);
    AddMethod<false, true, false, 5, 0>("GetWeaponModBitField", "Script_GetModBitField", "Gets mods bit field", nullptr, nullptr, Method_140E69550);
    AddMethod<false, false, false, 5, 0>("GetSurvivalProperty", "GetSurvivalProperty", "Gets the integer that represents this survival pickup's custom property", nullptr, nullptr, Method_140E694A0);
    AddMethod<false, false, false, 0, 0, 5>("SetSurvivalProperty", "SetSurvivalProperty", "Sets the integer that represents this survival pickup's custom property", nullptr, nullptr, Method_140E69400);
}
