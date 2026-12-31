#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ClientClassBindings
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

} // namespace ClientClassBindings

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace ClientClassBindings
{

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool alt>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (alt)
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

    template<bool alt>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<alt>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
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

    template<bool alt>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<alt>(nAllocationRequested);
        m_nSize += num;
    }

    template<bool alt, bool swap>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector<alt>(1);
        if (swap)
            new (reinterpret_cast<void*>(sizeof(T) * (s64)idx + reinterpret_cast<u64>(m_pMemory))) T();
        else
            new (&m_pMemory[idx]) T();
        return idx;
    }

    template<bool alt>
    FORCEINLINE T& AddToTailCarry()
    {
        s32 idx = m_nSize;
        GrowVector<alt>(1);
        u64 off = (u64)idx * sizeof(T);
        byte* base = reinterpret_cast<byte*>(PointerOps::ThroughCarry(m_pMemory));
        new (base + off) T();
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(PointerOps::ThroughCarry(m_pMemory)) + off);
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

extern "C" bool g_reg_16A2A2200;
extern "C" ScriptClassDesc g_class_1422B7D40;
extern "C" ScriptClassDesc g_base_141F1F350;
extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" void Adapter_14069CB10();
extern "C" void Adapter_14069CA60();
extern "C" void Adapter_14069C9D0();
extern "C" void Adapter_14069C970();
extern "C" void Adapter_14069C410();
extern "C" void Adapter_14069C460();
extern "C" void Adapter_14069C8C0();
extern "C" void Adapter_14069C850();
extern "C" void Adapter_14069C7A0();
extern "C" void Adapter_14069C6F0();
extern "C" void Adapter_14069C6A0();
extern "C" void Adapter_14069C650();
extern "C" void Adapter_14069C5F0();

} // namespace ClientClassBindings
using namespace ClientClassBindings;

// @decomp va=0x140694d20 symbol=Register_C_PropSurvival status=cleaned name=sub_140694d20 subsys=client_entities
extern "C" DECOMP_NOINLINE void Register_C_PropSurvival()
{
    if (g_reg_16A2A2200)
        return;
    g_reg_16A2A2200 = true;
    g_class_1422B7D40.m_pszDescription = "Pickups for survival";
    g_class_1422B7D40.m_pszScriptName = "C_PropSurvival";
    g_class_1422B7D40.m_pszClassName = "C_PropSurvival";
    g_class_1422B7D40.m_pBaseClass = &g_base_141F1F350;
    g_class_1422B7D40.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[g_class_1422B7D40.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Sets the custom int script can put on survival props";
        b.m_pszScriptName = "SetSurvivalInt";
        b.m_pszFunction = "Script_SetSurvivalInt";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_14069CB10;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[g_class_1422B7D40.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "Gets the custom int script can put on survival props";
        b.m_pszScriptName = "GetSurvivalInt";
        b.m_pszFunction = "Script_GetSurvivalInt";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069CA60;
        b.m_nReturnType = 5;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[g_class_1422B7D40.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "Gets the weapon name for a survival pickup";
        b.m_pszScriptName = "GetWeaponName";
        b.m_pszFunction = "GetWeaponName";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C9D0;
        b.m_nReturnType = 34;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[g_class_1422B7D40.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "Sets the weapon name for a survival pickup";
        b.m_pszScriptName = "SetWeaponName";
        b.m_pszFunction = "SetWeaponName";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&Adapter_14069C970;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_ManualFunctions.m_pMemory[g_class_1422B7D40.m_ManualFunctions.AddToTail<false, false>()];
        b.m_pszDescription = "Get an array of mods on this weapon pickup";
        b.m_pszReturnType = "array< string >";
        b.m_pszArgTypes = "";
        b.m_pszScriptName = "GetWeaponMods";
        b.m_pszFunction = "Script_GetMods";
        b.m_b28 = 0;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C410;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_ManualFunctions.m_pMemory[g_class_1422B7D40.m_ManualFunctions.AddToTail<false, false>()];
        b.m_pszDescription = "Set an array of mods on this weapon pickup";
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "array< string > mods";
        b.m_pszScriptName = "SetWeaponMods";
        b.m_pszFunction = "Script_SetMods";
        b.m_b28 = 0;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C460;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[g_class_1422B7D40.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Gets the clip count for a survival weapon pickup";
        b.m_pszScriptName = "GetClipCount";
        b.m_pszFunction = "GetClipCount";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C8C0;
        b.m_nReturnType = 5;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[g_class_1422B7D40.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Sets mods bit field";
        b.m_pszScriptName = "SetWeaponModBitField";
        b.m_pszFunction = "Script_SetModBitField";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.SetCount(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&Adapter_14069C850;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[g_class_1422B7D40.m_Functions.AddToTail<true, true>()];
        b.m_pszDescription = "Gets mods bit field";
        b.m_pszScriptName = "GetWeaponModBitField";
        b.m_pszFunction = "Script_GetModBitField";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C7A0;
        b.m_nReturnType = 5;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.AddToTailCarry<true>();
        b.m_pszDescription = "Gets the integer that represents this survival pickup's custom property";
        b.m_pszScriptName = "GetSurvivalProperty";
        b.m_pszFunction = "GetSurvivalProperty";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C6F0;
        b.m_nReturnType = 5;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.AddToTailCarry<true>();
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetPredictiveHideForPickup";
        b.m_pszFunction = "Script_SetPredictiveHideForPickup";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C6A0;
        b.m_nReturnType = 0;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[Append_140697E40(&g_class_1422B7D40.m_Functions)];
        b.m_pszDescription = "";
        b.m_pszScriptName = "ClearPredictiveHideForPickup";
        b.m_pszFunction = "Script_ClearPredictiveHideForPickup";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C650;
        b.m_nReturnType = 0;
    }

    {
        ScriptFuncBinding& b = g_class_1422B7D40.m_Functions.m_pMemory[Append_140697E40(&g_class_1422B7D40.m_Functions)];
        b.m_pszReturnType = "bool";
        b.m_pszDescription = "";
        b.m_pszScriptName = "HasPredictiveHideForPickup";
        b.m_pszFunction = "Script_HasPredictiveHideForPickup";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszArgTypes = "";
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_14069C5F0;
        b.m_nReturnType = 6;
    }
}
