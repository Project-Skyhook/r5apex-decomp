// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <emmintrin.h>

namespace W10RegFx
{

struct ParamVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE void SetCount(int n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(int n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        s64 elem = m_Size;
        s64 num = (s64)(m_Size + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;   // +0x00
    const char* m_pszFunction;     // +0x08
    const char* m_pszDescription;  // +0x10
    const char* m_pszReturnType;   // +0x18
    const char* m_pszArgTypes;     // +0x20
    u8          m_b28;             // +0x28
    u8          m_bIsStatic;       // +0x29
    u8          pad_2a[2];
    s32         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    s32         m_nParamCount;     // +0x38
    s32         m_nReturnType;     // +0x3c
    ParamVec    m_ParamVec;        // +0x40
    void*       m_pAdapter;        // +0x60

    FORCEINLINE ScriptFuncBinding() : m_pszFunction(nullptr), m_pszDescription(nullptr),
        m_pszReturnType(nullptr), m_pszArgTypes(nullptr), m_b28(1), m_bIsStatic(0),
        m_nFlags(0), m_pParamTypes(nullptr), m_nParamCount(0), m_nReturnType(0x21)
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
    }
    ~ScriptFuncBinding();
};

struct alignas(16) ScriptFuncBindingDyn : ScriptFuncBinding
{
    ScriptFuncBindingDyn();
    ~ScriptFuncBindingDyn();
};

struct CSquirrelVM
{
    void* m_pad00;
    void* m_hVM;  // +0x08
};

} // namespace W10RegFx

using namespace W10RegFx;

extern "C"
{
    void w10m_utlmem_init(ParamVec* v, int nGrow, s64 nInit);
    void w10m_vec_reserve(ParamVec* v, int n);
    void w10m_vec_grow(ParamVec* v, s64 num);
    void w10m_reg_func(CSquirrelVM* vm, void* b, u32 r8, bool bServerOnly, bool bFlag);
    void w10m_call_1407fbdf0(void* sqvm);
    void w10m_ad_10_140bc90a0();
    void w10m_ad_11_140bc8fe0();
    void w10m_ad_12_140bc8ef0();
    void w10m_ad_13_140bc8e50();
    void w10m_ad_14_140bc8db0();
    void w10m_ad_15_140bc8d10();
    void w10m_ad_16_140bc8c90();
    void w10m_ad_17_140bc8c10();
    void w10m_ad_18_140bc8b70();
    void w10m_ad_19_140bc8ae0();
    void w10m_ad_1_140bc96e0();
    void w10m_ad_20_140bc89f0();
    void w10m_ad_2_140bc9620();
    void w10m_ad_3_140bc9580();
    void w10m_ad_4_140bc9520();
    void w10m_ad_5_140bc94c0();
    void w10m_ad_6_140bc9450();
    void w10m_ad_7_140bc9390();
    void w10m_ad_8_140bc92a0();
    void w10m_ad_9_140bc91c0();
}

void ParamVec::Reserve(int n) { w10m_vec_reserve(this, n); }
void ParamVec::Grow(s64 num) { w10m_vec_grow(this, num); }

ScriptFuncBindingDyn::ScriptFuncBindingDyn()
{
    w10m_utlmem_init(&m_ParamVec, 0, 0);
    m_ParamVec.m_Size = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&m_pszDescription), _mm_setzero_si128());
    m_pszFunction = nullptr;
    m_pszArgTypes = nullptr;
    m_b28 = 1;
    m_bIsStatic = 0;
    m_nReturnType = 0x21;
    m_pParamTypes = nullptr;
    m_nParamCount = 0;
}

// @decomp va=0x140b83010 symbol=RegisterParticleScriptFunctions status=cleaned name=RegisterParticleScriptFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterParticleScriptFunctions(CSquirrelVM* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 5;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Precache an effect and returns the particleSystemIndex associated with it.";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "PrecacheParticleSystem";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "Script_PrecacheParticleSystem";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = "int";
        s_bind_0.m_pszArgTypes = "asset";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.SetCount(1);
        s_bind_0.m_ParamVec.AddToTail(34);
        s_bind_0.m_pAdapter = (void*)&w10m_ad_1_140bc96e0;
        w10m_reg_func(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Returns an associated particleSystemIndex, or 0 if none exists.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "GetParticleSystemIndex";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszFunction = "Script_GetParticleSystemIndex";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = "int";
        s_bind_1.m_pszArgTypes = "asset";
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 5;
        s_bind_1.m_ParamVec.SetCount(1);
        s_bind_1.m_ParamVec.AddToTail(34);
        s_bind_1.m_pAdapter = (void*)&w10m_ad_2_140bc9620;
        w10m_reg_func(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "For development/debugging. Given ( particleSystemIndex ), returns the name of the given particle system, or an empty string if none exists.";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "GetParticleSystemName";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pszFunction = "Script_GetParticleSystemName";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = "asset";
        s_bind_2.m_pszArgTypes = "int";
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 34;
        s_bind_2.m_ParamVec.SetCount(1);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_pAdapter = (void*)&w10m_ad_3_140bc9580;
        w10m_reg_func(vm, &s_bind_2, 0, false, false);
    }
    w10m_call_1407fbdf0(vm->m_hVM);
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Given ( particleSystemIndex, origin, angles ), creates a new effect in the world at the given position/orientation. Unreliable! The effect will not be visible to players who join late, who have a bad connection, or in kill replays that begin after the call.";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "StartParticleEffectInWorld";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_nReturnType = 0;
        s_bind_3.m_pszFunction = "Script_Server_StartParticleEffectInWorld";
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_ParamVec.SetCount(3);
        s_bind_3.m_ParamVec.AddToTail(5);
        s_bind_3.m_ParamVec.AddToTail(3);
        s_bind_3.m_ParamVec.AddToTail(3);
        s_bind_3.m_pAdapter = (void*)&w10m_ad_4_140bc9520;
        w10m_reg_func(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszDescription = "Given ( particleSystemIndex, origin, angles, controlpoint ), creates a new effect in the world at the given position/orientation, and sets control point 1 to the given location. Unreliable! The effect will not be visible to players who join late, who have a bad connection, or in kill replays that begin after the call.";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_pszScriptName = "StartParticleEffectInWorldWithControlPoint";
        s_bind_4.m_nParamCount = 0;
        s_bind_4.m_nReturnType = 0;
        s_bind_4.m_pszFunction = "Script_Server_StartParticleEffectInWorldWithControlPoint";
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_ParamVec.SetCount(4);
        s_bind_4.m_ParamVec.AddToTail(5);
        s_bind_4.m_ParamVec.AddToTail(3);
        s_bind_4.m_ParamVec.AddToTail(3);
        s_bind_4.m_ParamVec.AddToTail(3);
        s_bind_4.m_pAdapter = (void*)&w10m_ad_5_140bc94c0;
        w10m_reg_func(vm, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_ParamVec.m_Size = 0;
        s_bind_5.m_pszDescription = "Given ( particleSystemIndex, origin, angles ), creates a new effect in the world at the given position/orientation, and returns an info_particle_system entity. This is more expensive but ensures the effect shows for players joining late and in kill replay. You must destroy the returned entity when you are done with it.";
        s_bind_5.m_pParamTypes = nullptr;
        s_bind_5.m_pszScriptName = "StartParticleEffectInWorld_ReturnEntity";
        s_bind_5.m_nParamCount = 0;
        s_bind_5.m_pszFunction = "Script_Server_StartParticleEffectInWorld_ReturnEntity";
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = nullptr;
        s_bind_5.m_pszArgTypes = nullptr;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_nReturnType = 13;
        s_bind_5.m_ParamVec.SetCount(3);
        s_bind_5.m_ParamVec.AddToTail(5);
        s_bind_5.m_ParamVec.AddToTail(3);
        s_bind_5.m_ParamVec.AddToTail(3);
        s_bind_5.m_pAdapter = (void*)&w10m_ad_6_140bc9450;
        w10m_reg_func(vm, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszDescription = "Given ( entity, particleSystemIndex, FX_PATTACH_ attachType, attachmentIndex ), creates a new effect owned by the given entity. Unreliable! The effect will not be visible to players who join late, who have a bad connection, or in kill replays that begin after the call.";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_pszScriptName = "StartParticleEffectOnEntity";
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_nReturnType = 0;
        s_bind_6.m_pszFunction = "Script_Server_StartParticleEffectOnEntity";
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = nullptr;
        s_bind_6.m_pszArgTypes = nullptr;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_ParamVec.SetCount(4);
        s_bind_6.m_ParamVec.AddToTail(13);
        s_bind_6.m_ParamVec.AddToTail(5);
        s_bind_6.m_ParamVec.AddToTail(5);
        s_bind_6.m_ParamVec.AddToTail(5);
        s_bind_6.m_pAdapter = (void*)&w10m_ad_7_140bc9390;
        w10m_reg_func(vm, &s_bind_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszDescription = "Given ( entity, particleSystemIndex, FX_PATTACH_ attachType, attachmentIndex, FX_PATTACH_ controlPointAttachType, controlPointAttachmentIndex ), creates a new effect owned by the given entity and sets control point 1. Unreliable! The effect will not be visible to players who join late, who have a bad connection, or in kill replays that begin after the call.";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_pszScriptName = "StartParticleEffectOnEntityWithControlPoint";
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_nReturnType = 0;
        s_bind_7.m_pszFunction = "Script_Server_StartParticleEffectOnEntityWithControlPoint";
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszReturnType = nullptr;
        s_bind_7.m_pszArgTypes = nullptr;
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_ParamVec.SetCount(6);
        s_bind_7.m_ParamVec.AddToTail(13);
        s_bind_7.m_ParamVec.AddToTail(5);
        s_bind_7.m_ParamVec.AddToTail(5);
        s_bind_7.m_ParamVec.AddToTail(5);
        s_bind_7.m_ParamVec.AddToTail(5);
        s_bind_7.m_ParamVec.AddToTail(5);
        s_bind_7.m_pAdapter = (void*)&w10m_ad_8_140bc92a0;
        w10m_reg_func(vm, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszDescription = "Given ( entity, particleSystemIndex, FX_PATTACH_ attachType, attachmentIndex, position, angles ), creates a new effect owned by the given entity. Unreliable! The effect will not be visible to players who join late, who have a bad connection, or in kill replays that begin after the call.";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_pszScriptName = "StartParticleEffectOnEntityWithPos";
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_nReturnType = 0;
        s_bind_8.m_pszFunction = "Script_Server_StartParticleEffectOnEntityWithPos";
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = nullptr;
        s_bind_8.m_pszArgTypes = nullptr;
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_ParamVec.SetCount(6);
        s_bind_8.m_ParamVec.AddToTail(13);
        s_bind_8.m_ParamVec.AddToTail(5);
        s_bind_8.m_ParamVec.AddToTail(5);
        s_bind_8.m_ParamVec.AddToTail(5);
        s_bind_8.m_ParamVec.AddToTail(3);
        s_bind_8.m_ParamVec.AddToTail(3);
        s_bind_8.m_pAdapter = (void*)&w10m_ad_9_140bc91c0;
        w10m_reg_func(vm, &s_bind_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszDescription = "Given ( entity, particleSystemIndex, FX_PATTACH_ attachType, attachmentIndex, position, angles, FX_PATTACH_ controlPointAttachType, controlPointAttachmentIndex ), creates a new effect owned by the given entity and sets control point 1. Unreliable! The effect will not be visible to players who join late, who have a bad connection, or in kill replays that begin after the call.";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszScriptName = "StartParticleEffectOnEntityWithPosWithControlPoint";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_nReturnType = 0;
        s_bind_9.m_pszFunction = "Script_Server_StartParticleEffectOnEntityWithPosWithControlPoint";
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_pszReturnType = nullptr;
        s_bind_9.m_pszArgTypes = nullptr;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_ParamVec.SetCount(8);
        s_bind_9.m_ParamVec.AddToTail(13);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_ParamVec.AddToTail(3);
        s_bind_9.m_ParamVec.AddToTail(3);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_pAdapter = (void*)&w10m_ad_10_140bc90a0;
        w10m_reg_func(vm, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszDescription = "Given ( entity, particleSystemIndex, FX_PATTACH_ attachType, attachmentIndex ), creates a new effect owned by the given entity, and returns an info_particle_system entity. This is more expensive but ensures the effect shows for players joining late and in kill replay. You must destroy the returned entity when you are done with it.";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_pszScriptName = "StartParticleEffectOnEntity_ReturnEntity";
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_pszFunction = "Script_Server_StartParticleEffectOnEntity_ReturnEntity";
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_pszReturnType = nullptr;
        s_bind_10.m_pszArgTypes = nullptr;
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_nReturnType = 13;
        s_bind_10.m_ParamVec.SetCount(4);
        s_bind_10.m_ParamVec.AddToTail(13);
        s_bind_10.m_ParamVec.AddToTail(5);
        s_bind_10.m_ParamVec.AddToTail(5);
        s_bind_10.m_ParamVec.AddToTail(5);
        s_bind_10.m_pAdapter = (void*)&w10m_ad_11_140bc8fe0;
        w10m_reg_func(vm, &s_bind_10, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Given ( entity, particleSystemIndex, FX_PATTACH_ attachType, attachmentIndex, position, angles ), creates a new effect owned by the given entity, and returns an info_particle_system entity. This is more expensive but ensures the effect shows for players joining late and in kill replay. You must destroy the returned entity when you are done with it.";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "StartParticleEffectOnEntityWithPos_ReturnEntity";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszFunction = "Script_Server_StartParticleEffectOnEntityWithPos_ReturnEntity";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_nReturnType = 13;
        s_bind_11.m_ParamVec.SetCount(6);
        s_bind_11.m_ParamVec.AddToTail(13);
        s_bind_11.m_ParamVec.AddToTail(5);
        s_bind_11.m_ParamVec.AddToTail(5);
        s_bind_11.m_ParamVec.AddToTail(5);
        s_bind_11.m_ParamVec.AddToTail(3);
        s_bind_11.m_ParamVec.AddToTail(3);
        s_bind_11.m_pAdapter = (void*)&w10m_ad_12_140bc8ef0;
        w10m_reg_func(vm, &s_bind_11, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_12;
        s_bind_12.m_ParamVec.m_Size = 0;
        s_bind_12.m_pszDescription = "Given ( effect entity ), kills an effect, playing the endcap. (Deletes the entity.)";
        s_bind_12.m_pParamTypes = nullptr;
        s_bind_12.m_pszScriptName = "EffectStop";
        s_bind_12.m_nParamCount = 0;
        s_bind_12.m_nReturnType = 0;
        s_bind_12.m_pszFunction = "Script_Server_EffectStop";
        s_bind_12.m_bIsStatic = 0;
        s_bind_12.m_pszReturnType = nullptr;
        s_bind_12.m_pszArgTypes = nullptr;
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_ParamVec.SetCount(1);
        s_bind_12.m_ParamVec.AddToTail(13);
        s_bind_12.m_pAdapter = (void*)&w10m_ad_13_140bc8e50;
        w10m_reg_func(vm, &s_bind_12, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_13;
        s_bind_13.m_ParamVec.m_Size = 0;
        s_bind_13.m_pszDescription = "Given ( effect entity ), force an effect to hibernate.";
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_pszScriptName = "EffectSleep";
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_nReturnType = 0;
        s_bind_13.m_pszFunction = "Script_Server_EffectSleep";
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = nullptr;
        s_bind_13.m_pszArgTypes = nullptr;
        s_bind_13.m_nFlags = 0;
        s_bind_13.m_ParamVec.SetCount(1);
        s_bind_13.m_ParamVec.AddToTail(13);
        s_bind_13.m_pAdapter = (void*)&w10m_ad_14_140bc8db0;
        w10m_reg_func(vm, &s_bind_13, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_14;
        s_bind_14.m_ParamVec.m_Size = 0;
        s_bind_14.m_pszDescription = "Given ( effect entity ), resume an effect that was previously put to sleep.";
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_pszScriptName = "EffectWake";
        s_bind_14.m_nParamCount = 0;
        s_bind_14.m_nReturnType = 0;
        s_bind_14.m_pszFunction = "Script_Server_EffectWake";
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = nullptr;
        s_bind_14.m_pszArgTypes = nullptr;
        s_bind_14.m_nFlags = 0;
        s_bind_14.m_ParamVec.SetCount(1);
        s_bind_14.m_ParamVec.AddToTail(13);
        s_bind_14.m_pAdapter = (void*)&w10m_ad_15_140bc8d10;
        w10m_reg_func(vm, &s_bind_14, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_15;
        s_bind_15.m_ParamVec.m_Size = 0;
        s_bind_15.m_pszDescription = "Given ( effect, controlPointIndex, vector ), sets the xyz of an effect's control point.";
        s_bind_15.m_pParamTypes = nullptr;
        s_bind_15.m_pszScriptName = "EffectSetControlPointVector";
        s_bind_15.m_nParamCount = 0;
        s_bind_15.m_nReturnType = 0;
        s_bind_15.m_pszFunction = "Script_Server_EffectSetControlPointVector";
        s_bind_15.m_bIsStatic = 0;
        s_bind_15.m_pszReturnType = nullptr;
        s_bind_15.m_pszArgTypes = nullptr;
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_ParamVec.SetCount(3);
        s_bind_15.m_ParamVec.AddToTail(13);
        s_bind_15.m_ParamVec.AddToTail(5);
        s_bind_15.m_ParamVec.AddToTail(3);
        s_bind_15.m_pAdapter = (void*)&w10m_ad_16_140bc8c90;
        w10m_reg_func(vm, &s_bind_15, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_16;
        s_bind_16.m_ParamVec.m_Size = 0;
        s_bind_16.m_pszDescription = "Given ( effect, controlPointIndex, angles ), sets the orientation of an effect's control point.";
        s_bind_16.m_pParamTypes = nullptr;
        s_bind_16.m_pszScriptName = "EffectSetControlPointAngles";
        s_bind_16.m_nParamCount = 0;
        s_bind_16.m_nReturnType = 0;
        s_bind_16.m_pszFunction = "Script_Server_EffectSetControlPointAngles";
        s_bind_16.m_bIsStatic = 0;
        s_bind_16.m_pszReturnType = nullptr;
        s_bind_16.m_pszArgTypes = nullptr;
        s_bind_16.m_nFlags = 0;
        s_bind_16.m_ParamVec.SetCount(3);
        s_bind_16.m_ParamVec.AddToTail(13);
        s_bind_16.m_ParamVec.AddToTail(5);
        s_bind_16.m_ParamVec.AddToTail(3);
        s_bind_16.m_pAdapter = (void*)&w10m_ad_17_140bc8c10;
        w10m_reg_func(vm, &s_bind_16, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_17;
        s_bind_17.m_ParamVec.m_Size = 0;
        s_bind_17.m_pszDescription = "Given ( effect, controlPointIndex, entity ), sets the entity assigned to an effect's control point.";
        s_bind_17.m_pParamTypes = nullptr;
        s_bind_17.m_pszScriptName = "EffectSetControlPointEntity";
        s_bind_17.m_nParamCount = 0;
        s_bind_17.m_nReturnType = 0;
        s_bind_17.m_pszFunction = "Script_Server_EffectSetControlPointEntity";
        s_bind_17.m_bIsStatic = 0;
        s_bind_17.m_pszReturnType = nullptr;
        s_bind_17.m_pszArgTypes = nullptr;
        s_bind_17.m_nFlags = 0;
        s_bind_17.m_ParamVec.SetCount(3);
        s_bind_17.m_ParamVec.AddToTail(13);
        s_bind_17.m_ParamVec.AddToTail(5);
        s_bind_17.m_ParamVec.AddToTail(13);
        s_bind_17.m_pAdapter = (void*)&w10m_ad_18_140bc8b70;
        w10m_reg_func(vm, &s_bind_17, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_18;
        s_bind_18.m_ParamVec.m_Size = 0;
        s_bind_18.m_pszDescription = "Given ( effect, controlPointIndex, colorId ), sets the colorId that defines the xyz of an effect's control point. Overrides any vector value set manually.";
        s_bind_18.m_pParamTypes = nullptr;
        s_bind_18.m_pszScriptName = "EffectSetControlPointColorById";
        s_bind_18.m_nParamCount = 0;
        s_bind_18.m_nReturnType = 0;
        s_bind_18.m_pszFunction = "Script_Server_EffectSetControlPointColorById";
        s_bind_18.m_bIsStatic = 0;
        s_bind_18.m_pszReturnType = nullptr;
        s_bind_18.m_pszArgTypes = nullptr;
        s_bind_18.m_nFlags = 0;
        s_bind_18.m_ParamVec.SetCount(3);
        s_bind_18.m_ParamVec.AddToTail(13);
        s_bind_18.m_ParamVec.AddToTail(5);
        s_bind_18.m_ParamVec.AddToTail(5);
        s_bind_18.m_pAdapter = (void*)&w10m_ad_19_140bc8ae0;
        w10m_reg_func(vm, &s_bind_18, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_19;
        s_bind_19.m_ParamVec.m_Size = 0;
        s_bind_19.m_pszDescription = "Given ( effect, controlPointIndex, otherEntity, FX_PATTACH_ attachType, attachmentIndex ), adds automatic updating of an effect's control point. Effect must have been created on an entity.";
        s_bind_19.m_pParamTypes = nullptr;
        s_bind_19.m_pszScriptName = "EffectAddTrackingForControlPoint";
        s_bind_19.m_nParamCount = 0;
        s_bind_19.m_nReturnType = 0;
        s_bind_19.m_pszFunction = "Script_Server_EffectAddTrackingForControlPoint";
        s_bind_19.m_bIsStatic = 0;
        s_bind_19.m_pszReturnType = nullptr;
        s_bind_19.m_pszArgTypes = nullptr;
        s_bind_19.m_nFlags = 0;
        s_bind_19.m_ParamVec.SetCount(5);
        s_bind_19.m_ParamVec.AddToTail(13);
        s_bind_19.m_ParamVec.AddToTail(5);
        s_bind_19.m_ParamVec.AddToTail(13);
        s_bind_19.m_ParamVec.AddToTail(5);
        s_bind_19.m_ParamVec.AddToTail(5);
        s_bind_19.m_pAdapter = (void*)&w10m_ad_20_140bc89f0;
        w10m_reg_func(vm, &s_bind_19, 0, false, false);
    }
}
