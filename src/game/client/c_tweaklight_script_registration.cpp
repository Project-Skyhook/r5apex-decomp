// @decomp-flags /GA
// @decomp-remove-flags /GT
// Client script methods for lights whose properties can change at runtime.
#include "tier0/memalloc.h"
#include "tier0/wide_bits.h"
#include "tier1/utl_int_memory.h"
#include <new>

namespace TweakLightScript
{

struct ParamTypeVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE void ReserveParameters(s64 n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(s64 n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = s64(elem + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
};

void ParamTypeVec::Reserve(s64 n) { EnsureCapacity_140317430(this, n); }
void ParamTypeVec::Grow(s64 num) { UtlMem4_Grow(this, num); }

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
                const s64 base = nNewSize - 1;
                result = WideOps::ThroughCarry(base - base % nGrowSize) + nGrowSize;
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

    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<growFirst>(
            m_nAllocCount, m_nGrowSize, nAllocationRequested, sizeof(T));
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
            m_pMemory = static_cast<T*>(MemAlloc_Get()->ReallocImpl(
                m_pMemory, u64(m_nAllocCount) * sizeof(T)));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = static_cast<T*>(MemAlloc_Get()->AllocImpl(nBytes));
        }
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(nAllocationRequested);
        m_nSize += num;
    }

    template<bool growFirst>
    FORCEINLINE T& AppendIndexed()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        const u64 offset = u64(idx) * sizeof(T);
        const u64 origin = WideOps::ThroughCarry(reinterpret_cast<u64>(m_pMemory));
        new (reinterpret_cast<T*>(origin + offset)) T();
        u64 result;
        _addcarry_u64(0, reinterpret_cast<u64>(m_pMemory), offset, &result);
        return *reinterpret_cast<T*>(result);
    }

    template<bool growFirst>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        new (&m_pMemory[idx]) T();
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

using ScriptFuncVec = CUtlVector<ScriptFuncBinding>;

static_assert(sizeof(ScriptFuncBinding) == 0x68, "Script method layout");
static_assert(sizeof(ScriptClassDesc) == 0x78, "Script class layout");
} // namespace TweakLightScript

using namespace TweakLightScript;

struct SQVM_CES;
namespace ScriptNumeric { struct VM; }

extern "C"
{
    extern bool g_bTweakLightRegistered_16A2AC0BC;
    extern ScriptClassDesc g_BaseEntityClassDesc_141F30CF0;
    s32 ScriptFuncVec_AddToTail(CUtlVector<ScriptFuncBinding>* vec);
    extern ScriptClassDesc g_TweakLightClass_1422CAD90;
    s32 SQ_ClientEnt_void_vec1_70c560(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_vec1_70c500(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_flt1_70c490(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_flt1_70c420(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_flt1_70c3b0(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_flt1_70c340(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_flt1_70c2d0(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_bool1_70c270(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_flt1_70c200(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_bool1_70c1a0(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_bool1_70c140(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_int1_70c0d0(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_int1_70c060(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_vec1_70c000(SQVM_CES* vm);
    s32 SQ_ClientEnt_void_flt1_70bf90(SQVM_CES* vm);
    s32 GetVector_14070BEC0(ScriptNumeric::VM* vm);
}

// @decomp va=0x1406dc880 symbol=Register_C_TweakLight_1406DC880 status=cleaned name=Register_C_TweakLight subsys=client_entities
extern "C" DECOMP_NOINLINE void Register_C_TweakLight_1406DC880()
{
    if (g_bTweakLightRegistered_16A2AC0BC)
        return;
    g_bTweakLightRegistered_16A2AC0BC = true;
    g_TweakLightClass_1422CAD90.m_pszDescription = "Light that is tweakable through script- client side";
    g_TweakLightClass_1422CAD90.m_pszScriptName = "C_TweakLight";
    g_TweakLightClass_1422CAD90.m_pszClassName = "C_TweakLight";
    g_TweakLightClass_1422CAD90.m_pBaseClass = &g_BaseEntityClassDesc_141F30CF0;
    g_TweakLightClass_1422CAD90.m_pNext = nullptr;

    {
        const s32 index = g_TweakLightClass_1422CAD90.m_Functions.AddToTail<false>();
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Set the light origin";
        b.m_pszScriptName = "SetTweakLightOrigin";
        b.m_pszFunction = "ScriptSetLightOrigin";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_vec1_70c560);
    }
    {
        const s32 index = g_TweakLightClass_1422CAD90.m_Functions.AddToTail<true>();
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Set the light color";
        b.m_pszScriptName = "SetTweakLightColor";
        b.m_pszFunction = "ScriptSetLightColor";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_vec1_70c500);
    }
    {
        const s32 index = g_TweakLightClass_1422CAD90.m_Functions.AddToTail<true>();
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Set the light brightness";
        b.m_pszScriptName = "SetTweakLightBrightness";
        b.m_pszFunction = "ScriptSetLightBrightness";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_flt1_70c490);
    }
    {
        const s32 index = g_TweakLightClass_1422CAD90.m_Functions.AddToTail<true>();
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Set the light cone (degrees of spread)";
        b.m_pszScriptName = "SetTweakLightCone";
        b.m_pszFunction = "ScriptSetLightCone";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_flt1_70c420);
    }
    {
        const s32 index = g_TweakLightClass_1422CAD90.m_Functions.AddToTail<true>();
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Set the light distance that the light will travel";
        b.m_pszScriptName = "SetTweakLightDistance";
        b.m_pszFunction = "ScriptSetLightDist";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_flt1_70c3b0);
    }
    {
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Set the percentage of the distance that the light will falloff halfway";
        b.m_pszScriptName = "SetTweakLightHalfBrightFrac";
        b.m_pszFunction = "ScriptSetLightHalfBrightFrac";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_flt1_70c340);
    }
    {
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.AppendIndexed<false>();
        b.m_pszDescription = "Set the light inner cone (degrees of spread for inner cone)";
        b.m_pszScriptName = "SetTweakLightInnerCone";
        b.m_pszFunction = "ScriptSetLightInnerCone";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_flt1_70c2d0);
    }
    {
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.AppendIndexed<true>();
        b.m_pszDescription = "Sets if this light should use the pbr falloff or not";
        b.m_pszScriptName = "SetTweakLightPBRFalloff";
        b.m_pszFunction = "ScriptSetLightPBRFalloff";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_bool1_70c270);
    }
    {
        const s32 index = g_TweakLightClass_1422CAD90.m_Functions.AddToTail<false>();
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Sets this lights specular intensity";
        b.m_pszScriptName = "SetTweakLightSpecIntensity";
        b.m_pszFunction = "ScriptSetLightSpecIntensity";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_flt1_70c200);
    }
    {
        const s32 index = g_TweakLightClass_1422CAD90.m_Functions.AddToTail<false>();
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Sets this light to use realtime shadows or not";
        b.m_pszScriptName = "SetTweakLightRealtimeShadows";
        b.m_pszFunction = "ScriptSetLightRealtimeShadows";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_bool1_70c1a0);
    }
    {
        const s32 index = ScriptFuncVec_AddToTail(&g_TweakLightClass_1422CAD90.m_Functions);
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Updates the shadows cast from this light every frame";
        b.m_pszScriptName = "SetTweakLightUpdateShadowsEveryFrame";
        b.m_pszFunction = "ScriptSetLightUpdateEveryFrame";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_bool1_70c140);
    }
    {
        const s32 index = ScriptFuncVec_AddToTail(&g_TweakLightClass_1422CAD90.m_Functions);
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Sets the shadow filter size";
        b.m_pszScriptName = "SetTweakLightShadowFilterSize";
        b.m_pszFunction = "ScriptSetLightShadowFilterSize";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_int1_70c0d0);
    }
    {
        const s32 index = ScriptFuncVec_AddToTail(&g_TweakLightClass_1422CAD90.m_Functions);
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Sets the shadow upres size";
        b.m_pszScriptName = "SetTweakLightShadowUpres";
        b.m_pszFunction = "ScriptSetLightShadowUpres";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_int1_70c060);
    }
    {
        const s32 index = ScriptFuncVec_AddToTail(&g_TweakLightClass_1422CAD90.m_Functions);
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Set the light angles";
        b.m_pszScriptName = "SetTweakLightAngles";
        b.m_pszFunction = "ScriptSetLightAngles";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_vec1_70c000);
    }
    {
        const s32 index = ScriptFuncVec_AddToTail(&g_TweakLightClass_1422CAD90.m_Functions);
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Set emission radius";
        b.m_pszScriptName = "SetLightEmitRadius";
        b.m_pszFunction = "ScriptSetLightEmitRadius";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.ReserveParameters(1);
        b.m_ParamVec.AddToTail(1);
        b.m_pAdapter = reinterpret_cast<void*>(&SQ_ClientEnt_void_flt1_70bf90);
    }
    {
        const s32 index = ScriptFuncVec_AddToTail(&g_TweakLightClass_1422CAD90.m_Functions);
        ScriptFuncBinding& b = g_TweakLightClass_1422CAD90.m_Functions.m_pMemory[index];
        b.m_pszDescription = "Get the light origin";
        b.m_pszScriptName = "GetTweakLightOrigin";
        b.m_pszFunction = "ScriptGetLightOrigin";
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        b.m_pAdapter = reinterpret_cast<void*>(&GetVector_14070BEC0);
    }
}
